#pragma once
#include "core/base.h"

#include <atomic>

namespace loader {
using core::u32;
using core::u64;
using core::usize;

inline constexpr usize MAX_HOOKS = 16;
inline constexpr usize SAMPLES = 64;

struct HookStat {
  std::atomic<u64> calls{0};
  std::atomic<u64> args[SAMPLES][4];
};
inline HookStat STATS[MAX_HOOKS];

// Original function pointers, filled by the IAT patcher before the slot swaps.
// C linkage: tramp.asm references the bare symbol.
extern "C" u64 RTC_ORIG[MAX_HOOKS];

// Called from tramp.asm before the tail jump to the original function.
extern "C" void on_call(u32 slot, const u64* saved) noexcept;

// R1 replaces this with the layer's ensure_initialized (as the Rust oracle does);
// a hook path must not pull the whole layer in just to sample a call.
inline void (*on_call_extra)() noexcept = nullptr;

using TrampFn = void (*)();
TrampFn tramp_addr(usize index) noexcept;
} // namespace loader
