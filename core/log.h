#pragma once
#include "core/base.h"

namespace core::log {
enum class Level : u32 { Debug, Info, Warn, Error };

// One sink thread drains a lock-free SPSC ring. init() is called once by the
// launcher; line() is safe from any thread and performs no allocation.
void init(const wchar_t* directory) noexcept;
void line(Level level, const char* fmt, ...) noexcept;
void shutdown() noexcept;
} // namespace core::log
