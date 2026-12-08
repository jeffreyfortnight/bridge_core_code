#pragma once
#include "core/flat_map.h"

#include <algorithm>
#include <utility>

namespace core {
// Non-overlapping [lo, hi) regions -> V, point lookup. For memory regions and
// the slot-85 heap cache (one host heap per allocation base).
template <class V>
class IntervalMap {
 public:
  void insert(u64 lo, u64 hi, V value) { m_.insert_or_assign(lo, Entry{hi, std::move(value)}); }

  V* find(u64 addr) noexcept {
    auto it = std::upper_bound(m_.begin(), m_.end(), addr,
                               [](u64 a, const auto& entry) { return a < entry.first; });
    if (it == m_.begin()) return nullptr;
    --it;
    return addr < it->second.hi ? &it->second.value : nullptr;
  }

 private:
  struct Entry {
    u64 hi;
    V value;
  };
  FlatMap<u64, Entry> m_;
};
} // namespace core
