// R2: C++ port of proxy/crates/rtc-proxy/src/stop_ring.rs.
#include "proxy/stop_ring.h"

#include <cstdio>

namespace proxy::stop_ring {

StopRing::StopRing() = default;

RingNote StopRing::note(u16 slot, i32 hr) {
  seq_ += 1;
  if (recent_.size() == RING_CAPACITY) recent_.pop_front();
  recent_.push_back(SlotCall{seq_, slot, hr});
  const usize i = slot;
  if (i >= SLOT_COUNT) return RingNote::OutOfRange;
  if (!seen_[i]) {
    seen_[i] = true;
    if (hr < 0) failed_[i] = true;
    return RingNote::FirstSeen;
  }
  if (hr < 0 && !failed_[i]) {
    failed_[i] = true;
    return RingNote::FirstFailure;
  }
  return RingNote::Routine;
}

std::vector<std::string> StopRing::recent_lines() const {
  std::vector<std::string> out;
  for (const SlotCall& c : recent_) {
    char buf[128];
    std::snprintf(buf, sizeof(buf), "RING seq=%llu slot=0x%x (byte_off=0x%llx) hr=0x%x",
                  static_cast<unsigned long long>(c.seq), c.slot,
                  static_cast<unsigned long long>(static_cast<usize>(c.slot) * 8),
                  static_cast<u32>(c.hr));
    out.emplace_back(buf);
  }
  return out;
}

usize StopRing::seen_count() const noexcept {
  usize n = 0;
  for (const bool s : seen_)
    if (s) ++n;
  return n;
}
} // namespace proxy::stop_ring
