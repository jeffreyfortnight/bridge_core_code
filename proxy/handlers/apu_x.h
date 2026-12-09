#pragma once
#include "core/base.h"

#include <array>
#include <map>
#include <optional>
#include <utility>
#include <vector>

namespace proxy::apu {
using core::i32;
using core::u8;
using core::u32;
using core::u64;
using core::usize;

inline constexpr u32 kFacilityApu = 0xACA;
inline constexpr u32 kFacilityAcp = 0xAC8;
constexpr i32 hr(u32 facility, u32 code) noexcept {
  return static_cast<i32>(0x80000000u | (facility << 16) | code);
}
inline constexpr i32 APU_E_HEAP_ALREADY_ALLOCATED = hr(kFacilityApu, 0x001);
inline constexpr i32 APU_E_HEAP_NOT_ALLOCATED = hr(kFacilityApu, 0x002);
inline constexpr i32 ACP_E_ALREADY_ALLOCATED = hr(kFacilityAcp, 0x001);
inline constexpr i32 ACP_E_NOT_ALLOCATED = hr(kFacilityAcp, 0x002);
inline constexpr u32 APU_ALLOC_CACHED = 0x1;
inline constexpr u32 APU_ALLOC_NONCACHED = 0x2;
inline constexpr usize SHAPE_CONTEXTS_BYTES = 96;
inline constexpr usize SHAPE_PTR_OFF = 24;
inline constexpr usize SHAPE_TOKEN_OFF = 72;
inline constexpr std::array<u32, 6> SHAPE_ELEMENT = {32, 160, 32, 16, 64, 32};

[[nodiscard]] u32 round64k(u32 v) noexcept;

class Arena {
 public:
  Arena() = default;
  Arena(u32 start, u32 end);
  [[nodiscard]] std::optional<u32> alloc(u32 size, u32 align);
  bool free(u32 off);
  [[nodiscard]] bool owns(u32 off) const noexcept;
  [[nodiscard]] u32 bytes_in_use() const noexcept;
  [[nodiscard]] const std::vector<std::pair<u32, u32>>& free_ranges() const noexcept { return free_; }

 private:
  std::vector<std::pair<u32, u32>> free_;
  std::map<u32, u32> allocs_;
};

// P-0029 A1: dump the last ACP commands + unmapped notification tokens.
void acp_blackbox_flush(const char* tag);
} // namespace proxy::apu

extern "C" proxy::apu::i32 rtc_typed_apu_create_heap(proxy::apu::u32 cached, proxy::apu::u32 noncached);
extern "C" proxy::apu::i32 rtc_typed_apu_alloc(void** va_out, proxy::apu::u32* pa_out, proxy::apu::u32 size,
                                               proxy::apu::u32 alignment, proxy::apu::u32 flags);
extern "C" void rtc_typed_apu_free(void* va);
extern "C" proxy::apu::u32 rtc_typed_apu_map_virtual_address(const void* va);
extern "C" void* rtc_typed_apu_map_apu_address(proxy::apu::u32 token);
extern "C" bool rtc_typed_apu_is_virtual_address_valid(const void* va, proxy::apu::u32 alignment);
extern "C" proxy::apu::i32 rtc_typed_acphal_allocate_shape_contexts(void* ctx);
extern "C" proxy::apu::i32 rtc_typed_acphal_release_shape_contexts();
extern "C" proxy::apu::i32 rtc_typed_acphal_create(void** out);
