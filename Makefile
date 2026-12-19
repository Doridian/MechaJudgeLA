# The discs: Redump's zips in this directory, unpacked into disc/<v>/ and
# sha1-checked against fc.<v>.sha1 (make VERSION=<v> disc-check).  The
# matching pipeline below is still us-only (docs/ROADMAP.md, phase 1).
VERSION ?= us
VERSIONS := us eu de
ifeq ($(filter $(VERSION),$(VERSIONS)),)
$(error Unknown VERSION '$(VERSION)'; expected one of $(VERSIONS))
endif
DISC_NAME_us := Future Cop - L.A.P.D. (USA)
DISC_NAME_eu := Future Cop - L.A.P.D. (Europe) (En,Fr)
DISC_NAME_de := Future Cop - L.A.P.D. (Germany)
DISC_NAME := $(DISC_NAME_$(VERSION))
BIN := disc/us/$(DISC_NAME_us).bin
ISO := build/disc/future-cop-usa.iso
FILES := build/disc/files
PYTHON ?= python3
VENV := .venv
VENV_PYTHON := $(VENV)/bin/python
VENV_STAMP := $(VENV)/.installed
EXE := baseroms/us/SLUS_007.39

.PHONY: all disc-check setup toolchain verify split function-inventory verify-matching verify-noncode sweep-candidates report check extract inventory inventory-noncode offline-decomp-status clean distclean

all: split

$(VENV_STAMP): requirements.txt
	$(PYTHON) -m venv $(VENV)
	$(VENV_PYTHON) -m pip install --upgrade pip
	$(VENV_PYTHON) -m pip install -r requirements.txt
	@touch "$@"

$(EXE): $(FILES)/.extracted
	@mkdir -p "$(dir $(EXE))"
	@chmod u+w "$@" 2>/dev/null || true
	install -m 0644 "$(FILES)/SLUS_007.39" "$@"

setup: $(VENV_STAMP) $(EXE)

toolchain:
	tools/bootstrap_toolchain.sh

verify: $(EXE)
	$(PYTHON) tools/verify_exe.py "$(EXE)"

split: setup verify
	$(VENV_PYTHON) -m splat split config/us/splat.yaml

function-inventory: split
	$(PYTHON) tools/inventory_functions.py asm/us/main.s build/us/function_candidates.json

verify-matching: verify toolchain
	PATH="$(CURDIR)/.toolchain/mipsel-binutils/root/usr/bin:$$PATH" \
	LD_LIBRARY_PATH="$(CURDIR)/.toolchain/mipsel-binutils/root/usr/lib/x86_64-linux-gnu$${LD_LIBRARY_PATH:+:$$LD_LIBRARY_PATH}" \
	$(PYTHON) tools/verify_matching_units.py

verify-noncode: verify extract
	$(PYTHON) tools/verify_noncode.py

sweep-candidates: verify toolchain
	$(PYTHON) tools/sweep_candidate_compilers.py

report:
	$(PYTHON) tools/generate_decomp_report.py

check: verify function-inventory verify-matching verify-noncode report
	$(PYTHON) -m unittest discover -s tests -t . -v

extract: $(FILES)/.extracted

disc-check: .disc.$(VERSION).ok

.disc.%.ok: fc.%.sha1
	@test -f "disc/$*/$(DISC_NAME_$*).cue" || { \
		test -f "$(DISC_NAME_$*).zip" || { echo "need '$(DISC_NAME_$*).zip' (or its cue and bin in disc/$*/)"; exit 1; }; \
		mkdir -p disc/$* && unzip -q -o "$(DISC_NAME_$*).zip" -d disc/$*; }
	cd disc/$* && sha1sum -c --quiet ../../$<
	@touch $@

$(ISO): tools/extract_mode2.py .disc.us.ok
	@mkdir -p build/disc
	python3 tools/extract_mode2.py "$(BIN)" "$@"

$(FILES)/.extracted: $(ISO)
	@mkdir -p "$(FILES)"
	@chmod -R u+w "$(FILES)" 2>/dev/null || true
	xorriso -osirrox on -indev "$(ISO)" -extract / "$(abspath $(FILES))"
	@touch "$@"

inventory: extract
	@mkdir -p build/inventory
	find "$(FILES)" -type f ! -name .extracted -printf '%P\t%s\n' | sort > build/inventory/files.tsv
	find "$(FILES)" -type f ! -name .extracted -print0 | sort -z | xargs -0 sha256sum > build/inventory/sha256.txt
	python3 tools/inspect_psx_exe.py "$(FILES)/SLUS_007.39" > build/inventory/psx-exe.txt

inventory-noncode: extract
	$(PYTHON) tools/inventory_noncode.py

offline-decomp-status:
	$(PYTHON) tools/offline_decomp.py status

clean:
	rm -rf build

distclean: clean
	rm -rf disc .disc.*.ok
