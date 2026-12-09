// R2: C++ port of proxy/crates/rtc-proxy/src/page_pool.rs.
#include "proxy/page_pool.h"

#include "proxy/abi_pages.h"
#include "proxy/typed_common.h"

#include <windows.h>

#include <cstdio>
#include <map>
#include <mutex>
#include <string>
#include <vector>

namespace proxy::page_pool {
namespace {

constexpr usize kMaxPageNumber = 1u << 24;
constexpr u32 kErrorInvalidParameter = 87;
constexpr u32 kSecReserve = 0x04000000u;

std::string fmt_hex(u64 v) {
  char buf[32];
  std::snprintf(buf, sizeof(buf), "0x%llx", static_cast<unsigned long long>(v));
  return buf;
}
std::string fmt_ptr(const void* p) { return fmt_hex(reinterpret_cast<usize>(p)); }

bool writable_range(usize addr, usize len) noexcept {
  if (addr == 0 || len == 0) return false;
  usize got = 0;
  usize cur = addr;
  while (got < len) {
    MEMORY_BASIC_INFORMATION m{};
    if (VirtualQuery(reinterpret_cast<const void*>(cur), &m, sizeof(m)) == 0) return false;
    const bool ok = m.State == MEM_COMMIT && (m.Protect & 0xCCu) != 0 && (m.Protect & 0x101u) == 0;
    if (!ok) return false;
    const usize end = reinterpret_cast<usize>(m.BaseAddress) + m.RegionSize;
    if (end <= cur) return false;
    const usize take = (len - got) < (end - cur) ? (len - got) : (end - cur);
    got += take;
    cur += take;
  }
  return true;
}

u64 free_commit() noexcept {
  MEMORYSTATUSEX m{};
  m.dwLength = sizeof(m);
  return GlobalMemoryStatusEx(&m) != 0 ? m.ullAvailPageFile : 0;
}

bool pool_commit_demand() noexcept {
  static const bool demand = [] {
    const auto v = proxy::typed::env_get("RTC_POOL_COMMIT");
    return v && *v == "demand";
  }();
  return demand;
}

struct Section {
  usize handle = 0;
  usize pages = 0;
  std::vector<u8> used;
};

struct Pool {
  std::vector<usize> allocations;
  std::vector<std::optional<Section>> sections;
  std::map<usize, std::tuple<usize, usize, bool>> table; // number -> (alloc, index, bound)
  usize next_page = FRAMES;
};

std::mutex g_mutex;
Pool g_pool;
abi_pages::Census g_census;

std::expected<usize, u32> ensure_section(Pool& pool, usize alloc) {
  if (alloc < pool.sections.size() && pool.sections[alloc]) return pool.sections[alloc]->handle;
  if (alloc >= pool.allocations.size()) return std::unexpected(kErrorInvalidParameter);
  const usize pages = pool.allocations[alloc];
  if (pages > (static_cast<usize>(-1) / PAGE)) return std::unexpected(kErrorInvalidParameter);
  const usize bytes = pages * PAGE;
  const u64 free_before = free_commit();
  const bool demand = pool_commit_demand();
  const u32 protect = PAGE_READWRITE | (demand ? kSecReserve : 0u);
  HANDLE handle = CreateFileMappingW(INVALID_HANDLE_VALUE, nullptr, protect,
                                     static_cast<DWORD>(bytes >> 32), static_cast<DWORD>(bytes & 0xFFFFFFFFu),
                                     nullptr);
  if (handle == nullptr) {
    const u32 err = GetLastError();
    proxy::typed::trace("page_pool section alloc=" + std::to_string(alloc) +
                        " pages=" + std::to_string(pages) + " bytes=" + fmt_hex(bytes) +
                        " mode=" + (demand ? "demand" : "whole") +
                        " free_commit=" + fmt_hex(free_before) + " -> err=" + std::to_string(err));
    return std::unexpected(err);
  }
  proxy::typed::trace("page_pool section alloc=" + std::to_string(alloc) +
                      " pages=" + std::to_string(pages) + " bytes=" + fmt_hex(bytes) +
                      " mode=" + (demand ? "demand" : "whole") + " free_commit=" + fmt_hex(free_before) +
                      " free_after=" + fmt_hex(free_commit()) + " -> ok");
  Section sec;
  sec.handle = reinterpret_cast<usize>(handle);
  sec.pages = pages;
  sec.used.assign(pages, 0);
  pool.sections[alloc] = std::move(sec);
  return reinterpret_cast<usize>(handle);
}

} // namespace

std::expected<Allocated, u32> allocate(usize pages, usize* out) {
  if (pages == 0 || out == nullptr) return std::unexpected(kErrorInvalidParameter);
  if (pages > static_cast<usize>(-1) / PAGE) return std::unexpected(kErrorInvalidParameter);
  const usize bytes = pages * PAGE;
  if (pages > static_cast<usize>(-1) / sizeof(usize)) return std::unexpected(kErrorInvalidParameter);
  const usize need = pages * sizeof(usize);
  if (!writable_range(reinterpret_cast<usize>(out), need)) {
    proxy::typed::trace("page_pool reserve pages=" + std::to_string(pages) + " out=" + fmt_ptr(out) +
                        " -> ERROR_INVALID_PARAMETER (destination not writable for " +
                        std::to_string(need) + " bytes)");
    return std::unexpected(kErrorInvalidParameter);
  }
  std::lock_guard<std::mutex> lock(g_mutex);
  Pool& pool = g_pool;
  const usize first = pool.next_page;
  const usize span = pages * FRAMES;
  if (first + span > kMaxPageNumber) {
    proxy::typed::trace("page_pool reserve pages=" + std::to_string(pages) + " first=" + fmt_hex(first) +
                        " -> ERROR_INVALID_PARAMETER (page table bound " + fmt_hex(kMaxPageNumber) + ")");
    return std::unexpected(kErrorInvalidParameter);
  }
  const usize index = pool.allocations.size();
  pool.allocations.push_back(pages);
  pool.sections.push_back(std::nullopt);
  for (usize i = 0; i < pages; ++i) {
    const usize number = first + i * FRAMES;
    pool.table[number] = {index, i, false};
    out[i] = number;
  }
  pool.next_page = first + span + FRAMES;
  {
    std::string census_line;
    bool report = false;
    for (usize i = 0; i < pages; ++i) g_census.note(first + i * FRAMES);
    if (g_census.issued_total < 64 || g_census.issued_total % 4096 < pages) {
      census_line = g_census.line();
      report = true;
    }
    if (report) proxy::typed::trace(census_line);
  }
  proxy::typed::trace("page_pool reserve pages=" + std::to_string(pages) + " bytes=" + fmt_hex(bytes) +
                      " first=" + fmt_hex(first) + " free_commit=" + fmt_hex(free_commit()) +
                      " -> ok (section deferred)");
  return Allocated{first, pages, bytes};
}

std::optional<std::pair<usize, usize>> lookup(usize number) {
  std::lock_guard<std::mutex> lock(g_mutex);
  const auto it = g_pool.table.find(number);
  if (it == g_pool.table.end()) return std::nullopt;
  const auto [alloc, index, bound] = it->second;
  if (!bound) return std::nullopt;
  const auto handle = ensure_section(g_pool, alloc);
  if (!handle) return std::nullopt;
  return std::pair<usize, usize>{*handle, index};
}

std::optional<std::pair<usize, usize>> bind(usize number, std::optional<usize> desired) {
  std::lock_guard<std::mutex> lock(g_mutex);
  const auto it = g_pool.table.find(number);
  if (it == g_pool.table.end()) return std::nullopt;
  const auto [alloc, home, bound] = it->second;
  if (bound) {
    if (alloc >= g_pool.sections.size() || !g_pool.sections[alloc]) return std::nullopt;
    return std::pair<usize, usize>{g_pool.sections[alloc]->handle, home};
  }
  const auto handle = ensure_section(g_pool, alloc);
  if (!handle) return std::nullopt;
  Section& sec = *g_pool.sections[alloc];
  const auto index = choose_index(sec.pages, sec.used.data(), sec.used.size(), home, desired);
  if (!index) return std::nullopt;
  sec.used[*index] = 1;
  it->second = {alloc, *index, true};
  return std::pair<usize, usize>{*handle, *index};
}

std::optional<usize> choose_index(usize pages, const u8* used, usize used_len, usize home,
                                  std::optional<usize> desired) noexcept {
  const auto is_free = [&](usize i) { return i < pages && i < used_len && used[i] == 0; };
  if (desired && is_free(*desired)) return desired;
  if (is_free(home)) return home;
  for (usize i = 0; i < pages; ++i)
    if (is_free(i)) return i;
  return std::nullopt;
}

std::tuple<usize, usize, usize> stats() {
  std::lock_guard<std::mutex> lock(g_mutex);
  usize created = 0;
  usize bytes = 0;
  for (const auto& sec : g_pool.sections) {
    if (sec) {
      ++created;
      bytes += sec->pages * PAGE;
    }
  }
  return {created, g_pool.table.size(), bytes};
}
} // namespace proxy::page_pool
