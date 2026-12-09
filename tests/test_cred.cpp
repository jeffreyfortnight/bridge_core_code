// R2: mirror of the Rust unit tests in typed_cred.rs (oracle behavior).
#include "tests/check.h"

#include "proxy/handlers/cred_x.h"

#include <atomic>
#include <cstring>

using namespace proxy::cred;

namespace {
void put_u16(u8* p, u16 v) { std::memcpy(p, &v, 2); }
void put_u32(u8* p, u32 v) { std::memcpy(p, &v, 4); }
void put_u64(u8* p, u64 v) { std::memcpy(p, &v, 8); }
void put_usize(u8* p, usize v) { std::memcpy(p, &v, sizeof(v)); }
} // namespace

TEST(cred_queue_desc1_layout_matches_measured_image_stores) {
  u8 b[0x20]{};
  put_u64(b + 0, 1);
  put_u16(b + 8, 0xBF);
  b[10] = 2;
  put_usize(b + 16, 0x12345678);
  put_u64(b + 24, 1);
  const QueueDesc1 d = queue_desc1_from_bytes(b);
  CHECK(d.head.source_type == 1);
  CHECK(d.head.capacity == 0xBF);
  CHECK(d.head.priority == 2);
  CHECK(d.head.name == 0x12345678);
  CHECK(d.options == 1);
}

TEST(cred_request_layout_matches_dstorage_xs_h) {
  u8 b[0x48]{};
  put_usize(b + 8, 0x1000);
  put_u32(b + 24, 0x8000);
  put_usize(b + 32, 0x2000);
  put_u64(b + 40, 0x30);
  put_u32(b + 48, 0x8000);
  put_u64(b + 56, 0xAB);
  const ConsoleRequest r = console_request_from_bytes(b);
  CHECK(r.dest.ptr == 0x1000);
  CHECK(r.dest_size == 0x8000);
  CHECK(r.file == 0x2000);
  CHECK(r.file_offset == 0x30);
  CHECK(r.source_size == 0x8000);
  CHECK(r.tag == 0xAB);
  CHECK(r.source_type() == 0);
}

TEST(cred_request_option_bits_match_the_header) {
  u8 b[0x48]{};
  const u64 options = 1 | (3ull << 1) | (4ull << 5) | (1ull << 21) | (1ull << 22) | (1ull << 23);
  put_u64(b, options);
  const ConsoleRequest r = console_request_from_bytes(b);
  CHECK((r.options & 1u) == 1);
  CHECK(((r.options >> 1) & 0xFu) == 3);
  CHECK(((r.options >> 5) & 0xFFFFu) == 4);
  CHECK(((r.options >> 21) & 1u) == 1);
  CHECK(r.source_type() == 1);
  CHECK(((r.options >> 23) & 1u) == 1);
}

TEST(cred_signal_uses_the_fence_signal_slot) {
  static std::atomic<u64> slot8_calls{0};
  static std::atomic<u64> slot10_value{0};
  struct Obj {
    const usize* vtbl;
  };
  static usize vt[11]{};
  const auto s8 = +[](void*) -> u64 {
    slot8_calls.fetch_add(1, std::memory_order_seq_cst);
    return 0;
  };
  const auto s10 = +[](void*, u64 v) -> i32 {
    slot10_value.store(v, std::memory_order_seq_cst);
    return 0;
  };
  for (auto& entry : vt) entry = reinterpret_cast<usize>(s8);
  vt[FENCE_SIGNAL_SLOT] = reinterpret_cast<usize>(s10);
  const Obj obj{vt};
  signal_fence(const_cast<Obj*>(&obj), 0x12345678);
  CHECK(slot10_value.load(std::memory_order_seq_cst) == 0x12345678);
  CHECK(slot8_calls.load(std::memory_order_seq_cst) == 0);
}

TEST(cred_status_set_ignores_out_of_range) {
  StatusArray* a = status_array_create(2);
  a->set(0, 5);
  a->set(2, 9);
  CHECK(a->entries[0].load(std::memory_order_seq_cst) == 5);
  CHECK(a->entries[1].load(std::memory_order_seq_cst) == E_PENDING);
  delete[] a->entries;
  delete a;
}
