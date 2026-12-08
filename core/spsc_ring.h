#pragma once
#include "core/base.h"

#include <memory>
#include <new>
#include <optional>
#include <type_traits>
#include <utility>

namespace core {
// Lock-free SPSC ring. Head and tail live on separate cache lines; each side
// caches the other counter so a hot push/pop does not touch the peer's line.
// Used by the log sink and the per-thread rings (replaces Mutex<VecDeque>).
template <class T>
class SpscRing {
  static_assert(std::is_nothrow_move_constructible_v<T>);

 public:
  explicit SpscRing(usize cap) {
    usize c = 2;
    while (c < cap) c <<= 1;
    mask_ = c - 1;
    slots_ = std::make_unique<Storage[]>(c);
  }
  SpscRing(const SpscRing&) = delete;
  SpscRing& operator=(const SpscRing&) = delete;

  bool push(auto&&... args) noexcept {
    const u64 tail = tail_.load(std::memory_order_relaxed);
    if (tail - head_cache_ > mask_) {
      head_cache_ = head_.load(std::memory_order_acquire);
      if (tail - head_cache_ > mask_) return false;
    }
    std::construct_at(slot(tail), std::forward<decltype(args)>(args)...);
    tail_.store(tail + 1, std::memory_order_release);
    return true;
  }

  std::optional<T> pop() noexcept {
    const u64 head = head_.load(std::memory_order_relaxed);
    if (head == tail_cache_) {
      tail_cache_ = tail_.load(std::memory_order_acquire);
      if (head == tail_cache_) return std::nullopt;
    }
    T* p = slot(head);
    std::optional<T> out(std::move(*p));
    std::destroy_at(p);
    head_.store(head + 1, std::memory_order_release);
    return out;
  }

 private:
  struct Storage {
    alignas(T) unsigned char bytes[sizeof(T)];
  };
  T* slot(u64 index) noexcept {
    return std::launder(reinterpret_cast<T*>(slots_[index & mask_].bytes));
  }

  std::unique_ptr<Storage[]> slots_;
  usize mask_ = 0;
  alignas(64) std::atomic<u64> head_{0};
  u64 tail_cache_ = 0;
  alignas(64) std::atomic<u64> tail_{0};
  u64 head_cache_ = 0;
};
} // namespace core
