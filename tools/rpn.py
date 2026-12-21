"""A mission's texts (5A31C's func_80069D68 runs them) readable, and back.

They are byte code for a stack: a number is put on it, the others take what
they need from it and most put their result back.  Written in that order, so
`5 G@ 3 >= 0 60 T!` is: the global 5's value, at least 3?, and 60 into timer
0.  What there is, from func_80069D68 (a the stack's top, b below it, c
below that):

  123        a number (0 to 127 a byte; others with an opcode before them)
  arg        its second argument
  V C T G    the variables: D_8009FA94's words, the four counts elsewhere
             (unkE4), the timers D_8009F9A4 (in fifths), the globals
             D_8009FAD4.  With each: @ reads a; ! writes b into a;
             ++ -- change a by one and read it; +! -! change a by b and read it
  ! A540@    not a; D_800A8540[a]
  rand       a >= 0: the mission's random number a, below: up to -a
  == != > >= < <= + - * / % && ||      b with a
  ifret      b is 0: the text ends with a
  jump:L     to the label L: (from there on); jumpz:L, if a is 0
  msg        message a to the actor itself (b 0) or to actor b
  func_...   that function's call: a, b and c its arguments

A text that isn't made the shortest way, or that has something else in it, is
`hex:` and its bytes.
"""
import re

OPS = {0x05: "arg", 0x09: "!", 0x0A: "A540@", 0x0B: "rand", 0x0C: "func_800298EC", 0x0D: "func_80029974",
       0x0E: "func_80029A60:0", 0x0F: "func_80029A60:1",
       0x21: "==", 0x22: "!=", 0x23: ">", 0x24: ">=", 0x25: "<", 0x26: "<=", 0x27: "+", 0x28: "-", 0x29: "*",
       0x2A: "/", 0x2B: "%", 0x2C: "&&", 0x2D: "||", 0x2E: "ifret", 0x2F: "msg", 0x38: "func_8004DC64",
       0x39: "func_8004DD68", 0x3A: "func_8004DDF4", 0x3B: "func_8004F0F0", 0x3C: "func_8006158C",
       0x3D: "func_80061600", 0x3E: "func_800841C4"}
for i, v in enumerate("VCTG"):
    OPS.update({0x10 + i: v + "@", 0x15 + i: v + "++", 0x19 + i: v + "--", 0x1D + i: v + "!",
                0x30 + i: v + "+!", 0x34 + i: v + "-!"})
JUMPS = {8: "jump", 0x14: "jumpz"}
CODES = {v: k for k, v in OPS.items()}
JUMP_CODES = {v: k for k, v in JUMPS.items()}
OPERANDS = {1: 1, 2: 1, 3: 2, 4: 4, 8: 1, 0x14: 1}


def length(data, at=0):
    """How long the text at `at` is, with the 0 that ends it."""
    i = at
    while data[i]:
        i += 1 + (0 if data[i] & 0x80 else OPERANDS.get(data[i], 0))
    return i + 1 - at


def number(n):
    if 0 <= n < 0x80:
        return bytes((0x80 | n,))
    if -0x100 <= n < 0:
        return bytes((1, ~n))
    if 0x80 <= n < 0x180:
        return bytes((2, n - 0x80))
    if 0 <= n < 0x10000:
        return b"\3" + n.to_bytes(2, "big")
    return b"\4" + (n & 0xFFFFFFFF).to_bytes(4, "big")


def _disassemble(data):
    out, starts, targets, i = [], {}, {}, 0
    while data[i]:
        op = data[i]
        starts[i] = len(out)
        i += 1
        if op & 0x80:
            out.append(str(op & 0x7F))
            continue
        n = OPERANDS.get(op, 0)
        x = int.from_bytes(data[i:i + n], "big")
        if op in JUMPS:
            targets[len(out)] = i + x
            out.append(JUMPS[op])
        elif n:
            x = {1: ~x, 2: x + 0x80, 3: x, 4: x - (x >> 31 << 32)}[op]
            out.append(str(x))
        else:
            out.append(OPS[op])
        i += n
    starts[i] = len(out)
    labels = {}
    for t in sorted(set(targets.values())):
        labels[starts[t]] = f"L{len(labels) + 1}"
    for at, t in targets.items():
        out[at] += ":" + labels[starts[t]]
    words = []
    for n, w in enumerate(out + [None]):
        if n in labels:
            words.append(labels[n] + ":")
        if w is not None:
            words.append(w)
    return " ".join(words)


def disassemble(data):
    """A text (with its 0) as words."""
    data = bytes(data)
    if data == b"\0":
        return ""
    try:
        text = _disassemble(data)
        if assemble(text) == data:
            return text
    except (KeyError, IndexError, ValueError):
        pass
    return "hex:" + data.hex()


def assemble(text):
    if text.startswith("hex:"):
        return bytes.fromhex(text[4:])
    out, labels, jumps = bytearray(), {}, []
    for w in text.split():
        name, _, label = w.partition(":")
        if re.fullmatch(r"-?\d+", w):
            out += number(int(w))
        elif name in JUMP_CODES and label:
            out += bytes((JUMP_CODES[name], 0))
            jumps.append((len(out) - 1, label))
        elif re.fullmatch(r"\w+:", w) and w not in CODES:
            labels[name] = len(out)
        elif w in CODES:
            out.append(CODES[w])
        else:
            raise ValueError(f"no such word in a text: {w}")
    for at, label in jumps:
        d = labels[label] - at
        if not 0 <= d < 0x100:
            raise ValueError(f"{label} is too far, or before its jump")
        out[at] = d
    return bytes(out) + b"\0"


def selftest():
    for t in ("", "5 G@ 3 >= 0 60 T!", "arg jumpz:L1 1 -1 -256 383 384 70000 -300 jump:L2 L1: 2 V++ L2:", "hex:0600"):
        assert disassemble(assemble(t)) == t, t
    print("selftest: a mission's texts come back from their words")


if __name__ == "__main__":
    selftest()
