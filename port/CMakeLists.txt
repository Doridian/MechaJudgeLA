# MechaJudgeLA, a port of Future Cop: L.A.P.D. (Electronic Arts, 1998)
# built from this decompilation.  See docs/PORT.md.
#
# Reads the version's extract and build (make VERSION=us extract && make
# VERSION=us: port/tools/exe_data.py reads the link's symbols and the
# executable) or, without them, the snapshot of what it reads there
# (port/snapshot/<v>, PORT_SNAPSHOT):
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
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE RelWithDebInfo CACHE STRING "the build type" FORCE)
endif()

set(PORT_VERSION us CACHE STRING "the version to build: us, eu or de")
set_property(CACHE PORT_VERSION PROPERTY STRINGS us eu de)
if(NOT PORT_VERSION MATCHES "^(us|eu|de)$")
    message(FATAL_ERROR "PORT_VERSION is us, eu or de, not ${PORT_VERSION}")
endif()
string(TOUPPER "VERSION_${PORT_VERSION}" PORT_VERSION_DEFINE)
option(PORT_SDL "a window, sound and input (SDL2); off: headless only" ON)
option(PORT_SANITIZE "AddressSanitizer and UndefinedBehaviorSanitizer, for the game and the host" OFF)
option(PORT_GAME "the game itself; off: the libraries and their tests only (no extract, no snapshot)" ON)

get_filename_component(ROOT "${CMAKE_CURRENT_SOURCE_DIR}/.." ABSOLUTE)
set(PORT ${CMAKE_CURRENT_SOURCE_DIR})
set(GEN ${CMAKE_CURRENT_BINARY_DIR}/gen)
file(MAKE_DIRECTORY ${GEN}/tu)
find_package(Python3 REQUIRED COMPONENTS Interpreter)
if(NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
    message(WARNING "a host with ${CMAKE_SIZEOF_VOID_P}-byte pointers: the port is written for 64-bit (LP64) hosts first")
endif()
enable_testing()

# for everything: the version, the host's C
set(PORT_DEFS TARGET_PC ${PORT_VERSION_DEFINE}=1 PORT_VERSION_NAME="${PORT_VERSION}")
# (locals start zeroed, so that a read of an unset one is the same on every run)
set(PORT_C_FLAGS -fsigned-char -fno-strict-aliasing -fwrapv -ffp-contract=off -fno-common
    -ftrivial-auto-var-init=zero)
if(PORT_SANITIZE)
    list(APPEND PORT_C_FLAGS -fsanitize=address,undefined -fno-omit-frame-pointer)
    if(CMAKE_C_COMPILER_ID MATCHES Clang)
        # (the actors' handlers are called through one type, an actor of any kind)
        list(APPEND PORT_C_FLAGS -fno-sanitize=function)
    endif()
    add_link_options(-fsanitize=address,undefined)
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
port_library(psyq psyq/libapi.c psyq/libetc.c psyq/libcd.c psyq/libcd_stream.c psyq/libcard.c psyq/bu.c
    psyq/libc.c psyq/libpad.c)
target_link_libraries(psyq PUBLIC psx_mdec psx_spu psx_xa)
set(PSYQ_LIBS psyq psx_gte psx_gpu psx_spu psx_mdec psx_xa)

# ---- the libraries' tests (none needs a disc): ctest ----
function(port_test name src)
    add_executable(test_${name} ${PORT}/${src})
    target_link_libraries(test_${name} PRIVATE ${ARGN})
    target_compile_options(test_${name} PRIVATE -std=gnu11 ${PORT_C_FLAGS} -Wall)
    add_test(NAME ${name} COMMAND test_${name})
endfunction()
port_test(gpu gpu/tests/test_gpu.c psx_gpu)
port_test(spu spu/tests/test_spu.c psx_spu)
port_test(mdec mdec/tests/test_mdec.c psx_mdec)
port_test(xa xa/tests/test_xa.c psx_xa)

if(NOT PORT_GAME)
    return()
endif()

# ---- what exe_data.py reads: the extract (asm/, assets/, build/<v>/: one
# version at a time) and the PlayStation build's link, or the snapshot of
# what it reads there ----
set(PORT_SNAPSHOT AUTO CACHE STRING "build from port/snapshot/<v> in place of the extract: AUTO, ON or OFF")
set_property(CACHE PORT_SNAPSHOT PROPERTY STRINGS AUTO ON OFF)
set(EXTRACTED "")
if(EXISTS ${ROOT}/.version)
    file(READ ${ROOT}/.version EXTRACTED)
    string(STRIP "${EXTRACTED}" EXTRACTED)
endif()
set(PSX_ELF ${ROOT}/build/${PORT_VERSION}/fc.${PORT_VERSION}.elf)
set(SNAPSHOT_DIR ${PORT}/snapshot/${PORT_VERSION})
set(USE_SNAPSHOT ${PORT_SNAPSHOT})
if(PORT_SNAPSHOT STREQUAL "AUTO")
    if(EXTRACTED STREQUAL PORT_VERSION AND EXISTS ${PSX_ELF})
        set(USE_SNAPSHOT OFF)
    else()
        set(USE_SNAPSHOT ON)
    endif()
endif()
if(USE_SNAPSHOT)
    if(NOT EXISTS ${SNAPSHOT_DIR}/symbols.txt OR NOT EXISTS ${SNAPSHOT_DIR}/exe.json)
        message(FATAL_ERROR "no snapshot in ${SNAPSHOT_DIR}: make VERSION=${PORT_VERSION} extract && make "
            "VERSION=${PORT_VERSION} first (docs/PORT.md, \"The snapshot\"), or -DPORT_GAME=OFF")
    endif()
    message(STATUS "the executable's data: from the snapshot (port/snapshot/${PORT_VERSION})")
    set(EXE_DATA_INPUT --snapshot ${SNAPSHOT_DIR} --strict)
    set(EXE_DATA_DEPENDS ${SNAPSHOT_DIR}/symbols.txt ${SNAPSHOT_DIR}/exe.json)
else()
    if(NOT EXTRACTED STREQUAL PORT_VERSION OR NOT EXISTS ${PSX_ELF})
        message(FATAL_ERROR "no extract and build of ${PORT_VERSION}: make VERSION=${PORT_VERSION} extract && "
            "make VERSION=${PORT_VERSION} first")
    endif()
    message(STATUS "the executable's data: from the extract and build/${PORT_VERSION}")
    find_program(NM NAMES llvm-nm nm REQUIRED)
    set(EXE_DATA_INPUT --nm ${NM})
    set(EXE_DATA_DEPENDS ${PSX_ELF})
endif()
# (the C is read through clang's AST, whatever compiles it)
if(CMAKE_C_COMPILER_ID MATCHES "Clang")
    set(PORT_AST_CLANG ${CMAKE_C_COMPILER} CACHE FILEPATH "the clang exe_data.py reads the C with")
else()
    find_program(PORT_AST_CLANG clang REQUIRED DOC "the clang exe_data.py reads the C with")
endif()

# ---- the game's C: each src/<object>.c through gen/tu/<object>.c, which
# adds the executable's data the C declares and no C defines yet, and the
# table of where its bytes are; and the C the port has for what isn't C in
# src/ (port/standins, docs/PORT.md, "What is missing") ----
file(GLOB GAME_SRCS CONFIGURE_DEPENDS ${ROOT}/src/*.c)
file(GLOB STANDIN_SRCS CONFIGURE_DEPENDS ${PORT}/standins/*.c)
file(GLOB_RECURSE GAME_HEADERS CONFIGURE_DEPENDS ${ROOT}/include/*.h ${PORT}/standins/*.h ${PORT}/standins/append/*.c ${PORT}/standins/prepend/*.c)
set(GAME_TUS)
foreach(src ${GAME_SRCS} ${STANDIN_SRCS})
    get_filename_component(name ${src} NAME)
    list(APPEND GAME_TUS ${GEN}/tu/${name})
endforeach()
add_custom_command(
    OUTPUT ${GAME_TUS} ${GEN}/exe_fill.c ${GEN}/port_aliases.h
    COMMAND ${Python3_EXECUTABLE} ${PORT}/tools/exe_data.py --root ${ROOT}
        --version ${PORT_VERSION} --gen ${GEN} --clang ${PORT_AST_CLANG} ${EXE_DATA_INPUT}
        --extra ${PORT}/standins --port-include ${PORT}/include --port-include ${PORT}/gte
    DEPENDS ${GAME_SRCS} ${STANDIN_SRCS} ${GAME_HEADERS} ${EXE_DATA_DEPENDS} ${PORT}/tools/exe_data.py
        ${PORT}/gte/gte_macros.h
    COMMENT "port/tools/exe_data.py: the executable's data the C declares"
    VERBATIM)

# as written for GCC 2.7.2 (gnu89), its near misses' C too (NON_MATCHING:
# functionally the same as their asm), errors for what a 64-bit host must
# not get wrong (pointers as integers, a missing prototype)
set(GAME_FLAGS -std=gnu89 ${PORT_C_FLAGS} -include ${GEN}/port_aliases.h
    -Wall -Wno-unused -Wno-missing-braces -Wno-uninitialized -Wno-maybe-uninitialized
    -Wno-parentheses -Wno-pointer-sign -Wno-tautological-compare -Wno-array-bounds -Wno-return-type
    -Werror=incompatible-pointer-types -Werror=int-conversion -Werror=implicit-function-declaration
    -Werror=pointer-to-int-cast -Werror=int-to-pointer-cast)
if(CMAKE_C_COMPILER_ID MATCHES "Clang")
    list(APPEND GAME_FLAGS -Wno-sometimes-uninitialized -Wno-incompatible-pointer-types-discards-qualifiers
        -Wno-deprecated-non-prototype -Wno-visibility)
else()
    list(APPEND GAME_FLAGS -Wno-discarded-qualifiers -Wno-discarded-array-qualifiers -Wno-stringop-overflow
        -Wno-stringop-overread -Wno-builtin-declaration-mismatch -Wno-address -Wno-misleading-indentation
        -Wno-unknown-warning-option)
endif()
# Objects not yet clean for a 64-bit host (docs/PORT.md, "Objects still to
# do"): the errors above only warnings.
set(PORT_NOT_CLEAN 30BD0 39C00 3D084 5F2F0 64904 A874 CA7C)
set(NOT_CLEAN_FLAGS -Wno-error=incompatible-pointer-types -Wno-error=int-conversion -Wno-error=int-to-pointer-cast
    -Wno-error=pointer-to-int-cast -Wno-error=return-mismatch -Wno-error=implicit-function-declaration)
foreach(name ${PORT_NOT_CLEAN})
    if(EXISTS ${ROOT}/src/${name}.c)
        set_property(SOURCE ${GEN}/tu/${name}.c APPEND PROPERTY COMPILE_OPTIONS ${NOT_CLEAN_FLAGS})
    endif()
endforeach()
# (its near miss, func_8001B4A8, does arithmetic on the primitives' tags)
set_property(SOURCE ${GEN}/tu/A874.c APPEND PROPERTY COMPILE_OPTIONS -UNON_MATCHING)

add_library(game OBJECT ${GAME_TUS})
target_compile_definitions(game PRIVATE ${PORT_DEFS} NON_MATCHING PORT_ALIASES main=func_80076A2C)
target_include_directories(game PRIVATE ${ROOT}/include ${PORT}/include ${PORT}/gte)
target_compile_options(game PRIVATE ${GAME_FLAGS})

# ---- the handwritten functions' C against the original's instructions, from
# the player's executable (skipped without one) ----
set(PSX_EXE_us SLUS_007.39)
set(PSX_EXE_eu SLES_014.49)
set(PSX_EXE_de SLES_014.82)
if(USE_SNAPSHOT)
    set(TEST_SYMBOLS ${SNAPSHOT_DIR}/symbols.txt)
else()
    set(TEST_SYMBOLS ${GEN}/symbols.txt)
    add_custom_command(OUTPUT ${TEST_SYMBOLS} COMMAND ${NM} -S ${PSX_ELF} > ${TEST_SYMBOLS} DEPENDS ${PSX_ELF} VERBATIM)
endif()
set(PORT_TEST_EXE ${ROOT}/assets/disc/files/${PSX_EXE_${PORT_VERSION}} CACHE FILEPATH "the executable of the disc, for the tests")
add_executable(test_handwritten tests/test_handwritten.c tests/r3000.c standins/handwritten.c ${TEST_SYMBOLS})
target_include_directories(test_handwritten PRIVATE standins)
target_link_libraries(test_handwritten PRIVATE psx_gte)
target_compile_options(test_handwritten PRIVATE -std=gnu11 ${PORT_C_FLAGS} -Wall)
add_test(NAME handwritten COMMAND test_handwritten ${PORT_TEST_EXE} ${TEST_SYMBOLS})
set_tests_properties(handwritten PROPERTIES SKIP_RETURN_CODE 77)

# ---- what no C has: gen/missing.c's functions stop the run and say so ----
find_program(HOST_NM NAMES nm llvm-nm REQUIRED)
set(MISSING_LIBS)
foreach(lib ${PSYQ_LIBS})
    list(APPEND MISSING_LIBS $<TARGET_FILE:${lib}>)
endforeach()
add_custom_command(
    OUTPUT ${GEN}/missing.c
    COMMAND ${Python3_EXECUTABLE} ${PORT}/tools/missing.py --nm ${HOST_NM} --out ${GEN}/missing.c
        ${MISSING_LIBS} $<TARGET_OBJECTS:game>
    DEPENDS game ${PSYQ_LIBS} $<TARGET_OBJECTS:game> ${PORT}/tools/missing.py
    COMMENT "port/tools/missing.py: the functions no C has yet"
    COMMAND_EXPAND_LISTS VERBATIM)

# ---- the host ----
add_executable(mechajudgela
    host/main.c host/disc.c host/exefill.c host/video.c host/input.c host/audio.c host/cards.c
    ${GEN}/exe_fill.c ${GEN}/missing.c $<TARGET_OBJECTS:game>)
target_compile_definitions(mechajudgela PRIVATE ${PORT_DEFS})
target_include_directories(mechajudgela PRIVATE ${PORT}/host ${PORT}/include)
target_compile_options(mechajudgela PRIVATE -std=gnu11 ${PORT_C_FLAGS} -Wall -Wextra -Wno-unused-parameter)
# (the game's C and the libraries call each other both ways)
target_link_libraries(mechajudgela PRIVATE -Wl,--start-group ${PSYQ_LIBS} -Wl,--end-group)
if(PORT_SDL)
    find_package(SDL2 REQUIRED)
    target_compile_definitions(mechajudgela PRIVATE PORT_HAVE_SDL)
    if(TARGET SDL2::SDL2)
        target_link_libraries(mechajudgela PRIVATE SDL2::SDL2)
    else()
        target_include_directories(mechajudgela PRIVATE ${SDL2_INCLUDE_DIRS})
        target_link_libraries(mechajudgela PRIVATE ${SDL2_LIBRARIES})
    endif()
endif()
