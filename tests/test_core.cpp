#include "tests/check.h"

#include "core/arena.h"
#include "core/flat_map.h"
#include "core/interval_map.h"
#include "core/spsc_ring.h"

#include <atomic>
#include <thread>
#include <vector>

using namespace core;

TEST(align_up_rounds_to_power_of_two) {
  CHECK(core::align_up(0, 16) == 0);
  CHECK(core::align_up(1, 16) == 16);
  CHECK(core::align_up(16, 16) == 16);
  CHECK(core::align_up(17, 64) == 64);
  CHECK(core::align_up(64, 64) == 64);
}

TEST(flat_map_insert_find_erase) {
  core::FlatMap<u64, u64> map;
  CHECK(map.empty());
  for (u64 i = 0; i < 1000; ++i) map.insert_or_assign(i * 3, i);
  CHECK(map.size() == 1000);
  CHECK(*map.find(0) == 0);
  CHECK(*map.find(2997) == 999);
  CHECK(map.find(1) == nullptr);
  CHECK(map.find(2998) == nullptr);
  map.insert_or_assign(3, 42);
  CHECK(*map.find(3) == 42);
  map.erase(3);
  CHECK(map.find(3) == nullptr);
  CHECK(map.size() == 999);
}

TEST(interval_map_point_lookup) {
  core::IntervalMap<u32> regions;
  regions.insert(0x1000, 0x2000, 1);
  regions.insert(0x2000, 0x3000, 2);
  CHECK(*regions.find(0x1000) == 1);
  CHECK(*regions.find(0x1fff) == 1);
  CHECK(*regions.find(0x2000) == 2);
  CHECK(regions.find(0x0fff) == nullptr);
  CHECK(regions.find(0x3000) == nullptr);
  regions.insert(0x4000, 0x5000, 3);
  CHECK(*regions.find(0x4abc) == 3);
  CHECK(regions.find(0x3fff) == nullptr);
}

TEST(spsc_ring_order_full_and_wrap) {
  core::SpscRing<u32> ring(8);
  for (u32 i = 0; i < 8; ++i) CHECK(ring.push(i));
  CHECK(!ring.push(99));
  for (u32 i = 0; i < 8; ++i) {
    auto value = ring.pop();
    CHECK(value.has_value());
    CHECK(value.has_value() && *value == i);
  }
  CHECK(!ring.pop().has_value());
  for (u32 i = 0; i < 100; ++i) {
    CHECK(ring.push(i));
    auto value = ring.pop();
    CHECK(value.has_value() && *value == i);
  }
}

TEST(spsc_ring_two_threads_sum) {
  constexpr u32 N = 200000;
  core::SpscRing<u32> ring(1024);
  std::atomic<bool> done{false};
  std::atomic<u64> sum{0};
  std::thread consumer([&] {
    for (;;) {
      if (auto value = ring.pop()) {
        sum.fetch_add(*value, std::memory_order_relaxed);
        continue;
      }
      if (done.load(std::memory_order_acquire)) {
        while (auto value = ring.pop()) sum.fetch_add(*value, std::memory_order_relaxed);
        break;
      }
    }
  });
  std::thread producer([&] {
    for (u32 i = 1; i <= N; ++i)
      while (!ring.push(i)) {
      }
    done.store(true, std::memory_order_release);
  });
  producer.join();
  consumer.join();
  CHECK(sum.load() == static_cast<u64>(N) * (N + 1) / 2);
}

TEST(arena_bump_mark_rewind_and_alignment) {
  core::Arena arena(64);
  void* first = arena.alloc(1, 1);
  CHECK(first != nullptr);
  const auto mark = arena.mark();
  void* aligned = arena.alloc(128, 64);
  CHECK(aligned != nullptr);
  CHECK(reinterpret_cast<usize>(aligned) % 64 == 0);
  arena.rewind(mark);
  // Do not assume malloc reuses the freed chunk address: the contract is that
  // rewind restores the mark and a following aligned allocation still succeeds.
  void* again = arena.alloc(128, 64);
  CHECK(again != nullptr);
  CHECK(reinterpret_cast<usize>(again) % 64 == 0);
  arena.reset();
  CHECK(arena.alloc(16, 16) != nullptr);

  core::Arena tiny(32);
  void* q0 = tiny.alloc(32, 8);
  void* q1 = tiny.alloc(32, 8);
  CHECK(q0 != nullptr && q1 != nullptr && q0 != q1);
  CHECK(tiny.alloc(8, 3) == nullptr); // alignment must be a power of two
}

TEST(zero_alloc_gate_counts_under_scope_only) {
  const u64 before = core::allocs_under_guard();
  void* outside = ::operator new(16);
  CHECK(core::allocs_under_guard() == before);
  ::operator delete(outside);

  void* inside = nullptr;
  {
    core::NoAllocScope guard;
    inside = ::operator new(64);
  }
  CHECK(core::allocs_under_guard() == before + 1);
  ::operator delete(inside);
}
