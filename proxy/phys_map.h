#pragma once
#include "core/base.h"

#include "proxy/abi_pages.h"

#include <expected>
#include <optional>
#include <tuple>
#include <utility>
#include <vector>

namespace proxy::phys_map {
using core::i32;
using core::u32;
using core::u64;
using core::usize;

inline constexpr usize PAGE = 0x10000;

// RAII batch lock (null when RTC_XMEM_SCATTER_LOCK is off).
class BatchLock {
 public:
  struct Guard {
    explicit Guard(bool h = false) : held(h) {}
    bool held = false;
    ~Guard();
    Guard(const Guard&) = delete;
    Guard& operator=(const Guard&) = delete;
    Guard(Guard&& o) noexcept : held(o.held) { o.held = false; }
  };
  [[nodiscard]] static std::optional<Guard> take();
  [[nodiscard]] static bool serialize_requested(std::optional<std::string_view> value) noexcept;
};

[[nodiscard]] std::optional<usize> page_index_in(usize base, usize count, usize va) noexcept;
[[nodiscard]] std::optional<std::pair<usize, usize>> section_for_va(usize va);
// (start_index, section, count) runs over resolved (section, index) pairs.
[[nodiscard]] std::vector<std::tuple<usize, usize, usize>> group_runs(
    const std::pair<usize, usize>* resolved, usize n);

enum class MapOpKind { Unmap, Map, Fail };
struct MapOp {
  MapOpKind kind = MapOpKind::Fail;
  usize pages = 0;
  u32 gle = 0;
  bool operator==(const MapOp&) const noexcept = default;
};
[[nodiscard]] MapOp plan_scatter(abi_pages::ArrayKind kind, usize pages) noexcept;
[[nodiscard]] MapOp plan_scatter_ex(abi_pages::ArrayKind kind, usize pages, bool allow_mixed) noexcept;

[[nodiscard]] std::expected<usize, u32> map_contiguous(void* base, const usize* pages, usize n);
[[nodiscard]] std::expected<usize, u32> unmap(void* base, usize pages);
} // namespace proxy::phys_map

extern "C" proxy::phys_map::i32 rtc_xmem_section_for_va(proxy::phys_map::usize va,
                                                        proxy::phys_map::usize* out_section,
                                                        proxy::phys_map::usize* out_offset);
