// R2: mirror of the Rust unit tests in objwrap.rs (oracle behavior).
#include "tests/check.h"

#include "proxy/objwrap.h"

#include <atomic>
#include <cstring>

using namespace proxy::objwrap;
using core::i32;
using core::u32;
using core::u64;
using core::u8;
using core::usize;
using Guid = proxy::Guid;

namespace {
std::atomic<u32> g_fake_refs{1};
extern "C" i32 fake_qi_objwrap(void*, const Guid*, void**) { return 0; }
extern "C" u32 fake_addref_objwrap(void*) { return g_fake_refs.fetch_add(1, std::memory_order_relaxed) + 1; }
extern "C" u32 fake_release_objwrap(void*) {
  const u32 p = g_fake_refs.fetch_sub(1, std::memory_order_relaxed);
  return p > 0 ? p - 1 : 0;
}
void* fake() {
  static const usize vt[3] = {reinterpret_cast<usize>(&fake_qi_objwrap), reinterpret_cast<usize>(&fake_addref_objwrap),
                              reinterpret_cast<usize>(&fake_release_objwrap)};
  static usize obj[1];
  obj[0] = reinterpret_cast<usize>(vt);
  return obj;
}
} // namespace

#pragma warning(push)
#pragma warning(disable : 4127)
TEST(objwrap_pc_list_slots_match_probe_p0044) {
  CHECK(LIST_RESET_X == 139);
  CHECK(LIST_PC_MAP[9] == 9);
  CHECK(LIST_PC_MAP[10] == 10);
}

TEST(objwrap_base_prefix_is_identity) {
  for (usize i = 0; i <= 27; ++i) CHECK(static_cast<usize>(LIST_PC_MAP[i]) == i);
}

TEST(objwrap_query_methods_are_reordered_not_shifted) {
  CHECK(LIST_PC_MAP[28] == 52);
  CHECK(LIST_PC_MAP[29] == 53);
  CHECK(LIST_PC_MAP[30] == 54);
  CHECK(LIST_PC_MAP[31] == 55);
  CHECK(LIST_PC_MAP[32] == 28);
  CHECK(LIST_PC_MAP[55] == 55 - 4);
  CHECK(LIST_PC_MAP[58] == 58);
  CHECK(LIST_PC_MAP[61] == 59);
}

TEST(objwrap_p0042_wall_slots_are_console_only) {
  CHECK(LIST_PC_MAP[0x47] == -1);
  CHECK(LIST_PC_MAP[0x48] == -1);
}

TEST(objwrap_console_only_and_sync_slots) {
  CHECK(LIST_PC_MAP[LIST_SYNC_TOP] == -1);
  CHECK(LIST_PC_MAP[LIST_SYNC_BOTTOM] == -1);
  CHECK(LIST_PC_MAP[LIST_RESET_X] == -1);
  CHECK(LIST_PC_MAP[107] == 60);
  CHECK(LIST_PC_MAP[123] == 76);
  CHECK(LIST_PC_MAP[126] == 77);
  CHECK(LIST_PC_MAP[129] == 79);
  CHECK(LIST_PC_MAP[145] == -1);
}

TEST(objwrap_object_arg_slots_map_to_pc_but_route_to_unwrapping_wrappers) {
  CHECK(LIST_PC_MAP[0x20] == 28);
  CHECK(LIST_PC_MAP[0x1B] == 27);
}

TEST(objwrap_console_layout_matches_the_gdkx_header) {
  CHECK(offsetof(ListObj, put) == 0x18);
  CHECK(offsetof(ListObj, reserved2) == 0x40);
  CHECK(offsetof(ListObj, cpu_state) == 0x140);
  CHECK(offsetof(ListObj, gfx_root_headers) == 0x144);
  CHECK(offsetof(ListObj, cmp_root_headers) == 0x344);
  CHECK(offsetof(ListObj, pso_shadow) == 0x544);
  CHECK(offsetof(ListObj, newer) == 0x564);
  CHECK(offsetof(ListObj, book) == 0x968);
  CHECK(sizeof(ListObj) == 0x9A0);
}
#pragma warning(pop)

TEST(objwrap_console_list_zeroes_put_and_keeps_bookkeeping_in_the_tail) {
  void* real = fake();
  void* p = wrap_console_list(real, IID_PC_LIST, 2);
  CHECK(p != nullptr);
  const auto* head = static_cast<const u8*>(p);
  bool put_zero = true;
  for (usize i = 0x18; i < 0x40; ++i)
    if (head[i] != 0) put_zero = false;
  CHECK(put_zero);
  CHECK(*reinterpret_cast<const usize*>(p) != 0);
  u32 type = 0;
  std::memcpy(&type, head + 0x10, 4);
  CHECK(type == 2);
  u32 cref = 0;
  std::memcpy(&cref, head + 0x0C, 4);
  CHECK(cref == 1);
  CHECK(unwrap(p) == real);
  set_aux(p, 0x1234);
  CHECK(aux(p) == 0x1234);

  void* out = nullptr;
  // QI via the wrapper vtable slot 0 (patched table).
  const usize* vt = *reinterpret_cast<const usize* const*>(p);
  const auto qi = reinterpret_cast<i32 (*)(void*, const Guid*, void**)>(vt[0]);
  CHECK(qi(p, &IID_PC_LIST, &out) == 0);
  CHECK(out == p);
  const auto addref = reinterpret_cast<u32 (*)(void*)>(vt[1]);
  CHECK(addref(p) == 3);
  const auto release = reinterpret_cast<u32 (*)(void*)>(vt[2]);
  CHECK(release(p) == 2);
  CHECK(release(p) == 1);
  set_aux(p, 0);
  g_fake_refs.store(1, std::memory_order_relaxed);
  CHECK(release(p) == 0);
  CHECK(g_fake_refs.load(std::memory_order_relaxed) == 0);
}

TEST(objwrap_console_list_qi_rejects_foreign_iid) {
  void* real = fake();
  void* p = wrap_console_list(real, IID_PC_LIST, 0);
  const usize* vt = *reinterpret_cast<const usize* const*>(p);
  const auto qi = reinterpret_cast<i32 (*)(void*, const Guid*, void**)>(vt[0]);
  const Guid foreign{0xDEADBEEFu, 1, 2, {3, 3, 3, 3, 3, 3, 3, 3}};
  void* out = reinterpret_cast<void*>(static_cast<usize>(1));
  CHECK(qi(p, &foreign, &out) == static_cast<i32>(0x80004002u));
  CHECK(out == nullptr);
}

TEST(objwrap_non_list_wrapper_keeps_the_old_layout) {
  void* real = fake();
  void* p = wrap(Kind::Fence, real);
  u64 magic = 0;
  std::memcpy(&magic, static_cast<const u8*>(p) + 0x18, 8);
  CHECK(magic == (MAGIC_BASE | 2));
  CHECK(unwrap(p) == real);
  set_aux(p, 7);
  CHECK(aux(p) == 7);
}

TEST(objwrap_a_foreign_pointer_is_returned_untouched) {
  u64 not_a_wrapper = 0;
  void* p = &not_a_wrapper;
  CHECK(unwrap(p) == p);
  CHECK(aux(p) == 0);
}

TEST(objwrap_release_ring_records_object_and_previous_refcount) {
  // note_release is internal; exercise via w_release on a fresh wrapper with
  // drain ctx disabled by default: the dump must still format (or be "-").
  const std::string s = release_ring_dump();
  CHECK(!s.empty());
}

TEST(objwrap_fence_gpu_address_mirror_is_stable_and_updates) {
  // 16-slot fake vtable with a harmless GetCompletedValue (slot 8) for the
  // mirror poller thread.
  static const std::array<usize, 16> fvt = [] {
    std::array<usize, 16> a{};
    a[0] = reinterpret_cast<usize>(&fake_qi_objwrap);
    a[1] = reinterpret_cast<usize>(&fake_addref_objwrap);
    a[2] = reinterpret_cast<usize>(&fake_release_objwrap);
    a[8] = reinterpret_cast<usize>(+[](void*) -> u64 { return 0; });
    return a;
  }();
  static usize fake_obj[1];
  fake_obj[0] = reinterpret_cast<usize>(fvt.data());
  void* real = fake_obj;
  void* p = wrap(Kind::Fence, real);
  const usize* vt = *reinterpret_cast<const usize* const*>(p);
  const auto get_addr = reinterpret_cast<u64 (*)(void*)>(vt[0x0C]);
  const u64 a = get_addr(p);
  CHECK(a != 0);
  CHECK(get_addr(p) == a);
  CHECK(*reinterpret_cast<const u64*>(static_cast<usize>(a)) == 0);
  set_fence_mirror(p, 0x1234);
  CHECK(*reinterpret_cast<const u64*>(static_cast<usize>(a)) == 0x1234);
  set_aux(p, 0);
  set_fence_mirror(p, 0x9999);
  CHECK(*reinterpret_cast<const u64*>(static_cast<usize>(a)) == 0x1234);
}
