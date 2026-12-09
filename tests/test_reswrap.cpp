// R2: mirror of the Rust unit test in reswrap.rs (oracle behavior).
#include "tests/check.h"

#include "proxy/guid.h"
#include "proxy/reswrap.h"

#include <array>
#include <atomic>

namespace {
using core::i32;
using core::u32;
using core::usize;
std::atomic<usize> g_fake_qi_calls{0};

extern "C" i32 fake_qi(void* this_, const proxy::Guid*, void** out) {
  g_fake_qi_calls.fetch_add(1, std::memory_order_relaxed);
  *out = this_;
  return 0;
}
extern "C" usize fake_desc(void*, u32* out, usize, usize) {
  *out = 0x5A5A;
  return 0;
}

struct FakeObj {
  const usize* vtbl;
};

const std::array<usize, 32>& fake_vt() {
  static const std::array<usize, 32> vt = [] {
    std::array<usize, 32> a{};
    a[0] = reinterpret_cast<usize>(&fake_qi);
    a[10] = reinterpret_cast<usize>(&fake_desc);
    return a;
  }();
  return vt;
}
} // namespace

TEST(reswrap_hook_forwards_and_keeps_object_identity) {
  FakeObj obj{fake_vt().data()};
  void* this_ptr = &obj;
  proxy::reswrap::wrap(this_ptr, proxy::reswrap::KIND_RESOURCE);
  const usize* hooked = obj.vtbl;
  CHECK(hooked != fake_vt().data());
  const usize before = g_fake_qi_calls.load(std::memory_order_relaxed);

  const auto qi = reinterpret_cast<i32 (*)(void*, const proxy::Guid*, void**)>(hooked[0]);
  const proxy::Guid iid{1, 2, 3, {4, 4, 4, 4, 4, 4, 4, 4}};
  void* out = nullptr;
  CHECK(qi(this_ptr, &iid, &out) == 0);
  CHECK(out == this_ptr);
  CHECK(g_fake_qi_calls.load(std::memory_order_relaxed) == before + 1);

  const auto desc = reinterpret_cast<usize (*)(void*, u32*)>(hooked[10]);
  u32 v = 0;
  desc(this_ptr, &v);
  CHECK(v == 0x5A5A);

  const usize* vt_before = obj.vtbl;
  proxy::reswrap::wrap(this_ptr, proxy::reswrap::KIND_RESOURCE);
  CHECK(obj.vtbl == vt_before);
}
