#pragma once
#include "core/base.h"

#include <deque>
#include <string>
#include <vector>

namespace proxy::stop_ring {
using core::i32;
using core::u16;
using core::u32;
using core::u64;
using core::usize;

inline constexpr usize SLOT_COUNT = 160;
inline constexpr usize RING_CAPACITY = 64;

struct SlotCall {
  u64 seq = 0;
  u16 slot = 0;
  i32 hr = 0;
};

enum class RingNote { FirstSeen, FirstFailure, Routine, OutOfRange };

class StopRing {
 public:
  StopRing();
  [[nodiscard]] RingNote note(u16 slot, i32 hr);
  [[nodiscard]] std::vector<std::string> recent_lines() const;
  [[nodiscard]] usize seen_count() const noexcept;

 private:
  bool seen_[SLOT_COUNT]{};
  bool failed_[SLOT_COUNT]{};
  std::deque<SlotCall> recent_;
  u64 seq_ = 0;
};
} // namespace proxy::stop_ring
