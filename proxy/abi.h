#pragma once
#include "core/base.h"

#include <atomic>

// R1: C++ mirror of proxy/shared/proxy_abi.rs. The layout is the wire contract
// between the proxy DLLs (still Rust) and the C++ layer; the static_asserts below
// are the check, so adding a field on one side fails the build, not a run.
namespace proxy {
using core::u32;
using core::u64;
using core::usize;

inline constexpr u32 ABI_VERSION = 1;
inline constexpr usize SAMPLES = 64;

inline constexpr u32 KIND_TYPED = 0;
inline constexpr u32 KIND_STUB = 1;
inline constexpr u32 KIND_FORWARD = 2;

inline constexpr u32 RET_CONST = 0;
inline constexpr u32 RET_ARG0 = 1;

struct Sample {
  std::atomic<u64> args[4];
  std::atomic<u64> caller_rva;
  std::atomic<u64> ret;
};

struct Slot {
  const char* name;
  const char* fwd;
  u32 kind;
  u32 default_ret_kind;
  u64 default_ret_val;
  std::atomic<u32> ret_ready;
  std::atomic<u32> ret_kind;
  std::atomic<u64> ret_val;
  std::atomic<usize> fwd_fn;
  std::atomic<u64> fwd_hits;
  std::atomic<u64> calls;
  Sample samples[SAMPLES];
};

struct Info {
  u32 abi;
  u32 n;
  const char* module;
  const Slot* slots;
};

static_assert(sizeof(Sample) == 48);
static_assert(sizeof(Slot) == 3144);
static_assert(sizeof(Info) == 24);
static_assert(std::atomic<u64>::is_always_lock_free);
} // namespace proxy
