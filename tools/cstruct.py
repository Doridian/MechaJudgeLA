#!/usr/bin/env python3
"""The game's structs, as the headers define them, over a file's bytes.

The asset converters (tools/mission_files.py) don't describe a record's
fields again: they name its struct of include/, and this reads the bytes
into its fields and writes them back, 32-bit and little-endian whatever the
host is.  So each struct stays defined once, and a field that gets its type
or its name in the C has it in the extracted files too.

    cstruct.py <struct> [...]    prints a struct's fields and where they are

    s = Structs()                parses every header of include/ (a second or so;
                                 kept in build/cstruct.pickle while they don't change)
    s.size("T")                  its size
    s.read("T", data)            {field: value}: numbers, lists, dicts
    s.write("T", value)          and back

- A pointer is its 32 bits: 0 or an offset in a file.
- A struct's fields that a file has as they are go one by one.  A union is
  read as its first member (the C's `unk0`): all its bytes are kept, since
  what the first member doesn't cover comes as `rest`.
- Bytes no field covers (padding) come as `pad_<offset>` where they aren't 0.
- An array of u8 is hex text, of other numbers a list.
"""
import hashlib
import os
import pickle
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
# (another tree's headers, to see how a converter does with them)
INCLUDE = os.environ.get("CSTRUCT_INCLUDE", os.path.join(ROOT, "include"))
CACHE = os.path.join(ROOT, "build", "cstruct.pickle")
CODES = {("char", 1): "b", ("char", 0): "B", ("short", 1): "h", ("short", 0): "H",
         ("int", 1): "i", ("int", 0): "I", ("long", 1): "i", ("long", 0): "I",
         ("long long", 1): "q", ("long long", 0): "Q"}


def headers():
    out = []
    for d, ds, fs in os.walk(INCLUDE):
        ds.sort()
        # upstream's lane has its own (tools/structs.py's UPSTREAM)
        out += [os.path.join(d, f) for f in sorted(fs)
                if f.endswith(".h") and f not in ("command_state.h", "types.h", "include_asm.h")]
    return out


class Structs:
    """types: name -> layout.  A layout is ("num", size, struct code),
    ("array", count, layout), ("struct", size, align, [(name, offset, layout,
    bits)]) or ("union", size, align, [...])."""

    def __init__(self, version="us"):
        hdrs = headers()
        h = hashlib.sha1(version.encode())
        for p in hdrs + [os.path.abspath(__file__)]:
            with open(p, "rb") as f:
                h.update(p.encode() + f.read())
        key = h.hexdigest()
        try:
            with open(CACHE, "rb") as f:
                got = pickle.load(f)
        except (OSError, pickle.PickleError, EOFError):
            got = {}
        if key not in got:
            got = {k: v for k, v in list(got.items())[-2:]}
            got[key] = self._parse(hdrs, version)
            os.makedirs(os.path.dirname(CACHE), exist_ok=True)
            tmp = f"{CACHE}.{os.getpid()}"
            with open(tmp, "wb") as f:
                pickle.dump(got, f)
            os.replace(tmp, CACHE)
        self.types = got[key]

    # --- the headers

    def _parse(self, hdrs, version):
        from pycparser import c_ast, c_parser
        text = "".join(f'#include "{p}"\n' for p in hdrs)
        cpp = subprocess.run(["cpp", "-P", "-undef", "-nostdinc", "-I", INCLUDE, "-I", "src",
                              f"-DVERSION_{version.upper()}=1", "-D__attribute__(x)=", "-"],
                             cwd=ROOT, input=text, capture_output=True, text=True)
        if cpp.returncode:
            sys.exit(cpp.stderr)
        self._ast = c_ast
        self.typedefs, self.tags, self.enums = {}, {}, {}
        self._done = {}
        for node in c_parser.CParser().parse(cpp.stdout).ext:
            if isinstance(node, c_ast.Typedef):
                self.typedefs[node.name] = node.type
            self._tags(node)
        out = {}
        for name, t in list(self.typedefs.items()) + [(k, v) for k, v in self.tags.items() if v.decls]:
            try:
                out[name] = self._layout(t)
            except ValueError:
                pass  # incomplete, or a function's
        return out

    def _tags(self, node):
        """Every struct and union with a tag and a body, wherever it is."""
        c = self._ast
        if isinstance(node, (c.Struct, c.Union)) and node.name and node.decls:
            self.tags[node.name] = node
        for _, child in node.children():
            self._tags(child)

    def _const(self, node):
        c = self._ast
        if isinstance(node, c.Constant):
            return int(node.value.rstrip("uUlL"), 0)
        if isinstance(node, c.BinaryOp):
            a, b = self._const(node.left), self._const(node.right)
            return {"+": a + b, "-": a - b, "*": a * b, "<<": a << b, "/": a // b if b else 0}[node.op]
        if isinstance(node, c.UnaryOp) and node.op == "sizeof":
            return self.size_of(self._layout(node.expr))
        if isinstance(node, c.UnaryOp) and node.op == "-":
            return -self._const(node.expr)
        raise ValueError("not a constant")

    @staticmethod
    def size_of(t):
        return t[1] * Structs.size_of(t[2]) if t[0] == "array" else t[1]

    @staticmethod
    def align_of(t):
        return Structs.align_of(t[2]) if t[0] == "array" else t[1] if t[0] == "num" else t[2]

    def _layout(self, t):
        c = self._ast
        if isinstance(t, (c.TypeDecl, c.Typename)):
            return self._layout(t.type)
        if isinstance(t, c.PtrDecl):
            return ("num", 4, "I")
        if isinstance(t, c.ArrayDecl):
            return ("array", self._const(t.dim) if t.dim else 0, self._layout(t.type))
        if isinstance(t, c.IdentifierType):
            names = [n for n in t.names if n not in ("const", "volatile")]
            if len(names) == 1 and names[0] in self.typedefs:
                return self._layout(self.typedefs[names[0]])
            signed = 0 if "unsigned" in names else 1
            base = " ".join(n for n in names if n not in ("signed", "unsigned")) or "int"
            base = {"short int": "short", "long int": "long"}.get(base, base)
            if (base, signed) not in CODES:
                raise ValueError(f"no layout for {base}")
            code = CODES[base, signed]
            return ("num", struct.calcsize("<" + code), code)
        if isinstance(t, c.Enum):
            return ("num", 4, "i")
        if isinstance(t, (c.Struct, c.Union)):
            if not t.decls:
                if t.name not in self.tags:
                    raise ValueError(f"struct {t.name} is incomplete")
                t = self.tags[t.name]
            if id(t) in self._done:
                return self._done[id(t)]
            out = self._done[id(t)] = self._fields(t, isinstance(t, c.Union))
            return out
        raise ValueError(type(t).__name__)

    def _fields(self, t, union):
        fields, at, align, bit = [], 0, 1, None
        for d in t.decls:
            lay = self._layout(d.type)
            size, al = self.size_of(lay), self.align_of(lay)
            align = max(align, al)
            if d.bitsize is not None:
                n = self._const(d.bitsize)
                # little-endian, as GCC packs them: from the word's low bits on
                pos = bit if bit is not None else at * 8
                if pos // (size * 8) != (pos + n - 1) // (size * 8):
                    pos = -(-pos // (size * 8)) * size * 8
                fields.append((d.name, pos // (size * 8) * size, lay, (pos % (size * 8), n)))
                bit = pos + n
                at = -(-bit // 8)
                continue
            bit = None
            o = 0 if union else -(-at // al) * al
            fields.append((d.name, o, lay, None))
            at = max(at, size) if union else o + size
        return ("union" if union else "struct", -(-at // align) * align, align, fields)

    # --- values

    def layout(self, name):
        if name not in self.types:
            raise KeyError(f"no struct {name} in include/")
        return self.types[name]

    def size(self, name):
        return self.size_of(self.layout(name))

    def read(self, name, data):
        return self._read(self.layout(name) if isinstance(name, str) else name, bytes(data))

    def write(self, name, value):
        return bytes(self._write(self.layout(name) if isinstance(name, str) else name, value))

    def _read(self, t, b):
        if t[0] == "num":
            return struct.unpack_from("<" + t[2], b)[0]
        if t[0] == "array":
            n, size = t[1], self.size_of(t[2])
            if t[2][0] == "num" and t[2][2] == "B":
                return b[:n].hex()
            return [self._read(t[2], b[i * size:(i + 1) * size]) for i in range(n)]
        out, seen = {}, bytearray(t[1])
        for name, o, lay, bits in t[3][:1] if t[0] == "union" else t[3]:
            size = self.size_of(lay)
            if bits:
                word = int.from_bytes(b[o:o + size], "little")
                out[name] = word >> bits[0] & (1 << bits[1]) - 1
            else:
                out[name] = self._read(lay, b[o:o + size])
            seen[o:o + size] = b"\1" * size
        if t[0] == "union":
            size = self.size_of(t[3][0][2])
            if any(b[size:t[1]]):
                out["rest"] = b[size:t[1]].hex()
        else:
            i = 0
            while i < t[1]:
                j = i
                while j < t[1] and not seen[j]:
                    j += 1
                if any(b[i:j]):
                    out[f"pad_{i:X}"] = b[i:j].hex()
                i = j + 1
        return out

    def _write(self, t, v):
        if t[0] == "num":
            return struct.pack("<" + t[2], v)
        if t[0] == "array":
            if t[2][0] == "num" and t[2][2] == "B":
                out = bytes.fromhex(v)
                assert len(out) == t[1], f"{len(out)} bytes, not {t[1]}"
                return out
            assert len(v) == t[1], f"{len(v)} entries, not {t[1]}"
            return b"".join(self._write(t[2], x) for x in v)
        out = bytearray(t[1])
        fields = {f[0]: f for f in (t[3][:1] if t[0] == "union" else t[3])}
        assert set(fields) <= set(v), f"missing: {sorted(set(fields) - set(v))}"
        for name, x in v.items():
            if name in fields:
                _, o, lay, bits = fields[name]
                size = self.size_of(lay)
                if bits:
                    assert 0 <= x < 1 << bits[1], f"{name}: {x} doesn't fit {bits[1]} bits"
                    word = int.from_bytes(out[o:o + size], "little") | x << bits[0]
                    out[o:o + size] = word.to_bytes(size, "little")
                else:
                    out[o:o + size] = self._write(lay, x)
            elif name == "rest" and t[0] == "union":
                x = bytes.fromhex(x)
                out[t[1] - len(x):] = x
            elif name.startswith("pad_"):
                x = bytes.fromhex(x)
                o = int(name[4:], 16)
                out[o:o + len(x)] = x
            else:
                raise KeyError(f"no field {name}")
        return out


def main():
    s = Structs()
    for name in sys.argv[1:] or sys.exit(__doc__):
        t = s.layout(name)
        print(f"{name}: 0x{s.size_of(t):X} bytes")
        for f, o, lay, bits in t[3] if t[0] in ("struct", "union") else ():
            kind = lay[2] if lay[0] == "num" else f"{lay[1]} x 0x{s.size_of(lay[2]):X}" if lay[0] == "array" else lay[0]
            print(f"  0x{o:02X} {f}: {kind}" + (f" bits {bits[0]}, {bits[1]} of them" if bits else ""))


if __name__ == "__main__":
    main()
