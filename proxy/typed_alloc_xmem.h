#pragma once
#include "core/base.h"

#include "proxy/typed_common.h"

#include <optional>
#include <string>
#include <vector>

namespace proxy::xmem {
using core::u32;
using core::u64;
using core::usize;

inline constexpr u32 MEM_COMMIT = 0x00001000;
inline constexpr u32 MEM_RESERVE = 0x00002000;
inline constexpr u32 MEM_REPLACE_PLACEHOLDER = 0x00004000;
inline constexpr u32 MEM_RESERVE_PLACEHOLDER = 0x00040000;
inline constexpr u32 MEM_RELEASE = 0x00008000;
inline constexpr u32 MEM_PRESERVE_PLACEHOLDER = 0x00000002;
inline constexpr u32 MEM_RESET = 0x00080000;
inline constexpr u32 MEM_TOP_DOWN = 0x00100000;
inline constexpr u32 MEM_WRITE_WATCH = 0x00200000;
inline constexpr u32 MEM_PHYSICAL = 0x00400000;
inline constexpr u32 MEM_ROTATE = 0x00800000;
inline constexpr u32 MEM_RESET_UNDO = 0x01000000;
inline constexpr u32 MEM_LARGE_PAGES = 0x20000000;
inline constexpr u32 MEM_64K_PAGES = MEM_LARGE_PAGES | MEM_PHYSICAL;
inline constexpr u32 PAGE_NOCACHE = 0x00000200;
inline constexpr u32 PAGE_NOACCESS = 0x00000001;
inline constexpr u32 PAGE_READWRITE = 0x00000004;

inline constexpr u64 XMEM_CPU = 0x01;
inline constexpr u64 XMEM_GRAPHICS = 0x02;
inline constexpr u64 XMEM_TOOL = 0x10;
inline constexpr u64 XMEM_MAPPABLE = 0x20;
inline constexpr u64 XMEM_BANDWIDTH = 0x80;
inline constexpr u32 XMEM_TAG_SHIFT = 40;
inline constexpr u64 XMEM_KNOWN_MASK =
    XMEM_CPU | XMEM_GRAPHICS | XMEM_TOOL | XMEM_MAPPABLE | XMEM_BANDWIDTH | (0xFFFFFFULL << XMEM_TAG_SHIFT);

struct Decision {
  bool call = false;
  u32 alloc_type = 0;
  u32 protect = 0;
  u32 error = 0;
  const char* reason = "";
  bool operator==(const Decision&) const noexcept = default;
};

struct Translation {
  Decision decision{};
  u32 dropped_type_bits = 0;
  u32 dropped_prot_bits = 0;
  u64 undecoded_xmem_bits = 0;
  std::vector<std::string> notes;
};

[[nodiscard]] std::string decode_xmem_flags(u64 f);
[[nodiscard]] Translation translate(usize size, u32 alloc_type, u64 xmem_flags, u32 protect_raw,
                                    const typed::Policy& pol);
[[nodiscard]] bool placeholder_enabled() noexcept;

struct Region {
  usize base = 0;
  usize size = 0;
  u64 xmem_flags = 0;
  u32 orig_type = 0;
  u32 host_type = 0;
};

bool record_region(const Region& r);
[[nodiscard]] std::vector<Region> regions_snapshot();
[[nodiscard]] std::optional<std::pair<usize, usize>> largest_region_containing(
    usize va, const std::vector<Region>& regions) noexcept;
[[nodiscard]] std::optional<std::pair<usize, usize>> enclosing_region(usize va);
[[nodiscard]] std::optional<Region> enclosing_region_record(usize va);
[[nodiscard]] std::optional<std::pair<u64, u64>> regions_span();
void clear_regions_for_test();

using VirtualAlloc2Fn = void* (*)(void* process, void* addr, usize size, u32 alloc_type, u32 protect,
                                  void* params, u32 param_count);
[[nodiscard]] VirtualAlloc2Fn virtual_alloc2() noexcept;
} // namespace proxy::xmem

extern "C" void* rtc_typed_xmem_virtual_alloc(void* base, proxy::xmem::usize size, proxy::xmem::u32 alloc_type,
                                              proxy::xmem::u64 xmem_flags, proxy::xmem::u32 page_protection);
