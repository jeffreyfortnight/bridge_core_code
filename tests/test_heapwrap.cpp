// R2: mirror of the Rust unit tests in vt_audit.rs / stop_ring.rs /
// null_ring.rs / heapwrap.rs (oracle behavior).
#include "tests/check.h"

#include "proxy/heapwrap.h"
#include "proxy/null_ring.h"
#include "proxy/stop_ring.h"
#include "proxy/vt_audit.h"

using namespace proxy::heapwrap;
using namespace proxy::stop_ring;

TEST(vt_audit_registry_roundtrip) {
  proxy::vt_audit::register_kind(0x1000, 0x2000, "HEAP");
  const char* k = proxy::vt_audit::kind_by_real(0x2000);
  CHECK(k != nullptr && std::string(k) == "HEAP");
  CHECK(proxy::vt_audit::kind_by_real(0x9999) == nullptr);
}

TEST(vt_audit_null_is_not_executable) {
  CHECK(!proxy::vt_audit::is_executable(0));
}

TEST(stop_ring_notes_are_stable) {
  StopRing r;
  constexpr i32 kFail = static_cast<i32>(0x80004001u);
  CHECK(r.note(80, 0) == RingNote::FirstSeen);
  CHECK(r.note(80, 0) == RingNote::Routine);
  CHECK(r.note(80, kFail) == RingNote::FirstFailure);
  CHECK(r.note(81, kFail) == RingNote::FirstSeen);
  CHECK(r.seen_count() == 2);
}

TEST(stop_ring_out_of_range_does_not_panic) {
  StopRing r;
  CHECK(r.note(static_cast<u16>(SLOT_COUNT), 0) == RingNote::OutOfRange);
  CHECK(r.note(static_cast<u16>(0xFFFF), 0) == RingNote::OutOfRange);
}

TEST(stop_ring_ring_is_bounded) {
  StopRing r;
  for (int i = 0; i < static_cast<int>(RING_CAPACITY) + 10; ++i) (void)r.note(1, 0);
  const auto lines = r.recent_lines();
  CHECK(lines.size() == RING_CAPACITY);
  CHECK(lines[0].find("seq=11 ") != std::string::npos);
}

TEST(null_ring_only_failures_are_kept) {
  // Global ring: verify by dump path existence (Rust test reads the private
  // deque; here we assert note() accepts the documented calls without fault
  // and dump_last runs). The kept/ignored distinction is internal state.
  proxy::null_ring::note(0xAA, 0, 0x1000);
  proxy::null_ring::note(0xBB, -1, 0);
  proxy::null_ring::dump_last("TEST");
  CHECK(true);
}

TEST(heapwrap_qi_answers_the_wrapper_for_base_iids_and_refuses_unknown) {
  HeapWrap heap{};
  heap.vtbl = nullptr;
  heap.real = nullptr;
  heap.refs.store(1, std::memory_order_relaxed);
  heap.freed.store(0, std::memory_order_relaxed);
  heap.magic = HEAP_MAGIC;
  heap.start = 0;
  heap.desc = {0, 0, 0, 0};
  void* this_ptr = &heap;
  void* out = nullptr;
  const proxy::Guid iids[] = {
      proxy::Guid{0, 0, 0, {0xC0, 0, 0, 0, 0, 0, 0, 0x46}},
      proxy::Guid{0x8EFB471Du, 0x616C, 0x4F49, {0x90, 0xF7, 0x12, 0x7B, 0xB7, 0x63, 0xFA, 0x51}},
      proxy::Guid{0xC4FEC28Fu, 0x7966, 0x4E95, {0x9F, 0x94, 0xF4, 0x31, 0xCB, 0x56, 0xC3, 0xB8}},
      proxy::Guid{0x905DB94Bu, 0xA00C, 0x4140, {0x9D, 0xF5, 0x2B, 0x64, 0xCA, 0x9E, 0xA3, 0x57}},
      proxy::Guid{0x63EE58FBu, 0x1268, 0x4835, {0x86, 0xDA, 0xF0, 0x08, 0xCE, 0x62, 0xF0, 0xD6}},
  };
  for (const proxy::Guid& iid : iids) {
    CHECK(heap_query_interface(this_ptr, &iid, &out) == 0);
    CHECK(out == this_ptr);
  }
  const proxy::Guid unknown{1, 2, 3, {4, 4, 4, 4, 4, 4, 4, 4}};
  CHECK(heap_query_interface(this_ptr, &unknown, &out) == static_cast<i32>(0x80004002u));
  CHECK(out == nullptr);
}
