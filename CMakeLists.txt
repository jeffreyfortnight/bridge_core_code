cmake_minimum_required(VERSION 3.28)
project(bridge_core LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT MSVC)
  message(FATAL_ERROR "bridge_core is MSVC x64 only (MASM trampolines, MSVC ABI).")
endif()

enable_language(ASM_MASM)

# AGENTS §6c: static CRT, matching the Rust oracle (static CRT, `-Ctarget-feature=+crt-static`).
# A block is freed by the module that allocated it; no CRT object crosses a module boundary.
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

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
target_link_libraries(loader PUBLIC core ntdll dbghelp)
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
  tests/test_abi_pages.cpp
  tests/test_alloc_info.cpp
  tests/test_apu.cpp
  tests/test_audio.cpp
  tests/test_chad.cpp
  tests/test_cred.cpp
  tests/test_diag_veh.cpp
  tests/test_framepace.cpp
  tests/test_gfx_extra.cpp
  tests/test_heapwrap.cpp
  tests/test_reswrap.cpp
  tests/test_verify_ctx.cpp
  tests/test_inflate.cpp
  tests/test_inject.cpp
  tests/test_objwrap.cpp
  tests/test_page_ledger.cpp
  tests/test_page_pool.cpp
  tests/test_phys_map.cpp
  tests/test_proxy_bridge.cpp
  tests/test_refdiff.cpp
  tests/test_root_sig.cpp
  tests/test_runtime.cpp
  tests/test_sha256.cpp
  tests/test_tramp.cpp
  tests/test_typed_alloc_xmem.cpp
  tests/test_typed_gfx.cpp
  tests/test_typed_common.cpp
  tests/test_xmem_phys.cpp
  tests/clobber.asm)
target_include_directories(bridge_tests PRIVATE ${CMAKE_SOURCE_DIR})
target_link_libraries(bridge_tests PRIVATE loader core)
bridge_defaults(bridge_tests)

enable_testing()
add_test(NAME bridge_tests COMMAND bridge_tests)

# ---- R2: C++ proxy (abi/runtime/codegen + 7 DLLs) ----
# Host codegen tool: emits per-module dispatch tables from proxy/exports/*.txt
# (port of the Rust build.rs generation; see proxy/codegen_main.cpp).
add_executable(bridge_proxy_codegen proxy/codegen_main.cpp)
bridge_defaults(bridge_proxy_codegen)

set(BRIDGE_PROXY_GEN_DIR ${CMAKE_BINARY_DIR}/proxy-gen)
set(BRIDGE_PROXY_MODULES alloc_shim gfx_x apu_x audio_x chad_x gfx_extra cred_x)
foreach(mod ${BRIDGE_PROXY_MODULES})
  add_custom_command(
    OUTPUT ${BRIDGE_PROXY_GEN_DIR}/${mod}_generated.cpp
           ${BRIDGE_PROXY_GEN_DIR}/${mod}_generated.h
           ${BRIDGE_PROXY_GEN_DIR}/${mod}.def
    COMMAND bridge_proxy_codegen
            ${CMAKE_SOURCE_DIR}/proxy/exports/${mod}.txt
            ${BRIDGE_PROXY_GEN_DIR}/${mod}_generated.cpp
            ${BRIDGE_PROXY_GEN_DIR}/${mod}_generated.h
            ${BRIDGE_PROXY_GEN_DIR}/${mod}.def
            ${mod}
    DEPENDS bridge_proxy_codegen ${CMAKE_SOURCE_DIR}/proxy/exports/${mod}.txt
    COMMENT "codegen proxy ${mod}")
endforeach()

# DLL file names mirror proxy/modules.toml.
set(BRIDGE_PROXY_DLL_alloc_shim xmem)
set(BRIDGE_PROXY_DLL_gfx_x d3d12_xs)
set(BRIDGE_PROXY_DLL_apu_x acphal)
set(BRIDGE_PROXY_DLL_audio_x xapu)
set(BRIDGE_PROXY_DLL_chad_x chad)
set(BRIDGE_PROXY_DLL_gfx_extra xg_xs)
set(BRIDGE_PROXY_DLL_cred_x xcrdapi)

foreach(mod ${BRIDGE_PROXY_MODULES})
  # The runtime sources compile into every DLL with that module's alias,
  # mirroring the single Rust crate built once per RTC_PROXY_MODULE.
  add_library(bridge_proxy_${mod} SHARED
    ${BRIDGE_PROXY_GEN_DIR}/${mod}_generated.cpp
    proxy/handlers/${mod}.cpp
    proxy/runtime.cpp
    proxy/typed_common.cpp
    proxy/diag_veh.cpp
    proxy/inflate.cpp)
  target_include_directories(bridge_proxy_${mod} PRIVATE ${CMAKE_SOURCE_DIR} ${BRIDGE_PROXY_GEN_DIR})
  target_compile_definitions(bridge_proxy_${mod} PRIVATE
    BRIDGE_PROXY_MODULE="${mod}" BRIDGE_PROXY_ALIAS="${mod}")
  if(mod STREQUAL "alloc_shim")
    target_sources(bridge_proxy_${mod} PRIVATE
      proxy/abi_pages.cpp proxy/page_ledger.cpp proxy/page_pool.cpp proxy/phys_map.cpp
      proxy/typed_alloc_xmem.cpp proxy/typed_xmem_phys.cpp proxy/handlers/diag_hooks_alloc.cpp)
  elseif(mod STREQUAL "gfx_x")
    target_sources(bridge_proxy_${mod} PRIVATE
      proxy/vt_audit.cpp proxy/stop_ring.cpp proxy/null_ring.cpp proxy/heapwrap.cpp proxy/fwd_tramp.asm
      proxy/devwrap_log.cpp proxy/reswrap.cpp proxy/verify_ctx.cpp proxy/handlers/diag_hooks_gfx.cpp
      proxy/objwrap.cpp proxy/objwrap_tramp.asm)
  else()
    target_sources(bridge_proxy_${mod} PRIVATE proxy/diag_hooks.cpp)
  endif()
  target_link_options(bridge_proxy_${mod} PRIVATE "/DEF:${BRIDGE_PROXY_GEN_DIR}/${mod}.def")
  target_link_libraries(bridge_proxy_${mod} PRIVATE ntdll)
  set_target_properties(bridge_proxy_${mod} PROPERTIES
    OUTPUT_NAME ${BRIDGE_PROXY_DLL_${mod}}
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/proxy-cpp
    RUNTIME_OUTPUT_DIRECTORY_DEBUG ${CMAKE_BINARY_DIR}/proxy-cpp
    RUNTIME_OUTPUT_DIRECTORY_RELEASE ${CMAKE_BINARY_DIR}/proxy-cpp)
  bridge_defaults(bridge_proxy_${mod})
endforeach()

# Refdiff (R2 gate): C++ tests compare C++ DLL dispatch against the Rust oracle.
target_compile_definitions(bridge_tests PRIVATE
  BRIDGE_RUST_PROXY_OUT="${CMAKE_SOURCE_DIR}/proxy-out"
  BRIDGE_CPP_PROXY_OUT="${CMAKE_BINARY_DIR}/proxy-cpp"
  BRIDGE_PROXY_MODULE="gfx_x" BRIDGE_PROXY_ALIAS="gfx_x")
target_sources(bridge_tests PRIVATE
  proxy/runtime.cpp
  proxy/typed_common.cpp
  proxy/diag_veh.cpp
  proxy/inflate.cpp
  proxy/handlers/cred_x.cpp
  proxy/handlers/chad_x.cpp
  proxy/handlers/audio_x.cpp
  proxy/handlers/apu_x.cpp
  proxy/handlers/gfx_extra.cpp
  proxy/handlers/alloc_shim.cpp
  proxy/abi_pages.cpp
  proxy/page_ledger.cpp
  proxy/page_pool.cpp
  proxy/phys_map.cpp
  proxy/typed_alloc_xmem.cpp
  proxy/typed_xmem_phys.cpp
  proxy/diag_hooks.cpp
  proxy/devwrap_log.cpp
  proxy/framepace.cpp
  proxy/typed_root_sig.cpp
  proxy/alloc_info.cpp
  proxy/typed_gfx.cpp
  proxy/typed_gfx_device.cpp
  proxy/vt_audit.cpp
  proxy/stop_ring.cpp
  proxy/null_ring.cpp
  proxy/heapwrap.cpp
  proxy/fwd_tramp.asm
  proxy/reswrap.cpp
  proxy/verify_ctx.cpp
  proxy/objwrap.cpp
  proxy/objwrap_tramp.asm
  ${BRIDGE_PROXY_GEN_DIR}/gfx_x_generated.cpp)
target_include_directories(bridge_tests PRIVATE ${BRIDGE_PROXY_GEN_DIR})
target_link_libraries(bridge_tests PRIVATE ntdll)
