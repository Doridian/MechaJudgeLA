# MechaJudgeLA, a port of Future Cop: L.A.P.D. (Electronic Arts, 1998)
# built from this decompilation.  See docs/PORT.md.
#
# Reads the version's extract and build (make VERSION=us extract && make
# VERSION=us: port/tools/exe_data.py reads the link's symbols and the
# executable), or without them the snapshot of what it reads there
# (port/snapshot/<v>; docs/PORT.md, "The snapshot"):
#   cmake -S port -B build/port -G Ninja -DCMAKE_C_COMPILER=clang
#   cmake --build build/port
#   build/port/mechajudgela "disc/us/<the disc>.cue"
#
# The game's C (src/), the port's Psy-Q libraries (port/psyq, port/gte,
# port/gpu, port/spu, port/mdec, port/xa) and the host (port/host) are
# compiled as ordinary C by the host's compiler, clang or gcc, with its
# pointer size, into one program.  Adapted from FutureTankSR's
# port/CMakeLists.txt (the same author: NOTICES.md).
cmake_minimum_required(VERSION 3.20)
project(mechajudgela C)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
if(NOT CMAKE_BUILD_TYPE AND EMSCRIPTEN)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "the build type" FORCE) # (DWARF limits what wasm-opt does)
elseif(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE RelWithDebInfo CACHE STRING "the build type" FORCE)
endif()

set(PORT_VERSION us CACHE STRING "the version to build: us, eu or de")
set_property(CACHE PORT_VERSION PROPERTY STRINGS us eu de)
if(NOT PORT_VERSION MATCHES "^(us|eu|de)$")
    message(FATAL_ERROR "PORT_VERSION is us, eu or de, not ${PORT_VERSION}")
endif()
string(TOUPPER "VERSION_${PORT_VERSION}" PORT_VERSION_DEFINE)
option(PORT_SDL "a window, sound and input (SDL2); off: headless only" ON)
option(PORT_GL "the OpenGL 3.3 renderer (libepoxy; needs PORT_SDL)" ON)
option(PORT_STATIC "SDL2 and libepoxy linked into the program (Windows' way: docs/PORT.md, \"Packages\")" ${WIN32})
option(PORT_SANITIZE "AddressSanitizer and UndefinedBehaviorSanitizer, for the game and the host" OFF)
option(PORT_MSAN "MemorySanitizer (clang, PORT_SDL=OFF): what is read and was never set; it goes on after a report" OFF)
option(PORT_BOT "--bot: a program that plays (port/tools/bot), to record pads for the tests" OFF)
option(PORT_TIMING "for make port-check: --timing at each of the game's functions and reads of its clocks" OFF)
option(PORT_GAME "the game itself; off: the libraries and their tests only (no extract)" ON)
option(PORT_COMPILE_ONLY "the game compiled and linked without an extract, to check that it does: it can't be played" OFF)

get_filename_component(ROOT "${CMAKE_CURRENT_SOURCE_DIR}/.." ABSOLUTE)
set(PORT ${CMAKE_CURRENT_SOURCE_DIR})
set(GEN ${CMAKE_CURRENT_BINARY_DIR}/gen)
file(MAKE_DIRECTORY ${GEN}/tu)
find_package(Python3 REQUIRED COMPONENTS Interpreter)
if(EMSCRIPTEN)
    include(${PORT}/web/web.cmake)
elseif(NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
    message(WARNING "a host with ${CMAKE_SIZEOF_VOID_P}-byte pointers: the port is written for 64-bit (LP64) hosts first")
endif()
enable_testing()
if(WIN32)
    # one file each: MinGW's runtime inside (winpthreads has clock_gettime
    # and nanosleep), and no link time in the headers, so that a build is the
    # same every time
    add_link_options(-static)
    if(NOT CMAKE_C_COMPILER_TARGET MATCHES "windows-gnu$") # (zig's MinGW has both its own way)
        add_link_options(-Wl,--no-insert-timestamp)
        link_libraries(-l:libwinpthread.a)
    endif()
    link_libraries(comdlg32)
endif()

# for everything: the version, the host's C
set(PORT_DEFS TARGET_PC ${PORT_VERSION_DEFINE}=1 PORT_VERSION_NAME="${PORT_VERSION}")
# (locals start zeroed, so that a read of an unset one is the same on every run)
set(PORT_C_FLAGS -fsigned-char -fno-strict-aliasing -fwrapv -ffp-contract=off -fno-common
    -ftrivial-auto-var-init=zero)
if(WIN32)
    list(APPEND PORT_C_FLAGS -mno-ms-bitfields) # (the disc's structs have bitfields, laid out as GCC does)
endif()
if(PORT_SANITIZE)
    # (not null: the game takes the address of a field at 0 of objects that
    # may be NULL, to compare it; a real access to one stops the run anyway)
    list(APPEND PORT_C_FLAGS -fsanitize=address,undefined -fno-sanitize=null -fno-omit-frame-pointer)
    if(CMAKE_C_COMPILER_ID MATCHES Clang)
        # (the actors' handlers are called through one type, an actor of any kind)
        list(APPEND PORT_C_FLAGS -fno-sanitize=function)
    endif()
    add_link_options(-fsanitize=address,undefined)
elseif(PORT_MSAN)
    list(REMOVE_ITEM PORT_C_FLAGS -ftrivial-auto-var-init=zero)
    list(APPEND PORT_C_FLAGS -fsanitize=memory -fsanitize-recover=memory -fsanitize-memory-track-origins
        -fsanitize-ignorelist=${PORT}/msan_ignore.txt -fno-omit-frame-pointer)
    add_link_options(-fsanitize=memory)
endif()

# ---- the Psy-Q libraries the game calls ----
add_library(psyq_headers INTERFACE)
target_compile_definitions(psyq_headers INTERFACE ${PORT_DEFS})
target_include_directories(psyq_headers INTERFACE ${ROOT}/include ${PORT}/include)
find_library(MATH_LIBRARY m)
# port_library(name sources...): one of them, its directory on the path
function(port_library name)
    list(TRANSFORM ARGN PREPEND ${PORT}/ OUTPUT_VARIABLE srcs)
    add_library(${name} STATIC ${srcs})
    get_filename_component(dir ${CMAKE_CURRENT_SOURCE_DIR}/${ARGV1} DIRECTORY)
    target_include_directories(${name} PUBLIC ${dir})
    target_link_libraries(${name} PUBLIC psyq_headers)
    if(MATH_LIBRARY)
        target_link_libraries(${name} PUBLIC ${MATH_LIBRARY})
    endif()
    target_compile_options(${name} PRIVATE -std=gnu11 ${PORT_C_FLAGS} -Wall -Wextra -Wno-unused-parameter)
endfunction()
port_library(psx_gte gte/gte.c gte/gte_macros.c gte/libgte.c)
port_library(psx_gpu gpu/gpu.c gpu/gpu_soft.c gpu/libgpu.c)
port_library(psx_spu spu/spu.c spu/resample.c spu/libspu.c)
port_library(psx_mdec mdec/mdec.c mdec/vlc.c mdec/str.c mdec/libpress.c)
port_library(psx_xa xa/xa.c)
port_library(psyq psyq/libapi.c psyq/libetc.c psyq/libcd.c psyq/libcd_stream.c psyq/libcard.c
    psyq/libc.c psyq/libpad.c)
target_link_libraries(psyq PUBLIC psx_mdec psx_spu psx_xa)
set(PSYQ_LIBS psyq psx_gte psx_gpu psx_spu psx_mdec psx_xa)

# ---- the libraries' tests (none needs a disc): ctest ----
function(port_test name src)
    if(PORT_WASM_TARGET STREQUAL "web")
        return() # (they are node's: port/web/web.cmake)
    endif()
    add_executable(test_${name} ${PORT}/${src})
    target_link_libraries(test_${name} PRIVATE ${ARGN})
    target_compile_options(test_${name} PRIVATE -std=gnu11 ${PORT_C_FLAGS} -Wall)
    add_test(NAME ${name} COMMAND test_${name})
endfunction()
port_test(gpu gpu/tests/test_gpu.c psx_gpu)
port_test(spu spu/tests/test_spu.c psx_spu)
port_test(mdec mdec/tests/test_mdec.c psx_mdec)
if(TARGET test_mdec) # (not in the page's build)
    target_sources(test_mdec PRIVATE ${PORT}/tests/no_timing.c)
endif()
port_test(gte tests/test_gte.c psx_gte)
port_test(xa xa/tests/test_xa.c psx_xa)

# ---- SDL and OpenGL ----
if(PORT_SDL AND EMSCRIPTEN)
    # (emscripten's own SDL2)
    add_library(port_sdl INTERFACE)
    target_compile_definitions(port_sdl INTERFACE PORT_HAVE_SDL PORT_WEB)
    target_compile_options(port_sdl INTERFACE -sUSE_SDL=2)
    target_link_options(port_sdl INTERFACE -sUSE_SDL=2)
elseif(PORT_SDL)
    find_package(SDL2 REQUIRED)
    add_library(port_sdl INTERFACE)
    target_compile_definitions(port_sdl INTERFACE PORT_HAVE_SDL)
    if(PORT_STATIC)
        if(NOT TARGET SDL2::SDL2-static)
            message(FATAL_ERROR "PORT_STATIC needs SDL2's static library (SDL2::SDL2-static)")
        endif()
        target_link_libraries(port_sdl INTERFACE SDL2::SDL2-static)
    elseif(TARGET SDL2::SDL2)
        target_link_libraries(port_sdl INTERFACE SDL2::SDL2)
    else()
        target_include_directories(port_sdl INTERFACE ${SDL2_INCLUDE_DIRS})
        target_link_libraries(port_sdl INTERFACE ${SDL2_LIBRARIES})
    endif()
endif()
if(PORT_GL AND PORT_SDL)
    if(NOT EMSCRIPTEN AND NOT APPLE) # (macOS: the system's OpenGL, gpu/gl_api.h)
        find_package(PkgConfig REQUIRED)
        pkg_check_modules(EPOXY REQUIRED IMPORTED_TARGET epoxy)
    endif()
    port_library(psx_gpu_gl gpu/gpu_gl.c gpu/gl_wide.c gpu/gl_precise.c gte/gte_precise.c)
    target_include_directories(psx_gpu_gl PUBLIC ${PORT}/gte)
    target_compile_definitions(psx_gpu_gl PUBLIC PORT_HAVE_GL)
    if(APPLE)
        target_link_libraries(psx_gpu_gl PUBLIC "-framework OpenGL")
    elseif(PORT_STATIC)
        # (its header's declarations are a DLL's otherwise)
        find_library(EPOXY_STATIC_LIBRARY NAMES libepoxy.a HINTS ${EPOXY_LIBRARY_DIRS} REQUIRED)
        target_include_directories(psx_gpu_gl PUBLIC ${EPOXY_INCLUDE_DIRS})
        target_compile_definitions(psx_gpu_gl PUBLIC EPOXY_PUBLIC=extern)
        target_link_libraries(psx_gpu_gl PUBLIC ${EPOXY_STATIC_LIBRARY})
    elseif(NOT EMSCRIPTEN)
        target_link_libraries(psx_gpu_gl PUBLIC PkgConfig::EPOXY)
    endif()
endif()
if(PORT_GL AND PORT_SDL AND NOT EMSCRIPTEN)
    port_test(gl gpu/tests/test_gl.c psx_gpu_gl psx_gpu port_sdl)
    set_tests_properties(gl PROPERTIES SKIP_RETURN_CODE 77)
    # a GPU recording (--gpulog) through both renderers (docs/PORT.md)
    add_executable(gl_replay gpu/tools/gl_replay.c)
    target_link_libraries(gl_replay PRIVATE psx_gpu_gl psx_gpu port_sdl)
    target_compile_options(gl_replay PRIVATE -std=gnu11 ${PORT_C_FLAGS} -Wall)
endif()

# ---- the host's parts that need no game, and their test ----
# (the original discs' sha1: fc.<v>.sha1's .bin)
set(DISC_SUMS "/* the original discs' .bin (fc.<v>.sha1) */\n")
foreach(v us eu de)
    file(STRINGS ${ROOT}/fc.${v}.sha1 line REGEX "\\.bin$")
    string(SUBSTRING "${line}" 0 40 sum)
    if(NOT sum MATCHES "^[0-9a-f]+$")
        message(FATAL_ERROR "fc.${v}.sha1: no .bin's sha1")
    endif()
    string(APPEND DISC_SUMS "#define DISC_SHA1_${v} \"${sum}\"\n")
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${ROOT}/fc.${v}.sha1)
endforeach()
file(CONFIGURE OUTPUT ${GEN}/disc_sums.h CONTENT "${DISC_SUMS}" @ONLY)
add_library(port_host STATIC host/paths.c host/settings.c host/sha1.c host/zip.c host/disc.c host/discfind.c host/beside.c
    host/cards.c host/input.c host/pace.c host/drift.c)
target_include_directories(port_host PUBLIC ${PORT}/host ${GEN})
target_link_libraries(port_host PUBLIC psyq_headers)
if(PORT_SDL)
    target_link_libraries(port_host PUBLIC port_sdl)
endif()
if(MATH_LIBRARY)
    target_link_libraries(port_host PUBLIC ${MATH_LIBRARY})
endif()
port_test(pace tests/test_pace.c port_host)
if(NOT EMSCRIPTEN AND NOT WIN32) # (its link is UDP between two of this machine's)
    port_test(net tests/test_net.c)
    target_sources(test_net PRIVATE ${PORT}/net/session.c ${PORT}/net/link.c ${PORT}/net/rtc.c)
    target_link_libraries(test_net PRIVATE psyq_headers)
endif()
port_test(host tests/test_host.c port_host)
target_compile_options(port_host PRIVATE -std=gnu11 ${PORT_C_FLAGS} -Wall -Wextra -Wno-unused-parameter)

# ---- the port's run against an emulator's (make port-check) ----
if(NOT EMSCRIPTEN)
    add_executable(port_check tools/port_check.c)
    target_link_libraries(port_check PRIVATE psx_gpu)
    target_compile_options(port_check PRIVATE -std=gnu11 -O2 -Wall)
    add_executable(spu_check tools/spu_check.c)
    target_compile_options(spu_check PRIVATE -std=gnu11 -O2 -Wall)
endif()

if(NOT PORT_GAME)
    return()
endif()

# ---- what exe_data.py reads: the extract (asm/, assets/, build/<v>/: one
# version at a time) and the PlayStation build's link, or the snapshot of
# what it reads there ----
set(PORT_SNAPSHOT OFF CACHE BOOL "build from port/snapshot/<v>, without an extract")
set(EXTRACTED "")
if(EXISTS ${ROOT}/.version)
    file(READ ${ROOT}/.version EXTRACTED)
    string(STRIP "${EXTRACTED}" EXTRACTED)
endif()
set(PSX_ELF ${ROOT}/build/${PORT_VERSION}/fc.${PORT_VERSION}.elf)
if(PORT_COMPILE_ONLY)
    set(PSX_ELF "")
    set(EXE_DATA_INPUT --compile-only)
elseif(PORT_SNAPSHOT)
    set(PSX_ELF ${PORT}/snapshot/${PORT_VERSION}/symbols.txt ${PORT}/snapshot/${PORT_VERSION}/exe.json)
    set(EXE_DATA_INPUT --snapshot ${PORT}/snapshot/${PORT_VERSION} --strict)
elseif(NOT EXTRACTED STREQUAL PORT_VERSION OR NOT EXISTS ${PSX_ELF})
    message(FATAL_ERROR "no extract and build of ${PORT_VERSION}: make VERSION=${PORT_VERSION} extract && "
        "make VERSION=${PORT_VERSION} first, -DPORT_SNAPSHOT=ON (docs/PORT.md, \"The snapshot\"), or -DPORT_GAME=OFF")
endif()
find_program(NM NAMES llvm-nm nm REQUIRED)
if(NOT PORT_COMPILE_ONLY AND NOT PORT_SNAPSHOT)
    set(EXE_DATA_INPUT --nm ${NM})
endif()
# (the C is read through clang's AST, whatever compiles it)
if(CMAKE_C_COMPILER_ID MATCHES "Clang")
    set(PORT_AST_CLANG ${CMAKE_C_COMPILER} CACHE FILEPATH "the clang exe_data.py reads the C with")
else()
    find_program(PORT_AST_CLANG clang REQUIRED DOC "the clang exe_data.py reads the C with")
endif()

# (macOS: the SDK that CMake gives its own compiles)
set(AST_ENV)
if(APPLE AND IS_ABSOLUTE "${CMAKE_OSX_SYSROOT}")
    set(AST_ENV ${CMAKE_COMMAND} -E env SDKROOT=${CMAKE_OSX_SYSROOT})
endif()

# ---- the game's C: each src/<object>.c through gen/tu/<object>.c, which
# adds the executable's data the C declares and no C defines yet, and the
# table of where its bytes are; and the C the port has for what isn't C in
# src/ (port/standins, docs/PORT.md, "What is missing") ----
file(GLOB GAME_SRCS CONFIGURE_DEPENDS ${ROOT}/src/*.c)
file(GLOB STANDIN_SRCS CONFIGURE_DEPENDS ${PORT}/standins/*.c)
file(GLOB_RECURSE GAME_HEADERS CONFIGURE_DEPENDS ${ROOT}/include/*.h ${PORT}/standins/*.h ${PORT}/standins/prepend/*.c)
set(GAME_TUS)
foreach(src ${GAME_SRCS} ${STANDIN_SRCS})
    get_filename_component(name ${src} NAME)
    list(APPEND GAME_TUS ${GEN}/tu/${name})
endforeach()
add_custom_command(
    OUTPUT ${GAME_TUS} ${GEN}/exe_fill.c ${GEN}/digest.c ${GEN}/port_aliases.h
    COMMAND ${AST_ENV} ${Python3_EXECUTABLE} ${PORT}/tools/exe_data.py --root ${ROOT}
        --version ${PORT_VERSION} --gen ${GEN} --clang ${PORT_AST_CLANG} ${EXE_DATA_INPUT}
        --extra ${PORT}/standins --port-include ${PORT}/include --port-include ${PORT}/gte
    DEPENDS ${GAME_SRCS} ${STANDIN_SRCS} ${GAME_HEADERS} ${PSX_ELF} ${PORT}/tools/exe_data.py
        ${PORT}/gte/gte_macros.h
    COMMENT "port/tools/exe_data.py: the executable's data the C declares"
    COMMAND_EXPAND_LISTS VERBATIM)

# as written for GCC 2.7.2 (gnu89), its near misses' C too (NON_MATCHING:
# functionally the same as their asm), errors for what a 64-bit host must
# not get wrong (pointers as integers, a missing prototype)
set(GAME_FLAGS -std=gnu89 ${PORT_C_FLAGS} -include ${GEN}/port_aliases.h
    -Wall -Wno-unused -Wno-missing-braces -Wno-uninitialized
    -Wno-parentheses -Wno-pointer-sign -Wno-tautological-compare -Wno-array-bounds -Wno-return-type
    -Werror=incompatible-pointer-types -Werror=int-conversion -Werror=implicit-function-declaration
    -Werror=pointer-to-int-cast -Werror=int-to-pointer-cast)
if(CMAKE_C_COMPILER_ID MATCHES "Clang")
    list(APPEND GAME_FLAGS -Wno-sometimes-uninitialized -Wno-incompatible-pointer-types-discards-qualifiers
        -Wno-deprecated-non-prototype -Wno-visibility)
else()
    list(APPEND GAME_FLAGS -Wno-maybe-uninitialized -Wno-return-mismatch -Wno-multichar -Wno-discarded-qualifiers
        -Wno-discarded-array-qualifiers -Wno-stringop-overflow -Wno-stringop-overread -Wno-builtin-declaration-mismatch -Wno-address -Wno-misleading-indentation
        -Wno-unknown-warning-option)
endif()

# each through gen/vars/<object>.c, which adds the table of every variable
# it defines (port/tools/game_vars.py, for port/host/digest.c)
set(GAME_VARS_TUS)
foreach(tu ${GAME_TUS})
    get_filename_component(name ${tu} NAME)
    list(APPEND GAME_VARS_TUS ${GEN}/vars/${name})
endforeach()
add_custom_command(
    OUTPUT ${GAME_VARS_TUS} ${GEN}/game_vars.c
    COMMAND ${AST_ENV} ${Python3_EXECUTABLE} ${PORT}/tools/game_vars.py --gen ${GEN} --clang ${PORT_AST_CLANG}
        --flag=-std=gnu89 --flag=-Wno-return-type --flag=-fsigned-char --flag=-DTARGET_PC --flag=-D${PORT_VERSION_DEFINE}=1
        $<$<BOOL:${WIN32}>:--flag=-mno-ms-bitfields> --flag=-DNON_MATCHING --flag=-DPORT_ALIASES --flag=-Dmain=func_80076A2C
        --flag=-I${ROOT}/include --flag=-I${PORT}/include --flag=-I${PORT}/gte
        --flag=-include --flag=${GEN}/port_aliases.h ${GAME_TUS}
    DEPENDS ${GAME_TUS} ${GEN}/port_aliases.h ${PORT}/tools/game_vars.py
    COMMENT "port/tools/game_vars.py: the game's variables"
    COMMAND_EXPAND_LISTS VERBATIM)
add_library(game OBJECT ${GAME_VARS_TUS})
target_compile_definitions(game PRIVATE ${PORT_DEFS} NON_MATCHING PORT_ALIASES main=func_80076A2C)
target_include_directories(game PRIVATE ${ROOT}/include ${PORT}/include ${PORT}/gte)
target_compile_options(game PRIVATE ${GAME_FLAGS})
if(PORT_TIMING)
    target_compile_definitions(game PRIVATE PORT_TIMING)
    # (the C that is src/'s: the original's handwritten functions aren't counted)
    foreach(src ${GAME_SRCS})
        get_filename_component(name ${src} NAME)
        set_source_files_properties(${GEN}/vars/${name} PROPERTIES COMPILE_OPTIONS -finstrument-functions)
    endforeach()
endif()

# ---- the handwritten functions' C against the original's instructions, from
# the player's executable (skipped without one) ----
if(NOT PORT_COMPILE_ONLY AND NOT PORT_SNAPSHOT AND NOT PORT_WASM_TARGET STREQUAL "web")
    set(PSX_EXE_us SLUS_007.39)
    set(PSX_EXE_eu SLES_014.49)
    set(PSX_EXE_de SLES_014.82)
    set(TEST_SYMBOLS ${GEN}/symbols.txt)
    add_custom_command(OUTPUT ${TEST_SYMBOLS} COMMAND ${NM} -S ${PSX_ELF} > ${TEST_SYMBOLS} DEPENDS ${PSX_ELF} VERBATIM)
    set(PORT_TEST_EXE ${ROOT}/assets/disc/files/${PSX_EXE_${PORT_VERSION}} CACHE FILEPATH "the executable of the disc, for the tests")
    add_executable(test_handwritten tests/test_handwritten.c tests/r3000.c standins/handwritten.c ${TEST_SYMBOLS})
    target_include_directories(test_handwritten PRIVATE standins)
    target_link_libraries(test_handwritten PRIVATE psx_gte)
    target_compile_options(test_handwritten PRIVATE -std=gnu11 ${PORT_C_FLAGS} -Wall)
    add_test(NAME handwritten COMMAND test_handwritten ${PORT_TEST_EXE} ${TEST_SYMBOLS})
    set_tests_properties(handwritten PROPERTIES SKIP_RETURN_CODE 77)
endif()

# the game's memory, with the PlayStation's limits and without
add_executable(test_heap tests/test_heap.c standins/game_heap.c)
target_compile_definitions(test_heap PRIVATE ${PORT_DEFS})
target_include_directories(test_heap PRIVATE ${ROOT}/include ${PORT}/include ${PORT}/gte)
target_compile_options(test_heap PRIVATE -std=gnu11 ${PORT_C_FLAGS} -Wall)
add_test(NAME heap COMMAND test_heap)
add_test(NAME heap-more COMMAND test_heap more)

# the memory card's events and pace
add_executable(test_card tests/test_card.c psyq/libcard.c)
target_compile_definitions(test_card PRIVATE ${PORT_DEFS})
target_include_directories(test_card PRIVATE ${ROOT}/include ${PORT}/include ${PORT}/gte)
target_compile_options(test_card PRIVATE -std=gnu11 ${PORT_C_FLAGS} -Wall)
add_test(NAME card COMMAND test_card)

# ---- what no C has: gen/missing.c's functions stop the run and say so ----
if(EMSCRIPTEN)
    set(HOST_NM ${CMAKE_NM})
else()
    find_program(HOST_NM NAMES nm llvm-nm REQUIRED)
endif()
set(MISSING_LIBS)
foreach(lib ${PSYQ_LIBS})
    list(APPEND MISSING_LIBS $<TARGET_FILE:${lib}>)
endforeach()
add_custom_command(
    OUTPUT ${GEN}/missing.c
    COMMAND ${Python3_EXECUTABLE} ${PORT}/tools/missing.py --nm ${HOST_NM} --out ${GEN}/missing.c $<$<BOOL:${APPLE}>:--underscore>
        ${MISSING_LIBS} $<TARGET_OBJECTS:game>
    DEPENDS game ${PSYQ_LIBS} $<TARGET_OBJECTS:game> ${PORT}/tools/missing.py
    COMMENT "port/tools/missing.py: the functions no C has yet"
    COMMAND_EXPAND_LISTS VERBATIM)

# ---- the build's identity: two machines play online only with the same
# (docs/NETPLAY.md, "The same build") ----
file(GLOB_RECURSE BUILD_ID_SRCS CONFIGURE_DEPENDS ${ROOT}/src/*.c ${ROOT}/include/*.h ${PORT}/include/*.h
    ${PORT}/standins/*.c ${PORT}/standins/*.h ${PORT}/psyq/*.c ${PORT}/psyq/*.h ${PORT}/gte/*.c ${PORT}/gte/*.h
    ${PORT}/gpu/*.c ${PORT}/gpu/*.h ${PORT}/spu/*.c ${PORT}/spu/*.h ${PORT}/mdec/*.c ${PORT}/mdec/*.h
    ${PORT}/xa/*.c ${PORT}/xa/*.h ${PORT}/host/*.c ${PORT}/host/*.h ${PORT}/net/*.c ${PORT}/net/*.h)
list(FILTER BUILD_ID_SRCS EXCLUDE REGEX "/tests/|/tools/|/include/include_asm\\.h$")
# (what only carries the messages: a match's own hello says whether both understand them)
list(FILTER BUILD_ID_SRCS EXCLUDE REGEX "/net/(rtc|json|nice_detach)\\.[ch]$")
string(REPLACE ";" "\n" BUILD_ID_LIST "${BUILD_ID_SRCS}")
file(CONFIGURE OUTPUT ${GEN}/build_id.txt CONTENT "${BUILD_ID_LIST}\n" @ONLY)
add_custom_command(OUTPUT ${GEN}/build_id.h
    COMMAND ${Python3_EXECUTABLE} ${PORT}/tools/build_id.py ${GEN}/build_id.h ${ROOT} ${GEN}/build_id.txt
    DEPENDS ${BUILD_ID_SRCS} ${GEN}/build_id.txt ${PORT}/tools/build_id.py
    COMMENT "port/tools/build_id.py: the build's identity" VERBATIM)

# ---- the host ----
add_executable(mechajudgela
    net/netplay.c net/session.c net/link.c net/state.c net/rtc.c net/json.c net/nice_detach.c ${GEN}/build_id.h
    host/main.c host/exefill.c host/video.c host/video_gl.c host/wide.c host/ear.c host/overlay.c host/precise.c host/interp.c host/interp_check.c host/audio.c
    host/timing.c host/spulog.c host/digest.c ${GEN}/digest.c ${GEN}/game_vars.c
    ${GEN}/exe_fill.c ${GEN}/missing.c $<TARGET_OBJECTS:game>)
target_compile_options(mechajudgela PRIVATE -std=gnu11 ${PORT_C_FLAGS} -Wall -Wextra -Wno-unused-parameter)
if(PORT_COMPILE_ONLY)
    target_compile_definitions(mechajudgela PRIVATE PORT_COMPILE_ONLY)
endif()
if(PORT_BOT)
    add_library(bot OBJECT tools/bot/bot.c tools/bot/nav.c)
    target_compile_definitions(bot PRIVATE ${PORT_DEFS} PORT_ALIASES)
    target_include_directories(bot PRIVATE ${ROOT}/include ${PORT}/include ${PORT}/gte ${PORT}/host)
    target_compile_options(bot PRIVATE ${GAME_FLAGS} -std=gnu11 -Wall -Wextra -Wno-unused-parameter)
    add_dependencies(bot game)
    target_compile_definitions(mechajudgela PRIVATE PORT_BOT)
    target_include_directories(mechajudgela PRIVATE tools/bot)
    target_sources(mechajudgela PRIVATE $<TARGET_OBJECTS:bot>)
endif()
# (the game's C and the libraries call each other both ways; Apple's linker
# looks through every archive again by itself)
if(APPLE)
    target_link_libraries(mechajudgela PRIVATE port_host $<$<TARGET_EXISTS:psx_gpu_gl>:psx_gpu_gl> ${PSYQ_LIBS})
else()
    target_link_libraries(mechajudgela PRIVATE port_host $<$<TARGET_EXISTS:psx_gpu_gl>:psx_gpu_gl>
        -Wl,--start-group ${PSYQ_LIBS} port_host -Wl,--end-group)
endif()
if(EMSCRIPTEN)
    port_web(mechajudgela)
endif()
include(net/transport.cmake)
port_transport(mechajudgela)
