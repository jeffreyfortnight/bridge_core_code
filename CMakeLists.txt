cmake_minimum_required(VERSION 3.28)
project(bridge_core LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT MSVC)
  message(FATAL_ERROR "bridge_core is MSVC x64 only (MASM trampolines, MSVC ABI).")
endif()

enable_language(ASM_MASM)

# One strict flag set for every C++ target. Warnings are errors from R0 on: the
# per-call ABI path must stay warning-clean, not "warning-tolerated".
set(BRIDGE_CXX_FLAGS /W4 /WX /permissive- /Zc:__cplusplus /Zc:preprocessor /utf-8
                    /EHsc /GR- /wd4324)
set(BRIDGE_CXX_RELEASE /O2 /GL /Gy /Gw)
set(BRIDGE_LINK_RELEASE /LTCG /OPT:REF /OPT:ICF)

# R1: the owner's Zen4 has AVX2; CI runners are not guaranteed to. Keep it a
# target option rather than a global flag so -DBRIDGE_ENABLE_AVX2=OFF is honest.
option(BRIDGE_ENABLE_AVX2 "Enable /arch:AVX2 on Release builds" ON)

add_compile_definitions(NOMINMAX WIN32_LEAN_AND_MEAN _CRT_SECURE_NO_WARNINGS)
add_link_options("$<$<CONFIG:Release>:${BRIDGE_LINK_RELEASE}>")

function(bridge_defaults target)
  target_compile_options(${target} PRIVATE
    "$<$<COMPILE_LANGUAGE:CXX>:${BRIDGE_CXX_FLAGS}>"
    "$<$<AND:$<COMPILE_LANGUAGE:CXX>,$<CONFIG:Release>>:${BRIDGE_CXX_RELEASE}>"
    "$<$<AND:$<COMPILE_LANGUAGE:CXX>,$<CONFIG:Release>,$<BOOL:${BRIDGE_ENABLE_AVX2}>>:/arch:AVX2>")
endfunction()

add_library(core STATIC
  core/arena.cpp
  core/alloc_guard.cpp
  core/config.cpp
  core/log.cpp
  core/sha256.cpp)
target_include_directories(core PUBLIC ${CMAKE_SOURCE_DIR})
bridge_defaults(core)

# R1: the loader is the C++ port of rtc-launcher + rtc-layer's crash/proxy_bridge.
add_library(loader STATIC
  loader/crash.cpp
  loader/inject.cpp
  loader/proxy_bridge.cpp
  loader/tramp.cpp
  loader/tramp.asm)
target_link_libraries(loader PUBLIC core ntdll)
bridge_defaults(loader)

# R1 gate: same bounded-run contract as rtc-launcher (entry spin, child env,
# identity, TARGET/COMMIT lines). Selected by bounded_run.ps1 -CppLauncher.
add_executable(bridge_launcher loader/launcher_main.cpp)
target_link_libraries(bridge_launcher PRIVATE loader)
bridge_defaults(bridge_launcher)

add_executable(bridge_tests
  tests/main.cpp
  tests/test_config_log.cpp
  tests/test_core.cpp
  tests/test_crash.cpp
  tests/test_inject.cpp
  tests/test_proxy_bridge.cpp
  tests/test_sha256.cpp
  tests/test_tramp.cpp
  tests/clobber.asm)
target_include_directories(bridge_tests PRIVATE ${CMAKE_SOURCE_DIR})
target_link_libraries(bridge_tests PRIVATE loader core)
bridge_defaults(bridge_tests)

enable_testing()
add_test(NAME bridge_tests COMMAND bridge_tests)
