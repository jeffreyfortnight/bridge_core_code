// R2: mirror of the Rust unit tests in phys_map.rs (oracle behavior).
#include "tests/check.h"

#include "proxy/abi_pages.h"
#include "proxy/page_pool.h"
#include "proxy/phys_map.h"
#include "proxy/typed_alloc_xmem.h"

#include <windows.h>

#include <vector>

using namespace proxy::phys_map;
using Run = std::tuple<usize, usize, usize>;

TEST(phys_map_empty_input_has_no_runs) {
  CHECK(group_runs(nullptr, 0).empty());
}

TEST(phys_map_scatter_plan_matches_the_measured_console_forms) {
  CHECK(plan_scatter(proxy::abi_pages::ArrayKind::Null, 4) == (MapOp{MapOpKind::Unmap, 4, 0}));
  CHECK(plan_scatter(proxy::abi_pages::ArrayKind::AllZero, 4136) == (MapOp{MapOpKind::Unmap, 4136, 0}));
  CHECK(plan_scatter(proxy::abi_pages::ArrayKind::Filled, 2) == (MapOp{MapOpKind::Map, 2, 0}));
  CHECK(plan_scatter(proxy::abi_pages::ArrayKind::Mixed, 3).kind == MapOpKind::Fail);
  CHECK(plan_scatter(proxy::abi_pages::ArrayKind::Mixed, 3).gle == 87);
  CHECK(plan_scatter(proxy::abi_pages::ArrayKind::Filled, 0) == (MapOp{MapOpKind::Map, 0, 0}));
}

TEST(phys_map_mixed_scatter_is_opt_in) {
  CHECK(plan_scatter_ex(proxy::abi_pages::ArrayKind::Mixed, 170, false).kind == MapOpKind::Fail);
  CHECK(plan_scatter_ex(proxy::abi_pages::ArrayKind::Mixed, 170, true) == (MapOp{MapOpKind::Map, 170, 0}));
  CHECK(plan_scatter_ex(proxy::abi_pages::ArrayKind::AllZero, 4, true) == (MapOp{MapOpKind::Unmap, 4, 0}));
}

TEST(phys_map_single_page_is_one_run) {
  const std::pair<usize, usize> pages[] = {{7, 3}};
  const auto runs = group_runs(pages, 1);
  CHECK(runs.size() == 1);
  CHECK(runs[0] == Run(0, 7, 1));
}

TEST(phys_map_consecutive_pages_in_one_section_merge) {
  const std::pair<usize, usize> pages[] = {{1, 10}, {1, 11}, {1, 12}};
  const auto runs = group_runs(pages, 3);
  CHECK(runs.size() == 1);
  CHECK(runs[0] == Run(0, 1, 3));
}

TEST(phys_map_a_gap_in_the_section_index_starts_a_new_run) {
  const std::pair<usize, usize> pages[] = {{1, 10}, {1, 11}, {1, 20}, {1, 21}};
  const auto runs = group_runs(pages, 4);
  CHECK(runs.size() == 2);
  CHECK(runs[0] == Run(0, 1, 2));
  CHECK(runs[1] == Run(2, 1, 2));
}

TEST(phys_map_a_different_section_starts_a_new_run) {
  const std::pair<usize, usize> pages[] = {{1, 10}, {2, 11}, {2, 12}};
  const auto runs = group_runs(pages, 3);
  CHECK(runs.size() == 2);
  CHECK(runs[0] == Run(0, 1, 1));
  CHECK(runs[1] == Run(1, 2, 2));
}

TEST(phys_map_serialize_flag_is_opt_in_only) {
  CHECK(BatchLock::serialize_requested("1"));
  CHECK(!BatchLock::serialize_requested("0"));
  CHECK(!BatchLock::serialize_requested("true"));
  CHECK(!BatchLock::serialize_requested(std::nullopt));
}

TEST(phys_map_the_measured_432_page_piece_is_one_run) {
  std::vector<std::pair<usize, usize>> pages;
  for (usize i = 0; i < 432; ++i) pages.emplace_back(3, 100 + i);
  const auto runs = group_runs(pages.data(), pages.size());
  CHECK(runs.size() == 1);
  CHECK(runs[0] == Run(0, 3, 432));
}

TEST(phys_map_page_index_covers_the_whole_mapping) {
  const usize base = 0x10000000;
  CHECK(page_index_in(base, 4, base) == std::optional<usize>(0));
  CHECK(page_index_in(base, 4, base + PAGE) == std::optional<usize>(1));
  CHECK(page_index_in(base, 4, base + 4 * PAGE - 1) == std::optional<usize>(3));
}

TEST(phys_map_page_index_rejects_what_is_outside) {
  const usize base = 0x10000000;
  CHECK(!page_index_in(base, 4, base - 1));
  CHECK(!page_index_in(base, 4, base + 4 * PAGE));
  CHECK(!page_index_in(base, 0, base));
}

TEST(phys_map_page_index_refuses_to_overflow) {
  CHECK(!page_index_in(static_cast<usize>(-1) - PAGE + 1, 4, static_cast<usize>(-1) - 1));
}

TEST(phys_map_a_reserved_section_maps_and_is_writable) {
  usize out[2]{};
  CHECK(proxy::page_pool::allocate(2, out).has_value());
  void* base = VirtualAlloc(nullptr, 2 * PAGE, MEM_RESERVE, PAGE_READWRITE);
  CHECK(base != nullptr);
  if (base == nullptr) return;
  const auto mapped = map_contiguous(base, out, 2);
  CHECK(mapped && *mapped == 2);
  auto* p = static_cast<core::u8*>(base);
  p[0] = 0x5a;
  p[PAGE] = 0xa5;
  CHECK(p[0] == 0x5a);
  CHECK(p[PAGE] == 0xa5);
  CHECK(unmap(base, 2).has_value());
}

TEST(phys_map_placeholder_mapping_requires_the_split) {
  const auto f = proxy::xmem::virtual_alloc2();
  CHECK(f != nullptr);
  if (f == nullptr) return;
  using Map3 = void* (*)(void*, void*, void*, u64, usize, u32, u32, void*, u32);
  HMODULE kb = GetModuleHandleW(L"kernelbase.dll");
  if (kb == nullptr) kb = GetModuleHandleW(L"kernel32.dll");
  Map3 m3 = kb != nullptr ? reinterpret_cast<Map3>(GetProcAddress(kb, "MapViewOfFile3")) : nullptr;
  CHECK(m3 != nullptr);
  if (m3 == nullptr) return;
  const usize ph_size = 2 * PAGE;
  const auto make_ph = [&]() {
    return f(reinterpret_cast<void*>(static_cast<std::intptr_t>(-1)), nullptr, ph_size,
             MEM_RESERVE | MEM_RESERVE_PLACEHOLDER, PAGE_NOACCESS, nullptr, 0);
  };
  HANDLE sec = CreateFileMappingW(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 0,
                                  static_cast<DWORD>(PAGE), nullptr);
  CHECK(sec != nullptr);
  if (sec == nullptr) return;
  void* ph1 = make_ph();
  CHECK(ph1 != nullptr);
  void* without = m3(sec, GetCurrentProcess(), ph1, 0, PAGE, MEM_REPLACE_PLACEHOLDER, PAGE_READWRITE,
                     nullptr, 0);
  const u32 err_without = without == nullptr ? GetLastError() : 0;
  if (without != nullptr) UnmapViewOfFile(without);
  VirtualFree(ph1, 0, MEM_RELEASE);
  void* ph2 = make_ph();
  CHECK(ph2 != nullptr);
  CHECK(VirtualFree(ph2, PAGE, MEM_RELEASE | MEM_PRESERVE_PLACEHOLDER) != 0);
  void* with = m3(sec, GetCurrentProcess(), ph2, 0, PAGE, MEM_REPLACE_PLACEHOLDER, PAGE_READWRITE, nullptr,
                  0);
  const u32 err_with = with == nullptr ? GetLastError() : 0;
  std::printf("M1 probe: without split err=%u, with split err=%u\n", err_without, err_with);
  CHECK(with != nullptr);
  if (with != nullptr) UnmapViewOfFile(with);
  VirtualFree(ph2, 0, MEM_RELEASE);
  CloseHandle(sec);
}
