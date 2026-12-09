#pragma once
#include "core/base.h"

#include <string_view>

namespace proxy::devwrap {
using core::usize;

using LoggerFn = void (*)(const char*);
void set_logger(LoggerFn f) noexcept;
void log(std::string_view msg);
void diag_line(std::string_view msg);
// Single-region VirtualQuery predicates (Rust devwrap::readable/writable).
[[nodiscard]] bool readable(usize addr, usize len) noexcept;
[[nodiscard]] bool writable(usize addr, usize len) noexcept;
} // namespace proxy::devwrap
