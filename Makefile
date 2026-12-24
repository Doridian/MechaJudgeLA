BASENAME  = fc
# bash for pipefail (the C pipeline), wherever it is
SHELL     := $(shell command -v bash)
.SHELLFLAGS := -o pipefail -c
VERSION  ?= us

VERSIONS  := us eu de
ifeq ($(filter $(VERSION),$(VERSIONS)),)
$(error Unknown VERSION '$(VERSION)'; expected one of $(VERSIONS))
endif

# asm/ and assets/ hold one version at a time; leftovers from another
# VERSION would link in silently and only show as a sha1 mismatch.
ifneq ($(filter-out clean distclean setup toolchain selftest disc-check assets-check movies-check,$(or $(MAKECMDGOALS),all)),)
TREE_VERSION := $(shell cat .version 2>/dev/null)
ifneq ($(TREE_VERSION),)
ifneq ($(TREE_VERSION),$(VERSION))
$(error tree holds $(TREE_VERSION) output; run 'make clean' first)
endif
endif
endif

DISC_NAME_us := Future Cop - L.A.P.D. (USA)
DISC_NAME_eu := Future Cop - L.A.P.D. (Europe) (En,Fr)
DISC_NAME_de := Future Cop - L.A.P.D. (Germany)
EXE_us       := SLUS_007.39
EXE_eu       := SLES_014.49
EXE_de       := SLES_014.82
DISC_NAME    := $(DISC_NAME_$(VERSION))
EXE          := $(EXE_$(VERSION))

# SHIFT=1: the same objects linked with SHIFT_PAD bytes of zeros at the
# start of .rdata, .text and .data (tools/ld_shift.py: why these), into build/<v>-shift/;
# not sha1-checked.  Proves nothing depends on where things are.
SHIFT     ?= 0
SHIFT_PAD ?= 0x100,0x100,0
OBJ_DIR   = build/$(VERSION)
BUILD_DIR = build/$(VERSION)$(if $(filter-out 0,$(SHIFT)),-shift)
TOOLS_DIR = tools
VENV      = .venv
PYTHON    = $(VENV)/bin/python3

CROSS     = mips-linux-gnu-
AS        = $(CROSS)as
LD        = $(CROSS)ld

# The PlayStation's R3000A: MIPS I, little-endian, no $gp-relative data
# but what the asm says (-G0), and the GTE's instructions as macros.
ASFLAGS   = -EL -march=r3000 -mtune=r3000 -mabi=32 -no-pad-sections -G0 -I include

# The compiler for the game's code: Cygnus GCC 2.7.2-970404 (Psy-Q's CDK
# build) at -O2 -G8: the compiler matches upstream's functions in every
# object without patching the asm, and -G8 the objects' data (strings and
# globals of 5 to 8 bytes in the original's .sdata: 3803C, EB18, 119FC)
# while no object needs -G4 (docs/DECOMPILING.md, "The compiler").
# ASPSX 2.56 to 2.86 build the same on everything so far:
# 2.56 until a function tells them apart.  The toolchain is
# tools/bootstrap_toolchain.sh's (.toolchain/): decompals/old-gcc's
# builds, and maspsx in place of ASPSX.
TOOLCHAIN    = .toolchain
VERSION_DEFINE := -DVERSION_$(shell echo $(VERSION) | tr a-z A-Z)=1
CPP          = cpp -P -undef -nostdinc
CPPFLAGS     = -I include -I src $(VERSION_DEFINE)
CC1          = $(TOOLCHAIN)/gcc-2.7.2-cdk/cc1
CFLAGS       = -quiet -G8
OPT_FLAGS    = -O2
MASPSX       = $(PYTHON) $(firstword $(wildcard $(TOOLCHAIN)/maspsx-*/maspsx.py))
MASPSX_FLAGS = --aspsx-version=2.56 --expand-div -G8 --use-comm-section --macro-inc

CONFIG    = $(BASENAME).$(VERSION).yaml
LD_SCRIPT = $(BASENAME).$(VERSION).ld
ELF       = $(BUILD_DIR)/$(BASENAME).$(VERSION).elf
ifneq ($(SHIFT),0)
LINK_LD   = $(BUILD_DIR)/$(BASENAME).$(VERSION).ld
EXE_FLAGS = --fit
else
LINK_LD   = $(LD_SCRIPT)
EXE_FLAGS =
endif
EXE_OUT   = $(BUILD_DIR)/$(EXE)
TRACK     = $(BUILD_DIR)/$(BASENAME).$(VERSION).bin
CUE       = $(BUILD_DIR)/$(BASENAME).$(VERSION).cue

# CHECK=0 leaves out the sha1s (the executable's and the disc's), for a game
# with changed files (assets/game/) or texts (src/).
CHECK ?= 1

# splat writes the linker script; every object it names is built below.
LD_OBJS  := $(shell grep -o 'build/[^ ()]*\.o' $(LD_SCRIPT) 2>/dev/null)
O_FILES  := $(LD_OBJS)
C_OBJS   := $(sort $(filter %.c.o,$(O_FILES)))

# sector framing in C (tools/cdsector.py falls back to Python)
CDSECTOR_LIB = build/tools/libcdsector.so
# the sounds' and the pictures' packing in C (tools/vag.py, tools/mdec.py)
ASSET_LIBS = build/tools/libvag.so build/tools/libmdec.so

.PHONY: all setup toolchain check disc-check extract exe disc clean distclean selftest layout-check \
	find-abs shift-check shift-build move-check demo-check stamp symbols progress nonmatching-check \
	units-split function-inventory verify-matching verify-noncode sweep-candidates report \
	units-check offline-decomp-status assets assets-check movies-check views port port-test port-demos port-missions port-loads-check port-view-check port-interp-check port-frames-check port-compilers port-determinism-check port-net-check port-window-check port-check port-check-build port-ram-check port-check-missions port-check-cards port-check-plays port-check-french port-bot port-bot-play port-check-played port-played-card \
	port-ref port-ref-check port-exceptions port-exceptions-check port-snapshot port-snapshot-check web web-test assets-kept always

all: disc

setup:
	git submodule update --init --recursive
	test -d $(VENV) || python3 -m venv $(VENV)
	$(VENV)/bin/pip install -q -r requirements.txt
	$(MAKE) $(CDSECTOR_LIB) $(ASSET_LIBS)

# Psy-Q's GCCs, maspsx, and MIPS binutils if the system has none (sha256-pinned)
toolchain:
	$(TOOLS_DIR)/bootstrap_toolchain.sh

# The disc images come from the zips in this directory (Redump's names),
# unpacked into disc/<v>/ and sha1-checked against fc.<v>.sha1.
disc-check: .disc.$(VERSION).ok

.disc.%.ok: $(BASENAME).%.sha1
	@test -f "disc/$*/$(DISC_NAME_$*).cue" || { \
		test -f "$(DISC_NAME_$*).zip" || { echo "need '$(DISC_NAME_$*).zip' (or its cue and bin in disc/$*/)"; exit 1; }; \
		mkdir -p disc/$* && unzip -q -o "$(DISC_NAME_$*).zip" -d disc/$*; }
	cd disc/$* && sha1sum -c --quiet ../../$<
	@touch $@

# clean, extract and assets delete assets/game/: not if something in it was
# changed since it was extracted (tools/edited.py), but with FORCE=1
assets-kept:
	$(if $(wildcard assets/game),@$(or $(wildcard $(PYTHON)),python3) $(TOOLS_DIR)/edited.py check)

stamp: assets-kept
	@echo $(VERSION) > .version

# The data track becomes assets/disc/ (checked to rebuild), its config is
# generated from the executable, and splat splits the executable into asm/.
extract: disc-check stamp $(CDSECTOR_LIB)
	$(PYTHON) $(TOOLS_DIR)/disc.py extract $(VERSION)
	$(PYTHON) $(TOOLS_DIR)/layout.py $(VERSION)
	rm -rf asm
	$(PYTHON) -m splat split $(CONFIG) 2>&1 | grep -vE '%\||it/s\]' | grep -v "^File split suggestions" || true
	$(PYTHON) $(TOOLS_DIR)/postsplit.py $(VERSION)

# the checks that need the extracted tree: the executable and the disc
# rebuilt and sha1-checked, nothing absolute, the configs current
check: disc find-abs layout-check

# addresses in the image left without a relocation (should be 0)
find-abs: $(ELF)
	$(PYTHON) $(TOOLS_DIR)/find_abs.py $(VERSION) $(ELF)

# fc.<v>.yaml is what tools/layout.py writes
layout-check:
	$(PYTHON) $(TOOLS_DIR)/layout.py --check $(VERSION)
	$(PYTHON) $(TOOLS_DIR)/objects.py --check
	$(PYTHON) $(TOOLS_DIR)/vermap.py --check
	$(PYTHON) $(TOOLS_DIR)/structs.py --check

# Psy-Q's library names and objects from their signatures (tools/libmatch.py,
# docs/LIBRARIES.md): symbol_addrs.<v>.txt below its marker, lib_objects.<v>.txt.
# Then objects.py, vermap.py and layout.py for every version, and extract again.
symbols:
	$(TOOLS_DIR)/get_psyq_sigs.sh
	for v in $(VERSIONS); do $(PYTHON) $(TOOLS_DIR)/gen_symbols.py $$v; done
	$(PYTHON) $(TOOLS_DIR)/objects.py
	$(PYTHON) $(TOOLS_DIR)/vermap.py
	for v in $(VERSIONS); do $(PYTHON) $(TOOLS_DIR)/layout.py $$v; done

# how much of the game's text and data is C (docs/DECOMPILING.md)
progress: $(ELF)
	$(PYTHON) $(TOOLS_DIR)/progress.py $(VERSION) -v

# the near misses (#ifdef NON_MATCHING) differ in no more words than their
# comments record
nonmatching-check: $(ELF)
	$(PYTHON) $(TOOLS_DIR)/nonmatching.py --check $(VERSION)

# The PC port (docs/PORT.md) of the version extracted and built: build/port-<v>/mechajudgela
PORT_FLAGS ?=
port: exe
	cmake -S port -B build/port-$(VERSION) -G Ninja -DPORT_VERSION=$(VERSION) $(PORT_FLAGS)
	cmake --build build/port-$(VERSION)

port-test: port
	ctest --test-dir build/port-$(VERSION) --output-on-failure

# The port's snapshot (port/snapshot/<v>; docs/PORT.md, "The snapshot"): what
# its build reads of the extract and the link, none of the disc's bytes, so
# that CI builds the packages.  port-snapshot writes VERSION's (emcc too:
# source emsdk_env.sh); port-snapshot-check fails when any version's isn't
# the C's any more, and compares VERSION's with the extract.
port-snapshot: $(ELF)
	$(PYTHON) port/tools/snapshot.py --version $(VERSION)

port-snapshot-check:
	$(PYTHON) port/tools/snapshot.py --check

# the port's window, pace, keys, sound and disc on a virtual display
# (docs/PORT.md, "Tests"; needs Xvfb and xdotool)
port-window-check: port
	$(PYTHON) port/tools/window_check.py --exe build/port-$(VERSION)/mechajudgela \
		--disc "disc/$(VERSION)/$(DISC_NAME_$(VERSION)).cue" --rate $(if $(filter us,$(VERSION)),59.94,50) \
		--attract tools/inputs/attract.$(VERSION).txt --mission port/tests/inputs/mission1.$(VERSION).txt

# The port in the browser (docs/PORT.md, "In the browser"), with emscripten's
# emcc in the PATH and `npm ci` done once (its TypeScript): the page is
# WEB_SITE/index.html with VERSION's module beside it (each version's in turn
# into one WEB_SITE outside build/, for a page that plays all three);
# web-test also builds it for node, and compares both with the native port
# (port/tools/web_check.mts; Chromium, and Firefox and WebKit if they are here: port/tools/web_browsers.sh)
WEB_SITE ?= build/web-$(VERSION)/site
WEB_BROWSERS ?= chromium firefox webkit
WEB_MODULE = build/web-$(VERSION)/mechajudgela-$(VERSION)
web: exe
	@command -v emcmake > /dev/null || { echo "no emscripten: source its emsdk_env.sh first (docs/PORT.md)"; exit 1; }
	emcmake cmake -S port -B build/web-$(VERSION) -G Ninja -DPORT_VERSION=$(VERSION) -DPORT_WASM_TARGET=web $(PORT_FLAGS)
	cmake --build build/web-$(VERSION)
	mkdir -p "$(WEB_SITE)"
	cp $(WEB_MODULE).html "$(WEB_SITE)/index.html"
	cp $(WEB_MODULE).js $(WEB_MODULE).wasm "$(WEB_SITE)/"

web-test: web port
	npm run typecheck
	emcmake cmake -S port -B build/web-node-$(VERSION) -G Ninja -DPORT_VERSION=$(VERSION) $(PORT_FLAGS)
	cmake --build build/web-node-$(VERSION)
	ctest --test-dir build/web-node-$(VERSION) --output-on-failure
	set -e; for b in $(WEB_BROWSERS); do \
		node port/tools/web_check.mts --version $(VERSION) --browser $$b --page "$(WEB_SITE)" \
			--node build/web-node-$(VERSION)/mechajudgela.js --native build/port-$(VERSION)/mechajudgela \
			--disc "disc/$(VERSION)/$(DISC_NAME_$(VERSION)).cue" --zip "$(DISC_NAME_$(VERSION)).zip" $(WEB_CHECK_FLAGS); \
	done
	$(PYTHON) port/tools/disc_free_check.py --version $(VERSION) build/port-$(VERSION)/mechajudgela "$(WEB_SITE)" \
		build/web-node-$(VERSION)/mechajudgela.js build/web-node-$(VERSION)/mechajudgela.wasm

# what CI checks without a disc
selftest: $(CDSECTOR_LIB) $(ASSET_LIBS)
	$(PYTHON) $(TOOLS_DIR)/disc.py selftest
	$(PYTHON) $(TOOLS_DIR)/assets.py selftest
	$(PYTHON) -m py_compile $(wildcard $(TOOLS_DIR)/*.py)
	$(PYTHON) $(TOOLS_DIR)/no_js_check.py
	$(PYTHON) -m unittest tests.test_decomp_report tests.test_matching_manifest

# The executable: assembled, linked, made a PS-X EXE, sha1-checked
# against the original (fc.<v>.yaml's sha1).
exe: $(EXE_OUT)

$(OBJ_DIR)/%.s.o: %.s
	@mkdir -p $(dir $@)
	$(AS) $(ASFLAGS) -o $@ $<

# C (src/<object>.c, docs/DECOMPILING.md): cpp, cc1, maspsx, as.  The
# functions not yet C are INCLUDE_ASM'd from asm/nonmatchings/; as --MD
# lists them, cpp -MMD the headers (as's list goes in place only once the
# object is built: a failed compile's names stdin, which make can't
# make).  GCC puts read-only data in .rdata,
# which maspsx calls .rodata, as splat's linker script does.
$(OBJ_DIR)/src/%.c.o: src/%.c
	@mkdir -p $(dir $@)
	$(CPP) $(CPPFLAGS) -MMD -MP -MT $@ -MF $(@:.o=.d) $< \
		| $(CC1) $(CFLAGS) $(OPT_FLAGS) -o - \
		| $(MASPSX) $(MASPSX_FLAGS) \
		| $(AS) $(ASFLAGS) --MD $(@:.o=.asd.tmp) -o $@ \
		|| { rm -f $@ $(@:.o=.asd.tmp); exit 1; }
	@sed -e 's/ stdin\b//' $(@:.o=.asd.tmp) > $(@:.o=.asd) && rm -f $(@:.o=.asd.tmp)
	@tr ' \\' '\n\n' < $(@:.o=.asd) | grep -v ':$$' | grep . | sed 's/$$/:/' >> $(@:.o=.asd)

-include $(C_OBJS:.o=.d) $(C_OBJS:.o=.asd)

### Per-file flags (paths under src/, the same in every version), e.g.
#   $(OBJ_DIR)/src/12345.c.o: OPT_FLAGS = -O1
# so far every object is -O2 with the flags above.

$(BUILD_DIR)/$(BASENAME).$(VERSION).ld: $(LD_SCRIPT) $(TOOLS_DIR)/ld_shift.py
	@mkdir -p $(dir $@)
	$(PYTHON) $(TOOLS_DIR)/ld_shift.py $< $@ $(SHIFT_PAD)

# Before the link: every C object's data is where data_split.txt places it
# (nothing else in a section it isn't placed in), and what the C defines is
# taken out of splat's undefined_syms_auto (an assignment there would win
# over the C's definition, and stay where it is in a shifted build).
UNDEF_SYMS = $(OBJ_DIR)/undefined_syms.$(VERSION).txt

# What the last build's CHECK was: after one with CHECK=0 the next checks again.
CHECK_STAMP = $(BUILD_DIR)/.check
$(CHECK_STAMP): always
	@mkdir -p $(dir $@)
	@echo '$(CHECK)' | cmp -s - $@ || echo '$(CHECK)' > $@

$(UNDEF_SYMS): $(C_OBJS) undefined_syms_auto.$(VERSION).txt data_split.txt $(TOOLS_DIR)/data_split.py $(CHECK_STAMP)
	@mkdir -p $(dir $@)
	$(PYTHON) $(TOOLS_DIR)/data_split.py $(VERSION) --prelink $(if $(filter 0,$(CHECK)),--resized) $@ $(C_OBJS)

$(ELF): $(O_FILES) $(LINK_LD) $(UNDEF_SYMS) undefined_funcs_auto.$(VERSION).txt
	@mkdir -p $(dir $@)
	$(LD) -EL -T $(UNDEF_SYMS) -T undefined_funcs_auto.$(VERSION).txt \
		-T $(LINK_LD) -Map $(BUILD_DIR)/$(BASENAME).$(VERSION).map --no-check-sections --emit-relocs -o $@

$(EXE_OUT): $(ELF) $(TOOLS_DIR)/psxexe.py $(CONFIG) $(CHECK_STAMP)
	$(PYTHON) $(TOOLS_DIR)/psxexe.py $(VERSION) $< $@ $(EXE_FLAGS)
ifeq ($(SHIFT)$(filter 0,$(CHECK)),0)
	@echo "$$(grep '^sha1:' $(CONFIG) | cut -d' ' -f2)  $@" | sha1sum -c --quiet && echo "$@: OK"
endif

# The disc: the data track rebuilt from assets/disc/ with the built
# executable in it, and a cue sheet naming it; sha1-checked
# (build/<v>/fc.<v>.cue is the image).
disc: $(CUE)

# With make assets, the files made from assets/game/ are what goes on the
# disc.
GAME_FILES = build/$(VERSION)-assets
GAME_STAMP = $(if $(wildcard assets/game),$(GAME_FILES)/.stamp)

$(TRACK): $(EXE_OUT) $(TOOLS_DIR)/disc.py $(TOOLS_DIR)/cdsector.py assets/disc/layout.yaml $(GAME_STAMP)
	$(PYTHON) $(TOOLS_DIR)/disc.py build $(VERSION) $@ $(EXE)=$(EXE_OUT) $(if $(GAME_STAMP),--files $(GAME_FILES))

$(CUE): $(TRACK) $(BASENAME).$(VERSION).sha1 $(CHECK_STAMP)
	$(PYTHON) $(TOOLS_DIR)/disc.py image $(VERSION) $(BUILD_DIR) $(if $(filter-out 0,$(SHIFT))$(filter 0,$(CHECK)),--no-check)

$(GAME_FILES)/.stamp: $(ASSET_LIBS) always
	$(PYTHON) $(TOOLS_DIR)/assets.py build $(VERSION) $(GAME_FILES)

always:

# The disc's files as ones to read and change (docs/ASSETS.md): the missions'
# models, actors, sounds and pictures, the loading screens and the demos in
# assets/game/, from which make then builds the disc.  What was
# changed there is deleted only with FORCE=1 (assets-kept).
assets: assets-kept assets/disc/layout.yaml $(ASSET_LIBS)
	$(PYTHON) $(TOOLS_DIR)/assets.py extract $(VERSION)

# models and ground as .obj, the menus' pictures (tools/views.py): one way
views: $(EXE_OUT)
	$(if $(wildcard assets/game),,$(error make assets first))$(PYTHON) $(TOOLS_DIR)/views.py $(VERSION)

# every such file of the three discs there and back, byte for byte
assets-check: $(foreach v,$(VERSIONS),.disc.$(v).ok) $(ASSET_LIBS)
	$(PYTHON) $(TOOLS_DIR)/assets.py test $(VERSIONS)

# every movie of the three discs decodes, its pictures and its sound
movies-check: $(foreach v,$(VERSIONS),.disc.$(v).ok) $(ASSET_LIBS)
	$(PYTHON) $(TOOLS_DIR)/movie.py check $(VERSIONS)

build/tools/lib%.so: $(TOOLS_DIR)/src/%.c
	@mkdir -p $(dir $@)
	$(CC) -O2 -Wall -shared -fPIC -o $@.$$$$ $< && mv $@.$$$$ $@

# The shifted build run against the original, headless, in PCSX-ReARMed
# (libretro's, built by tools/get_psx_core.sh, pinned), driven by
# tools/src/psx_run.c with tools/inputs/<script>.<v>.txt on the pads: every
# frame's picture and sound, VRAM, SPU RAM and main RAM (through the two
# link maps) compared (tools/shift_check.py, docs/LAYOUT.md).  The core's
# HLE BIOS boots the disc; $$PSX_BIOS names a real one to use instead.
PSX_CORE   = build/tools/pcsx_rearmed/pcsx_rearmed_libretro.so
PSX_RUN    = build/tools/psx_run

# the scripts played: a mission played by hand, and the game's own demos
SHIFT_INPUTS ?= mission1 attract

shift-check: shift-build $(PSX_RUN)
	set -e; for i in $(SHIFT_INPUTS); do \
	  $(PYTHON) $(TOOLS_DIR)/shift_check.py $(VERSION) --input $(TOOLS_DIR)/inputs/$$i.$(VERSION).txt $(SHIFT_CHECK_FLAGS); \
	done

shift-build:
	$(MAKE) VERSION=$(VERSION) SHIFT=0
	$(MAKE) VERSION=$(VERSION) SHIFT=1

# The disc with its files grown, so that they move: the game finds them
# (tools/move_check.py, docs/LAYOUT.md "Files that move").
move-check: $(PSX_RUN) assets/disc/layout.yaml
	$(PYTHON) $(TOOLS_DIR)/move_check.py $(VERSION)

# The game's demo recordings played on the emulator's pads: the same games as
# in the attract loop (tools/demo_play.py, docs/ASSETS.md "Demos").
demo-check: disc $(PSX_RUN)
	$(PYTHON) $(TOOLS_DIR)/demo_play.py $(VERSION)

# online matches (docs/NETPLAY.md): the same game on every host given the
# same pads, and matches between two programs on this machine.  Both need
# gcc and clang, the first emscripten's emcc in the PATH and node too
PORT_CLANG = build/port-clang-$(VERSION)
PORT_GCC   = build/port-gcc-$(VERSION)
port-compilers: exe
	cmake -S port -B $(PORT_GCC) -G Ninja -DPORT_VERSION=$(VERSION) -DCMAKE_C_COMPILER=gcc $(PORT_FLAGS)
	cmake --build $(PORT_GCC) --target mechajudgela
	cmake -S port -B $(PORT_CLANG) -G Ninja -DPORT_VERSION=$(VERSION) -DCMAKE_C_COMPILER=clang $(PORT_FLAGS)
	cmake --build $(PORT_CLANG) --target mechajudgela

port-determinism-check: disc port-compilers
	@command -v emcmake > /dev/null || { echo "no emscripten: source its emsdk_env.sh first (docs/PORT.md)"; exit 1; }
	emcmake cmake -S port -B build/web-node-$(VERSION) -G Ninja -DPORT_VERSION=$(VERSION) $(PORT_FLAGS)
	cmake --build build/web-node-$(VERSION) --target mechajudgela
	$(PYTHON) port/tools/determinism_check.py $(VERSION) --gcc $(PORT_GCC)/mechajudgela --clang $(PORT_CLANG)/mechajudgela \
		--node build/web-node-$(VERSION)/mechajudgela.js $(if $(KEEP),--keep $(KEEP))

port-net-check: disc port-compilers
	$(PYTHON) port/tools/net_check.py $(VERSION) --port $(PORT_GCC)/mechajudgela --other $(PORT_CLANG)/mechajudgela \
		$(if $(KEEP),--keep $(KEEP))

# the attract loop's demos in the port and in the emulator, frame by frame
port-demos: disc port $(PSX_RUN)
	$(PYTHON) port/tools/port_demos.py $(VERSION) $(if $(KEEP),--keep $(KEEP))

# every mission played, won and lost, with a build for it (PORT_SANITIZE=ON)
port-missions: disc port
	$(PYTHON) port/tools/missions.py $(VERSION)

# the loads with --fast-loads and without, and the cards, a held button and the legal text with it
port-loads-check: disc port
	$(PYTHON) port/tools/loads_check.py $(VERSION)

# the screen "Controller Options": the player's keys, or the pad
port-controls-check: disc port
	$(PYTHON) port/tools/controls_check.py $(VERSION) $(if $(KEEP),--keep $(KEEP))

# what --view and --aspect draw leaves the game, its picture and the program's variables as they were
port-view-check: disc port
	$(PYTHON) port/tools/view_check.py $(VERSION) $(if $(KEEP),--keep $(KEEP))

# the pictures between the game's frames (docs/PORT.md): every mission and
# the attract loop with and without them, and what is wrong in them
port-interp-check: disc port
	$(PYTHON) port/tools/interp_check.py $(VERSION) $(if $(KEEP),--keep $(KEEP))

# what goes by the console's frames (docs/PORT.md) goes at its rate
port-frames-check: disc port
	$(PYTHON) port/tools/frame_rates.py $(VERSION) $(if $(KEEP),--keep $(KEEP))

$(PSX_CORE): $(TOOLS_DIR)/get_psx_core.sh $(TOOLS_DIR)/pcsx_gpulog.patch $(TOOLS_DIR)/pcsx_spulog.patch \
		$(TOOLS_DIR)/pcsx_mdec.patch $(TOOLS_DIR)/pcsx_card.patch
	$(TOOLS_DIR)/get_psx_core.sh

# (put in place by a rename, as the core is: others may be running it)
$(PSX_RUN): $(TOOLS_DIR)/src/psx_run.c port/mdec/mdec.c port/mdec/mdec.h $(PSX_CORE)
	@mkdir -p $(dir $@)
	$(CC) -O2 -Wall -o $@.new.$$$$ $< port/mdec/mdec.c -I build/tools/pcsx_rearmed -ldl -lm && mv -f $@.new.$$$$ $@

# The port against the emulator (docs/PORT.md, "Checking the port against
# the emulator"): the original disc in PCSX-ReARMed and the port, both with
# tools/inputs/<PORT_SCRIPT>.<v>.txt for PORT_FRAMES frames (the script's
# "# length: N" line), each recording what its GPU is fed.  The emulator's
# run also traces what the port lists with --timing-hooks (the library calls
# whose answers depend on time, the interrupts' callbacks, the reads of the
# game's clocks), and the port follows it (--timing).  port_check compares
# the two frame by frame.  PORT_CHECK_FLAGS goes to it (--dump DIR, --at N,
# --list N, --vram, --align), PORT_RUN_FLAGS to the port.  The emulator's
# recording stays until the disc, the script or the hooks change.
comma := ,
PORT_CHECK_BUILD = build/port-check-$(VERSION)
PORT_EXE        = $(PORT_CHECK_BUILD)/mechajudgela
PORT_SCRIPT    ?= menus
PORT_INPUT     := $(TOOLS_DIR)/inputs/$(PORT_SCRIPT).$(VERSION).txt
# (a mission's name: its script is made, port/tools/mission_input.py; card-..., play-...: theirs)
port_scripter   = port/tools/$(if $(filter card-%,$(1)),card,$(if $(filter play-%,$(1)),play,mission))_input.py
ifeq ($(wildcard $(PORT_INPUT)),)
PORT_INPUT     := $(BUILD_DIR)/inputs/$(PORT_SCRIPT).txt
$(shell mkdir -p $(BUILD_DIR)/inputs; python3 $(call port_scripter,$(PORT_SCRIPT)) $(VERSION) $(PORT_SCRIPT) > $(PORT_INPUT).new \
	&& { cmp -s $(PORT_INPUT).new $(PORT_INPUT) || cp $(PORT_INPUT).new $(PORT_INPUT); }; rm -f $(PORT_INPUT).new)
endif
PORT_CHECK_FLAGS ?= --vram --commands
PORT_FRAMES    ?= $(shell sed -n 's/^\# length: *\([0-9]*\).*/\1/p' $(PORT_INPUT) 2>/dev/null)
PORT_CHECK_DIR  = $(BUILD_DIR)/port-check-$(PORT_SCRIPT)
PORT_EMU_LOG    = $(PORT_CHECK_DIR)/emu.$(PORT_FRAMES).log
PORT_TRACE      = $(PORT_CHECK_DIR)/emu.$(PORT_FRAMES).trace
PORT_HOOKS      = $(PORT_CHECK_DIR)/hooks.txt
# (the sound's writes that differ for a known reason, with it)
PORT_SOUND_FILE = port/ref/$(PORT_SCRIPT).$(VERSION).sound.txt
PORT_SOUND_KNOWN = $(if $(wildcard $(PORT_SOUND_FILE)),--known $(PORT_SOUND_FILE))

# The memory card a script starts with, if it says one (its "# card:" line,
# port/tools/card_input.py): the emulator's in start.emu.mcd, played with in
# emu.mcd, and the port's.  "after SCRIPT": what that one's run left, each
# the other's.  Without the line both have a blank card.
PORT_CARD        := $(shell sed -n 's/^\# card: *//p' $(PORT_INPUT) 2>/dev/null)
PORT_CARD_EVENTS := $(shell sed -n 's/^\# card-events: *//p' $(PORT_INPUT) 2>/dev/null)
PORT_CARD_FROM   := $(if $(filter after,$(PORT_CARD)),$(BUILD_DIR)/port-check-$(lastword $(PORT_CARD)))
ifneq ($(filter-out none,$(PORT_CARD)),)
PORT_CARD_EMU     = $(PORT_CHECK_DIR)/start.emu.mcd
PORT_CARD_PORT    = $(PORT_CHECK_DIR)/start.port.mcd
# (written only when it changes, so that the recording stays)
$(PORT_CARD_EMU) $(PORT_CARD_PORT): always
	@mkdir -p $(PORT_CHECK_DIR)
	$(PYTHON) port/tools/card_input.py --card $(VERSION) $(PORT_SCRIPT) $@ \
		$(if $(PORT_CARD_FROM),$(PORT_CARD_FROM)/$(if $(findstring start.emu,$@),port,emu).mcd)
endif
# (the directory the run's cards are in: port-ram-check has its own)
port_card_copy  = $(if $(PORT_CARD_EMU),cp $(PORT_CHECK_DIR)/start.$(2).mcd $(1)/$(2).mcd)
port_card_file  = $(if $(PORT_CARD_EMU),$(1).mcd,none)
port_card_run   = $(if $(PORT_CARD),PSX_RUN_CARD1=$(call port_card_file,$(1)/emu) PSX_RUN_CARD_EVENT="$(PORT_CARD_EVENTS)")
port_card_flags = $(if $(PORT_CARD),--card1 $(call port_card_file,$(1)/port) \
	$(foreach e,$(PORT_CARD_EVENTS),--card-event $(subst $(comma),$(comma)1$(comma),$(e))))

# (rewritten only when what it holds changes, so that the recording stays)
$(PORT_HOOKS): port-check-build always
	@mkdir -p $(PORT_CHECK_DIR)
	$(PORT_EXE) --timing-hooks | $(PYTHON) $(TOOLS_DIR)/port_hooks.py $(VERSION) $(ELF) $(PORT_EXE) $(PORT_CHECK_DIR)/skip.txt \
		$(patsubst src/%.c,$(PORT_CHECK_BUILD)/CMakeFiles/game.dir/gen/vars/%.c.o,$(wildcard src/*.c)) > $@.new
	$(PYTHON) port/tools/port_unset.py hooks $(ELF) >> $@.new
	@if cmp -s $@.new $@; then rm $@.new; else mv $@.new $@; fi

$(PORT_EMU_LOG): $(CUE) $(PORT_INPUT) $(PORT_HOOKS) $(PSX_RUN) $(PORT_CARD_EMU)
	$(call port_card_copy,$(PORT_CHECK_DIR),emu)
	$(call port_card_run,$(PORT_CHECK_DIR)) PSX_RUN_MDEC=1 PSX_RUN_SPULOG=$(PORT_CHECK_DIR)/emu.spulog PSX_RUN_SPULOG_CD=1 PSX_RUN_SPULOG_RAM=0 PSX_RUN_GPULOG=$@.part PSX_RUN_GPULOG_FRAMES=1-$(PORT_FRAMES) PSX_RUN_TRACE=$(PORT_TRACE) \
		PSX_RUN_HOOKS=$(PORT_HOOKS) nice -n 10 $(PSX_RUN) $(PSX_CORE) $(CUE) \
		$(PORT_CHECK_DIR) $(PORT_FRAMES) $(PORT_INPUT)
	mv $@.part $@

# (a build of its own: each of the game's functions tells port/host/timing.c)
port-check-build: exe
	cmake -S port -B $(PORT_CHECK_BUILD) -G Ninja -DPORT_VERSION=$(VERSION) -DPORT_TIMING=ON -DPORT_SDL=OFF $(PORT_FLAGS)
	cmake --build $(PORT_CHECK_BUILD)

port-check: port-check-build $(PORT_EMU_LOG) $(PORT_CARD_PORT)
	$(call port_card_copy,$(PORT_CHECK_DIR),port)
	$(PYTHON) port/tools/port_unset.py values $(ELF) $(PORT_TRACE) $(PORT_CHECK_DIR)/unset.txt
	status=0; nice -n 10 $(PORT_EXE) --headless -q --frames $(PORT_FRAMES) --input $(PORT_INPUT) \
		--unset $(PORT_CHECK_DIR)/unset.txt --timing $(PORT_TRACE) --timing-skip $(PORT_CHECK_DIR)/skip.txt --gpulog $(PORT_CHECK_DIR)/port.log --spulog $(PORT_CHECK_DIR)/port.spulog \
		$(call port_card_flags,$(PORT_CHECK_DIR)) $(PORT_RUN_FLAGS) disc/$(VERSION)/*.cue || status=1; \
	$(PORT_CHECK_BUILD)/port_check --frames 8-$(PORT_FRAMES) $(PORT_EXCEPTIONS) $(PORT_CHECK_FLAGS) $(PORT_EMU_LOG) $(PORT_CHECK_DIR)/port.log || status=1; \
	$(PORT_CHECK_BUILD)/spu_check --frames 8-$(PORT_FRAMES) $(PORT_SOUND_KNOWN) $(PORT_CHECK_DIR)/emu.spulog $(PORT_CHECK_DIR)/port.spulog || status=1; \
	exit $$status

# port-check, port-ram-check and port-exceptions-check in every mission that
# the menus lead to (port/tools/mission_input.py), PORT_JOBS at a time.  The
# logs are in build/<v>/missions/; the recordings, up to 700 MB a mission, stay.
# (the disc's image comes first: the jobs would each write it, and read another's half)
PORT_MISSIONS ?= $(shell python3 port/tools/mission_input.py --list)
PORT_JOBS     ?= 6
PORT_CHECK_ONE = if $(MAKE) -k -o port-check-build -o exe VERSION=$(VERSION) PORT_SCRIPT={} port-check port-ram-check \
	port-exceptions-check > $(BUILD_DIR)/missions/{}.log 2>&1 < /dev/null \
	&& $(PYTHON) $(1) --played $(VERSION) {} $(ELF) $(BUILD_DIR)/port-check-{}$(2) >> $(BUILD_DIR)/missions/{}.log 2>&1; then \
		echo "$(VERSION) {}: the same; $$(tail -n 1 $(BUILD_DIR)/missions/{}.log)"; \
	else echo "$(VERSION) {}: FAILED, $(BUILD_DIR)/missions/{}.log"; exit 1; fi
# (the scripts, their maker, where in their directory it looks)
port_check_all = @printf '%s\n' $(1) | xargs -r -P $(PORT_JOBS) -I{} bash -c '$(call PORT_CHECK_ONE,$(2),$(3))'
port-check-missions: port-check-build $(CUE) $(PSX_RUN) $(GPU_ORACLE)
	@mkdir -p $(BUILD_DIR)/missions
	$(call port_check_all,$(PORT_MISSIONS),port/tools/mission_input.py,/ram)

# eu's in French, and its menus in English (the others' are the other way round)
port-check-french: port-check-build $(CUE) $(PSX_RUN) $(GPU_ORACLE)
	@test $(VERSION) = eu || { echo "port-check-french: only eu has two languages"; exit 1; }
	$(MAKE) VERSION=eu PORT_MISSIONS="$(shell python3 port/tools/mission_input.py --list-french)" port-check-missions

# Games of two, and games won and lost (port/tools/play_input.py)
PORT_PLAYS ?= $(shell python3 port/tools/play_input.py --list)
port-check-plays: port-check-build $(CUE) $(PSX_RUN) $(GPU_ORACLE)
	@mkdir -p $(BUILD_DIR)/missions
	$(call port_check_all,$(PORT_PLAYS),port/tools/play_input.py,/ram)

# Missions played to their ends (docs/PORT.md): a bot (port/tools/bot, only
# in this build) plays PLAN in step with the emulator and its pads become
# tools/inputs/played-PLAN.<v>.txt, which port-check-played plays again, in
# the emulator and in the port, without a bot: the game's variables are the
# same at each of the script's checkpoints.
PORT_BOT_BUILD = build/port-bot-$(VERSION)
PLAN          ?= m2c
VARIANTS      ?= 0-15
port-bot: exe
	cmake -S port -B $(PORT_BOT_BUILD) -G Ninja -DPORT_VERSION=$(VERSION) -DPORT_TIMING=ON -DPORT_BOT=ON -DPORT_SDL=OFF $(PORT_FLAGS)
	cmake --build $(PORT_BOT_BUILD)

port-bot-play: port-bot $(PSX_RUN)
	$(PYTHON) port/tools/bot_play.py port/tools/bot/plans/$(PLAN).txt $(TOOLS_DIR)/inputs/played-$(PLAN).$(VERSION).txt \
		--keep $(BUILD_DIR)/bot/$(PLAN) --variants $(VARIANTS) --jobs $(PORT_JOBS)

PORT_PLAYED ?= $(patsubst $(TOOLS_DIR)/inputs/%.$(VERSION).txt,%,$(wildcard $(TOOLS_DIR)/inputs/played-*.$(VERSION).txt))
port-check-played: port-check-build $(CUE) $(PSX_RUN)
	@mkdir -p $(BUILD_DIR)/missions
	@printf '%s\n' $(PORT_PLAYED) | xargs -r -P $(PORT_JOBS) -I{} bash -c 'if $(MAKE) -k -o port-check-build -o exe VERSION=$(VERSION) \
		PORT_SCRIPT={} port-ram-check $$(grep -q "^. card:" $(TOOLS_DIR)/inputs/{}.$(VERSION).txt && echo port-played-card) \
		> $(BUILD_DIR)/missions/{}.log 2>&1 < /dev/null; then echo "$(VERSION) {}: the same"; \
		else echo "$(VERSION) {}: FAILED, $(BUILD_DIR)/missions/{}.log"; exit 1; fi'

# (and what a script that says its card has saved on it)
port-played-card: port-ram-check
	$(PYTHON) port/tools/card_input.py --played $(VERSION) $(PORT_SCRIPT) $(ELF) $(PORT_RAM_DIR)

# The memory card (docs/PORT.md, "The memory card"): each script and card of
# port/tools/card_input.py, and the two cards afterwards.  The first one's
# cards are the start of others.
PORT_CARDS ?= $(shell python3 port/tools/card_input.py --list)
port-check-cards: port-check-build $(CUE) $(PSX_RUN) $(GPU_ORACLE)
	@mkdir -p $(BUILD_DIR)/missions
	$(call port_check_all,$(filter card-save,$(PORT_CARDS)),port/tools/card_input.py)
	$(call port_check_all,$(filter-out card-save,$(PORT_CARDS)),port/tools/card_input.py)

# The pixels PCSX-ReARMed's GPU plugin draws wrong: where it and the port
# differ and Mednafen's GPU draws the port's (tools/src/gpu_oracle.c), a list
# for port_check (--exceptions).  port-exceptions writes it from the
# emulator's recording, port-exceptions-check says that it is still that and
# that Mednafen draws no pixel as the emulator's plugin.
PORT_EXC_FILE    = port/ref/$(PORT_SCRIPT).$(VERSION).pixels.txt
PORT_EXCEPTIONS  = $(if $(wildcard $(PORT_EXC_FILE)),--exceptions $(PORT_EXC_FILE))
GPU_ORACLE       = build/tools/gpu_oracle
GPU_ORACLE_MED   = build/tools/gpu_oracle.src/mednafen/src/psx
GPU_ORACLE_FLAGS = -O2 -w -I $(TOOLS_DIR)/src/mednafen_shim -I $(GPU_ORACLE_MED)

$(GPU_ORACLE_MED)/gpu_core.cpp: $(TOOLS_DIR)/get_gpu_oracle.sh
	$(TOOLS_DIR)/get_gpu_oracle.sh

$(GPU_ORACLE): $(TOOLS_DIR)/src/gpu_oracle.c $(TOOLS_DIR)/src/gpu_oracle_mednafen.cpp $(TOOLS_DIR)/src/mednafen_shim/psx.h \
		port/gpu/gpu.c port/gpu/gpu_soft.c port/gpu/gpu.h port/gpu/gpu_soft.h $(GPU_ORACLE_MED)/gpu_core.cpp
	@mkdir -p $@.o
	for f in $(GPU_ORACLE_MED)/gpu_core $(GPU_ORACLE_MED)/gpu_polygon $(GPU_ORACLE_MED)/gpu_line $(GPU_ORACLE_MED)/gpu_sprite \
		$(TOOLS_DIR)/src/gpu_oracle_mednafen; do $(CXX) $(GPU_ORACLE_FLAGS) -c -o $@.o/$$(basename $$f).o $$f.cpp || exit 1; done
	$(CC) -std=c11 -O2 -Wall -o $@ $(TOOLS_DIR)/src/gpu_oracle.c port/gpu/gpu.c port/gpu/gpu_soft.c $@.o/*.o -lstdc++ -lm

port-exceptions: $(GPU_ORACLE) $(PORT_EMU_LOG)
	$(GPU_ORACLE) --frames 8-$(PORT_FRAMES) $(PORT_EMU_LOG)
	{ echo "# make VERSION=$(VERSION) PORT_SCRIPT=$(PORT_SCRIPT) port-exceptions: the pixels the emulator's GPU plugin draws wrong"; \
	  echo "# (FRAME X,Y HASH-OF-THE-TWO-VALUES; docs/PORT.md, \"Where the emulator is wrong\")"; \
	  $(GPU_ORACLE) --frames 8-$(PORT_FRAMES) --exceptions $(PORT_EMU_LOG); } > $(PORT_EXC_FILE)

port-exceptions-check: $(GPU_ORACLE) $(PORT_EMU_LOG)
	$(GPU_ORACLE) --frames 8-$(PORT_FRAMES) $(PORT_EMU_LOG)
	$(GPU_ORACLE) --frames 8-$(PORT_FRAMES) --exceptions $(PORT_EMU_LOG) > $(PORT_CHECK_DIR)/pixels.txt
	sed '/^#/d' $(wildcard $(PORT_EXC_FILE)) < /dev/null > $(PORT_CHECK_DIR)/pixels.want
	cmp $(PORT_CHECK_DIR)/pixels.want $(PORT_CHECK_DIR)/pixels.txt

# The game's variables against the emulator's RAM at the script's
# checkpoints (its "# frames:" line), the port on the emulator's timing as
# in port-check (port/host/digest.c, port/tools/ram_compare.py).  What
# differs for a known reason is in port/ref/ram_known.txt, with it.
PORT_RAM_FRAMES ?= $(shell sed -n 's/^\# frames: *//p' $(PORT_INPUT) 2>/dev/null)
PORT_RAM_DIR     = $(PORT_CHECK_DIR)/ram
PORT_RAM_KNOWN   = port/ref/ram_known.txt

port-ram-check: port-check-build $(CUE) $(PORT_HOOKS) $(PSX_RUN) $(PORT_CARD_EMU) $(PORT_CARD_PORT)
	@test -n "$(PORT_RAM_FRAMES)" || { echo "$(PORT_INPUT) has no '# frames:' line"; exit 1; }
	@mkdir -p $(PORT_RAM_DIR)
	$(call port_card_copy,$(PORT_RAM_DIR),emu)
	$(call port_card_copy,$(PORT_RAM_DIR),port)
	$(call port_card_run,$(PORT_RAM_DIR)) PSX_RUN_MDEC=1 PSX_RUN_TRACE=$(PORT_RAM_DIR)/emu.trace PSX_RUN_HOOKS=$(PORT_HOOKS) PSX_RUN_RAM_AT=DrawOTag \
		nice -n 10 $(PSX_RUN) $(PSX_CORE) $(CUE) $(PORT_RAM_DIR) $(PORT_RAM_FRAMES) $(PORT_INPUT) >/dev/null
	$(PYTHON) port/tools/port_unset.py values $(ELF) $(PORT_RAM_DIR)/emu.trace $(PORT_RAM_DIR)/unset.txt
	nice -n 10 $(PORT_EXE) --headless -q --no-sound --frames $$(tail -n 1 $(PORT_RAM_DIR)/emu.trace | cut -d' ' -f1) \
		--input $(PORT_INPUT) --unset $(PORT_RAM_DIR)/unset.txt --timing $(PORT_RAM_DIR)/emu.trace --timing-skip $(PORT_CHECK_DIR)/skip.txt --digest-log $(PORT_RAM_DIR)/port \
		--digest-at $(PORT_RAM_FRAMES) $(call port_card_flags,$(PORT_RAM_DIR)) disc/$(VERSION)/*.cue
	status=0; for f in $(subst $(comma), ,$(PORT_RAM_FRAMES)); do \
		printf 'frame %s: ' $$f; \
		test $(PORT_RAM_DIR)/port.$$f.ram -nt $(PORT_RAM_DIR)/$$f.ram \
			|| { echo "the port wrote no RAM image"; status=1; continue; }; \
		$(PYTHON) port/tools/ram_compare.py --gen $(PORT_CHECK_BUILD)/gen --mask $(PORT_RAM_DIR)/port.mask \
			$(if $(wildcard $(PORT_RAM_KNOWN)),--allow $(PORT_RAM_KNOWN)) $(PORT_RAM_FLAGS) \
			$(PORT_RAM_DIR)/$$f.ram $(PORT_RAM_DIR)/port.$$f.ram || status=1; \
	done; exit $$status

# The committed references (docs/PORT.md, "References"): every 50th frame of
# the port's own run of the script (its own timing, no emulator), the
# picture's hash and the digest of the game's variables.  port-ref writes
# them, port-ref-check compares.
PORT_REF         = port/ref/$(PORT_SCRIPT).$(VERSION).txt
PORT_REF_RUN     = mkdir -p $(PORT_CHECK_DIR) && nice -n 10 build/port-$(VERSION)/mechajudgela --headless -q \
	--no-sound --frames $(PORT_FRAMES) --input $(PORT_INPUT) --digest-log $(PORT_CHECK_DIR)/ref.all \
	disc/$(VERSION)/*.cue && awk '$$1 % 50 == 0' $(PORT_CHECK_DIR)/ref.all > $(PORT_CHECK_DIR)/ref.txt

port-ref: port
	$(PORT_REF_RUN)
	{ echo "# make VERSION=$(VERSION) port-ref: the port's run of $(PORT_INPUT), every"; \
	  echo "# 50th frame: its number, the picture's hash, the digest of the game's variables."; \
	  cat $(PORT_CHECK_DIR)/ref.txt; } > $(PORT_REF)

port-ref-check: port
	$(PORT_REF_RUN)
	@grep -v '^#' $(PORT_REF) > $(PORT_CHECK_DIR)/ref.want
	@if cmp -s $(PORT_CHECK_DIR)/ref.want $(PORT_CHECK_DIR)/ref.txt; then \
		echo "$(PORT_REF): every picture and the game's variables the same"; \
	else \
		diff $(PORT_CHECK_DIR)/ref.want $(PORT_CHECK_DIR)/ref.txt | head -5; \
		echo "$(PORT_REF): differs (above, < the reference: frame, picture, variables)"; exit 1; \
	fi

### Upstream's lane (TheGh0stShip's tooling, us only): each matching unit
### of config/us/matching_units.json compiled on its own and compared with
### the retail bytes, its own splat split under build/upstream/, and the
### objdiff report.  Kept until its units move into their objects
### (docs/ROADMAP.md, phase 4).
UNITS_EXE := baseroms/us/SLUS_007.39
UNITS_ENV  = PATH="$(CURDIR)/$(TOOLCHAIN)/mipsel-binutils/root/usr/bin:$$PATH" \
	LD_LIBRARY_PATH="$(CURDIR)/$(TOOLCHAIN)/mipsel-binutils/root/usr/lib/x86_64-linux-gnu$${LD_LIBRARY_PATH:+:$$LD_LIBRARY_PATH}" \
	MIPSEL_PREFIX=$$(command -v mipsel-linux-gnu-as >/dev/null && echo mipsel-linux-gnu- || echo $(CROSS))

$(UNITS_EXE): .disc.us.ok $(TOOLS_DIR)/layout.py
	@mkdir -p $(dir $@)
	$(PYTHON) $(TOOLS_DIR)/layout.py --exe us $@
	$(PYTHON) $(TOOLS_DIR)/verify_exe.py $@

units-split: $(UNITS_EXE)
	$(PYTHON) -m splat split config/us/splat.yaml 2>&1 | grep -vE '%\||it/s\]' | tail -3

function-inventory: units-split
	$(PYTHON) $(TOOLS_DIR)/inventory_functions.py build/upstream/asm/main.s build/us/function_candidates.json

verify-matching: $(UNITS_EXE)
	$(UNITS_ENV) $(PYTHON) $(TOOLS_DIR)/verify_matching_units.py

verify-noncode: $(UNITS_EXE)
	$(PYTHON) $(TOOLS_DIR)/verify_noncode.py

sweep-candidates: $(UNITS_EXE)
	$(UNITS_ENV) $(PYTHON) $(TOOLS_DIR)/sweep_candidate_compilers.py

report:
	$(PYTHON) $(TOOLS_DIR)/generate_decomp_report.py

units-check: function-inventory verify-matching verify-noncode report
	$(PYTHON) -m unittest discover -s tests -t . -v

offline-decomp-status:
	$(PYTHON) $(TOOLS_DIR)/offline_decomp.py status

# keeps build/tools/ (the emulator, the sector helper), which no version owns
clean: assets-kept
	rm -rf asm assets .version $(BASENAME).*.ld undefined_*_auto.*.txt
	find build -mindepth 1 -maxdepth 1 ! -name tools -exec rm -rf {} + 2>/dev/null || true
	rm -f include/macro.inc include/labels.inc include/gte_macros.inc include/include_asm.h

distclean: clean
	rm -rf build disc .disc.*.ok $(VENV) $(TOOLCHAIN) baseroms
