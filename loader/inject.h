#pragma once
#include "core/base.h"
#include "core/config.h"

#include <string>
#include <vector>

// R1: C++ port of rtc-launcher (inject, child env block, identity, hang dump).
// Pure helpers are unit-tested in tests/test_inject.cpp.
namespace loader {
[[nodiscard]] bool is_x64_pe(core::span<const core::u8> image) noexcept;
[[nodiscard]] const char* explain_exit(core::u32 code) noexcept;
[[nodiscard]] std::string expand_env(const std::string& text);

// `[proxy]` DLL names: the section values, or `<alias>.dll` per `modules`, sorted+deduped.
[[nodiscard]] std::vector<std::string> proxy_files(const core::Config& config);

// Full launcher: identity -> preflight -> CreateProcess(SUSPENDED) -> entry spin ->
// remote LoadLibraryW + rtc_layer_bootstrap -> wait -> TARGET/COMMIT lines.
// Returns the target exit code; 2 on an internal error, 3 refused preflight, 4 run timeout.
int launch(const core::Config& config, const wchar_t* config_abs);
} // namespace loader
