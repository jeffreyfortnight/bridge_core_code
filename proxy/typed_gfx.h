#pragma once
#include "core/base.h"

#include "proxy/typed_common.h"

#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace proxy::gfx {
using core::i32;
using core::u8;
using core::u32;
using core::u64;
using core::usize;

struct VmConfig {
  u32 flags;
  u32 page_table_4mb_pages;
  u32 fb_preserve_bytes;
  u32 pad;
  u64 min_valid_gpu_addr;
  u64 max_valid_gpu_addr;
};
static_assert(sizeof(VmConfig) == 32);
static_assert(alignof(VmConfig) == 8);
static_assert(offsetof(VmConfig, flags) == 0);
static_assert(offsetof(VmConfig, page_table_4mb_pages) == 4);
static_assert(offsetof(VmConfig, fb_preserve_bytes) == 8);
static_assert(offsetof(VmConfig, min_valid_gpu_addr) == 16);
static_assert(offsetof(VmConfig, max_valid_gpu_addr) == 24);

inline constexpr u64 GIB = 1ull << 30;
inline constexpr u64 PRECEDENT_MIN = 2 * GIB;
inline constexpr u64 PRECEDENT_MAX = 159 * GIB + 3 * (1ull << 27);
inline constexpr u32 PRECEDENT_PAGE_TABLE_MAX = 33;
inline constexpr u32 PRECEDENT_FB_PRESERVE_MAX = 64 * 1024 * 1024;

struct Outcome {
  i32 hr = 0;
  std::optional<std::pair<u64, u64>> outputs;
  const char* grade = "";
  const char* reason = "";
};

[[nodiscard]] Outcome decide(typed::GfxVm mode, std::optional<std::pair<u64, u64>> span);
[[nodiscard]] std::vector<const char*> input_warnings(const VmConfig& c);
} // namespace proxy::gfx

extern "C" proxy::gfx::i32 rtc_typed_d3d12_configure_virtual_memory_x(proxy::gfx::VmConfig* p);
