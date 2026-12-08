#pragma once
#include "core/base.h"

#include <algorithm>
#include <functional>
#include <utility>
#include <vector>

namespace core {
// Sorted-vector map: cache-friendly, no nodes, binary search. Replaces the
// linear scans of the Rust phys_map/page_ledger containers.
template <class K, class V, class Cmp = std::less<K>>
class FlatMap {
 public:
  V* find(const K& key) noexcept {
    auto it = lower(key);
    return (it != v_.end() && !Cmp{}(key, it->first)) ? &it->second : nullptr;
  }
  const V* find(const K& key) const noexcept {
    auto it = lower(key);
    return (it != v_.end() && !Cmp{}(key, it->first)) ? &it->second : nullptr;
  }

  V& insert_or_assign(K key, V value) {
    auto it = lower(key);
    if (it != v_.end() && !Cmp{}(key, it->first)) {
      it->second = std::move(value);
      return it->second;
    }
    it = v_.insert(it, {std::move(key), std::move(value)});
    return it->second;
  }

  void erase(const K& key) {
    auto it = lower(key);
    if (it != v_.end() && !Cmp{}(key, it->first)) v_.erase(it);
  }

  // R1 config parser needs a default-constructed slot without a second lookup.
  V& find_or_insert(const K& key) {
    auto it = lower(key);
    if (it != v_.end() && !Cmp{}(key, it->first)) return it->second;
    return v_.insert(it, {key, V{}})->second;
  }

  auto begin() noexcept { return v_.begin(); }
  auto end() noexcept { return v_.end(); }
  auto begin() const noexcept { return v_.begin(); }
  auto end() const noexcept { return v_.end(); }
  [[nodiscard]] usize size() const noexcept { return v_.size(); }
  [[nodiscard]] bool empty() const noexcept { return v_.empty(); }

 private:
  auto lower(const K& key) noexcept {
    return std::lower_bound(v_.begin(), v_.end(), key,
                            [](const auto& entry, const K& k) { return Cmp{}(entry.first, k); });
  }
  auto lower(const K& key) const noexcept {
    return std::lower_bound(v_.begin(), v_.end(), key,
                            [](const auto& entry, const K& k) { return Cmp{}(entry.first, k); });
  }

  std::vector<std::pair<K, V>> v_;
};
} // namespace core
