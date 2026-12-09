// R2: C++ port of proxy/crates/rtc-proxy/src/phys_map.rs (section-backed
// physical page mapping over placeholder reservations).
#include "proxy/phys_map.h"

#include "proxy/page_pool.h"
#include "proxy/typed_alloc_xmem.h"
#include "proxy/typed_common.h"

#include <windows.h>

#include <atomic>
#include <cstdio>
#include <mutex>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

namespace {

using proxy::phys_map::usize;
using core::u8;
using core::u32;
using core::u64;

constexpr u32 kFileMapAllAccess = 0x000F001F;
constexpr u32 kErrorInvalidParameter = 87;
constexpr u32 kErrorNotSupported = 50;
constexpr u32 kErrorBusy = 170;
constexpr u32 kErrorInvalidAddress = 487;

std::string fmt_hex(proxy::phys_map::usize v) {
  char buf[32];
  std::snprintf(buf, sizeof(buf), "0x%llx", static_cast<unsigned long long>(v));
  return buf;
}

using MapViewOfFile3Fn = void* (*)(void* section, void* process, void* base, u64 offset, usize view_size,
                                   u32 alloc_type, u32 protect, void* params, u32 param_count);

MapViewOfFile3Fn map_view_of_file3() noexcept {
  static std::atomic<usize> cached{0};
  usize p = cached.load(std::memory_order_relaxed);
  if (p != 0) return reinterpret_cast<MapViewOfFile3Fn>(p);
  FARPROC f = nullptr;
  for (const char* dll : {"kernelbase.dll", "kernel32.dll"}) {
    HMODULE m = GetModuleHandleA(dll);
    if (m == nullptr) continue;
    f = GetProcAddress(m, "MapViewOfFile3");
    if (f != nullptr) break;
  }
  if (f == nullptr) return nullptr;
  p = reinterpret_cast<usize>(f);
  cached.store(p, std::memory_order_relaxed);
  return reinterpret_cast<MapViewOfFile3Fn>(p);
}

bool runs_enabled() noexcept {
  const auto v = proxy::typed::env_get("RTC_PHYS_MAP_RUNS");
  return v && *v == "1";
}
bool align_enabled() noexcept {
  const auto v = proxy::typed::env_get("RTC_PHYS_MAP_ALIGN");
  return v && *v == "reservation";
}

std::optional<proxy::phys_map::usize> aligned_first_page(proxy::phys_map::usize va) {
  if (!align_enabled()) return std::nullopt;
  const auto region = proxy::xmem::enclosing_region(va);
  if (!region) return std::nullopt;
  return (va - region->first) / proxy::phys_map::PAGE;
}

std::mutex g_mappings_mutex;
std::vector<std::tuple<proxy::phys_map::usize, proxy::phys_map::usize, proxy::phys_map::usize>> g_mappings;

void record_mapping(proxy::phys_map::usize base, proxy::phys_map::usize first_page, proxy::phys_map::usize count) {
  std::lock_guard<std::mutex> lock(g_mappings_mutex);
  g_mappings.emplace_back(base, first_page, count);
}
void forget_mapping(proxy::phys_map::usize base) {
  std::lock_guard<std::mutex> lock(g_mappings_mutex);
  std::erase_if(g_mappings, [&](const auto& t) { return std::get<0>(t) == base; });
}

std::mutex g_converted_mutex;
std::vector<proxy::phys_map::usize> g_converted;
bool was_converted(proxy::phys_map::usize base) {
  std::lock_guard<std::mutex> lock(g_converted_mutex);
  return std::find(g_converted.begin(), g_converted.end(), base) != g_converted.end();
}
void mark_converted(proxy::phys_map::usize base) {
  std::lock_guard<std::mutex> lock(g_converted_mutex);
  g_converted.push_back(base);
}

std::expected<void, u32> convert_reservation_to_placeholder(proxy::phys_map::usize base,
                                                            proxy::phys_map::usize size) {
  if (base == 0 || size == 0) return std::unexpected(kErrorInvalidParameter);
  {
    std::lock_guard<std::mutex> lock(g_mappings_mutex);
    for (const auto& [b, first, count] : g_mappings) {
      (void)first;
      (void)count;
      if (b >= base && b < base + size) return std::unexpected(kErrorBusy);
    }
  }
  for (const auto& r : proxy::xmem::regions_snapshot()) {
    if (r.base > base && r.base < base + size) return std::unexpected(kErrorBusy);
  }
  if (VirtualFree(reinterpret_cast<void*>(base), 0, MEM_RELEASE) == 0) {
    return std::unexpected(GetLastError());
  }
  const auto f = proxy::xmem::virtual_alloc2();
  if (f == nullptr) return std::unexpected(kErrorNotSupported);
  void* p = f(reinterpret_cast<void*>(static_cast<std::intptr_t>(-1)), reinterpret_cast<void*>(base), size,
              MEM_RESERVE | MEM_RESERVE_PLACEHOLDER, PAGE_NOACCESS, nullptr, 0);
  if (p == nullptr) return std::unexpected(GetLastError());
  if (reinterpret_cast<proxy::phys_map::usize>(p) != base) {
    VirtualFree(p, 0, MEM_RELEASE);
    return std::unexpected(kErrorInvalidAddress);
  }
  return {};
}

std::tuple<u32, u32, proxy::phys_map::usize> query_state_full(proxy::phys_map::usize addr) noexcept {
  MEMORY_BASIC_INFORMATION m{};
  if (VirtualQuery(reinterpret_cast<const void*>(addr), &m, sizeof(m)) == 0) return {0, 0, 0};
  return {m.State, m.Type, m.RegionSize};
}
std::pair<u32, u32> query_state(proxy::phys_map::usize addr) noexcept {
  const auto [s, t, _] = query_state_full(addr);
  return {s, t};
}

std::expected<void, u32> ensure_placeholder_page(proxy::phys_map::usize target) {
  const auto [state, ty, size] = query_state_full(target);
  (void)ty;
  if (state == MEM_COMMIT) {
    if (UnmapViewOfFile(reinterpret_cast<void*>(target)) == 0) return std::unexpected(GetLastError());
  } else if (state == MEM_RESERVE) {
    if (size != proxy::phys_map::PAGE) return std::unexpected(kErrorInvalidAddress);
    if (VirtualFree(reinterpret_cast<void*>(target), 0, MEM_RELEASE) == 0)
      return std::unexpected(GetLastError());
  } else if (state != MEM_FREE) {
    return std::unexpected(kErrorInvalidAddress);
  }
  const auto f = proxy::xmem::virtual_alloc2();
  if (f == nullptr) return std::unexpected(kErrorNotSupported);
  void* p = f(reinterpret_cast<void*>(static_cast<std::intptr_t>(-1)), reinterpret_cast<void*>(target),
              proxy::phys_map::PAGE, MEM_RESERVE | MEM_RESERVE_PLACEHOLDER, PAGE_NOACCESS, nullptr, 0);
  if (p == nullptr) return std::unexpected(GetLastError());
  if (reinterpret_cast<proxy::phys_map::usize>(p) != target) {
    VirtualFree(p, 0, MEM_RELEASE);
    return std::unexpected(kErrorInvalidAddress);
  }
  return {};
}

std::expected<void, u32> release_one(proxy::phys_map::usize view) {
  using namespace proxy::phys_map;
  if (proxy::xmem::placeholder_enabled()) {
    if (VirtualFree(reinterpret_cast<void*>(view), PAGE, MEM_RELEASE | MEM_PRESERVE_PLACEHOLDER) != 0) {
      return {};
    }
    const u32 first_err = GetLastError();
    if (UnmapViewOfFile(reinterpret_cast<void*>(view)) != 0) return {};
    const u32 second = GetLastError();
    return std::unexpected(second != 0 ? second : first_err);
  }
  if (UnmapViewOfFile(reinterpret_cast<void*>(view)) != 0) return {};
  return std::unexpected(GetLastError());
}

std::mutex g_batch_mutex;

} // namespace

namespace proxy::phys_map {

bool BatchLock::serialize_requested(std::optional<std::string_view> value) noexcept {
  return value && *value == "1";
}

BatchLock::Guard::~Guard() {
  if (held) g_batch_mutex.unlock();
}

std::optional<BatchLock::Guard> BatchLock::take() {
  static const bool on = [] {
    const auto v = typed::env_get("RTC_XMEM_SCATTER_LOCK");
    return serialize_requested(v ? std::optional<std::string_view>(*v) : std::nullopt);
  }();
  if (!on) return std::nullopt;
  g_batch_mutex.lock();
  return Guard{true};
}

std::optional<usize> page_index_in(usize base, usize count, usize va) noexcept {
  if (count == 0) return std::nullopt;
  if (count > static_cast<usize>(-1) / PAGE) return std::nullopt;
  const usize end = base + count * PAGE;
  if (end < base) return std::nullopt;
  if (va < base || va >= end) return std::nullopt;
  return (va - base) / PAGE;
}

std::optional<std::pair<usize, usize>> section_for_va(usize va) {
  std::lock_guard<std::mutex> lock(g_mappings_mutex);
  for (const auto& [base, first, count] : g_mappings) {
    const auto i = page_index_in(base, count, va);
    if (!i) continue;
    const auto resolved = page_pool::lookup(first + *i);
    if (!resolved) continue;
    const usize offset = resolved->second * PAGE + (va - base) % PAGE;
    return std::pair<usize, usize>{resolved->first, offset};
  }
  return std::nullopt;
}

std::vector<std::tuple<usize, usize, usize>> group_runs(const std::pair<usize, usize>* resolved, usize n) {
  std::vector<std::tuple<usize, usize, usize>> out;
  usize i = 0;
  while (i < n) {
    const auto [section, index] = resolved[i];
    usize count = 1;
    while (i + count < n) {
      const auto [next_section, next_index] = resolved[i + count];
      if (next_section != section || next_index != index + count) break;
      ++count;
    }
    out.emplace_back(i, section, count);
    i += count;
  }
  return out;
}

MapOp plan_scatter(abi_pages::ArrayKind kind, usize pages) noexcept {
  switch (kind) {
    case abi_pages::ArrayKind::Null:
    case abi_pages::ArrayKind::AllZero:
      return MapOp{MapOpKind::Unmap, pages, 0};
    case abi_pages::ArrayKind::Filled:
      return MapOp{MapOpKind::Map, pages, 0};
    case abi_pages::ArrayKind::Mixed:
      return MapOp{MapOpKind::Fail, pages, kErrorInvalidParameter};
  }
  return MapOp{MapOpKind::Fail, pages, kErrorInvalidParameter};
}

MapOp plan_scatter_ex(abi_pages::ArrayKind kind, usize pages, bool allow_mixed) noexcept {
  if (allow_mixed && kind == abi_pages::ArrayKind::Mixed) return MapOp{MapOpKind::Map, pages, 0};
  return plan_scatter(kind, pages);
}

std::expected<usize, u32> map_contiguous(void* base, const usize* pages, usize n) {
  if (base == nullptr) return std::unexpected(kErrorInvalidParameter);
  if (n == 0) return usize{0};
  const auto first = aligned_first_page(reinterpret_cast<usize>(base));
  std::vector<std::pair<usize, usize>> resolved;
  resolved.reserve(n);
  for (usize i = 0; i < n; ++i) {
    std::optional<usize> desired;
    if (first) {
      if (*first > static_cast<usize>(-1) - i) {
        desired = std::nullopt;
      } else {
        desired = *first + i;
      }
    }
    const auto r = page_pool::bind(pages[i], desired);
    if (!r) {
      char buf[256];
      std::snprintf(buf, sizeof(buf), "PHYS bind fail i=%llu number=%s va=%s desired=%s",
                    static_cast<unsigned long long>(i), fmt_hex(pages[i]).c_str(),
                    fmt_hex(reinterpret_cast<usize>(base)).c_str(),
                    desired ? fmt_hex(*desired).c_str() : "None");
      typed::trace(buf);
      return std::unexpected(kErrorInvalidParameter);
    }
    resolved.push_back(*r);
  }

  if (xmem::placeholder_enabled()) {
    if (const auto rec = xmem::enclosing_region_record(reinterpret_cast<usize>(base))) {
      if ((rec->host_type & MEM_RESERVE_PLACEHOLDER) == 0 && !was_converted(rec->base)) {
        if (const auto conv = convert_reservation_to_placeholder(rec->base, rec->size); !conv) {
          char buf[256];
          std::snprintf(buf, sizeof(buf), "PHYS convert fail base=%s size=%s host_type=%s gle=%u va=%s",
                        fmt_hex(rec->base).c_str(), fmt_hex(rec->size).c_str(), fmt_hex(rec->host_type).c_str(),
                        conv.error(), fmt_hex(reinterpret_cast<usize>(base)).c_str());
          typed::trace(buf);
          return std::unexpected(conv.error());
        }
        mark_converted(rec->base);
        typed::trace("PHYS convert base=" + fmt_hex(rec->base) + " size=" + fmt_hex(rec->size) +
                     " -> placeholder");
      }
    }
    const auto f = map_view_of_file3();
    if (f == nullptr) return std::unexpected(kErrorNotSupported);
    void* process = GetCurrentProcess();
    if (runs_enabled()) {
      for (const auto& [first_idx, section, count] : group_runs(resolved.data(), resolved.size())) {
        const usize index = resolved[first_idx].second;
        void* target = static_cast<u8*>(base) + first_idx * PAGE;
        const usize bytes = count * PAGE;
        VirtualFree(target, bytes, MEM_RELEASE | MEM_PRESERVE_PLACEHOLDER);
        void* view = f(reinterpret_cast<void*>(section), process, target,
                       static_cast<u64>(index * PAGE), bytes, MEM_REPLACE_PLACEHOLDER, PAGE_READWRITE, nullptr,
                       0);
        if (view == nullptr) return std::unexpected(GetLastError());
      }
    } else {
      for (usize i = 0; i < resolved.size(); ++i) {
        const auto [section, index] = resolved[i];
        void* target = static_cast<u8*>(base) + i * PAGE;
        BOOL split = VirtualFree(target, PAGE, MEM_RELEASE | MEM_PRESERVE_PLACEHOLDER);
        if (split == 0) {
          if (const auto rebuilt = ensure_placeholder_page(reinterpret_cast<usize>(target)); rebuilt) {
            split = 1;
          } else {
            const auto [st, ty] = query_state(reinterpret_cast<usize>(target));
            char buf[256];
            std::snprintf(buf, sizeof(buf), "PHYS placeholder fail i=%llu va=%s gle=%u vq_state=%s vq_type=%s",
                          static_cast<unsigned long long>(i), fmt_hex(reinterpret_cast<usize>(target)).c_str(),
                          rebuilt.error(), fmt_hex(st).c_str(), fmt_hex(ty).c_str());
            typed::trace(buf);
            return std::unexpected(rebuilt.error());
          }
        }
        void* view = f(reinterpret_cast<void*>(section), process, target,
                       static_cast<u64>(index * PAGE), PAGE, MEM_REPLACE_PLACEHOLDER, PAGE_READWRITE,
                       nullptr, 0);
        if (view == nullptr) {
          const u32 err = GetLastError();
          const auto [st, ty] = query_state(reinterpret_cast<usize>(target));
          char buf[320];
          std::snprintf(buf, sizeof(buf),
                        "PHYS map3 fail i=%llu va=%s off=%s split=%d gle=%u vq_state=%s vq_type=%s",
                        static_cast<unsigned long long>(i), fmt_hex(reinterpret_cast<usize>(target)).c_str(),
                        fmt_hex(index * PAGE).c_str(), static_cast<int>(split), err, fmt_hex(st).c_str(),
                        fmt_hex(ty).c_str());
          typed::trace(buf);
          return std::unexpected(err);
        }
      }
    }
    record_mapping(reinterpret_cast<usize>(base), pages[0], n);
    return n;
  }

  VirtualFree(base, 0, MEM_RELEASE);
  if (runs_enabled()) {
    for (const auto& [first_idx, section, count] : group_runs(resolved.data(), resolved.size())) {
      const usize index = resolved[first_idx].second;
      void* target = static_cast<u8*>(base) + first_idx * PAGE;
      void* view = MapViewOfFileEx(reinterpret_cast<void*>(section), kFileMapAllAccess, 0,
                                   static_cast<DWORD>(index * PAGE), count * PAGE, target);
      if (view == nullptr) return std::unexpected(GetLastError());
    }
    record_mapping(reinterpret_cast<usize>(base), pages[0], n);
    return n;
  }
  for (usize i = 0; i < resolved.size(); ++i) {
    const auto [section, index] = resolved[i];
    void* target = static_cast<u8*>(base) + i * PAGE;
    void* view = MapViewOfFileEx(reinterpret_cast<void*>(section), kFileMapAllAccess, 0,
                                 static_cast<DWORD>(index * PAGE), PAGE, target);
    if (view == nullptr) return std::unexpected(GetLastError());
  }
  record_mapping(reinterpret_cast<usize>(base), pages[0], n);
  return n;
}

std::expected<usize, u32> unmap(void* base, usize pages) {
  if (base == nullptr) return std::unexpected(kErrorInvalidParameter);
  forget_mapping(reinterpret_cast<usize>(base));
  const usize n = pages > 0 ? pages : 1;
  if (runs_enabled()) {
    const usize total = n * PAGE;
    usize offset = 0;
    while (offset < total) {
      void* view = static_cast<u8*>(base) + offset;
      MEMORY_BASIC_INFORMATION mbi{};
      const usize got = VirtualQuery(view, &mbi, sizeof(mbi));
      if (got == 0 || mbi.State != MEM_COMMIT || mbi.RegionSize == 0) {
        return std::unexpected(GetLastError());
      }
      if (const auto rr = release_one(reinterpret_cast<usize>(view)); !rr) return std::unexpected(rr.error());
      offset += mbi.RegionSize;
    }
    return n;
  }
  for (usize i = 0; i < n; ++i) {
    if (const auto rr = release_one(reinterpret_cast<usize>(static_cast<u8*>(base) + i * PAGE)); !rr)
      return std::unexpected(rr.error());
  }
  return n;
}

} // namespace proxy::phys_map

extern "C" proxy::phys_map::i32 rtc_xmem_section_for_va(proxy::phys_map::usize va,
                                                        proxy::phys_map::usize* out_section,
                                                        proxy::phys_map::usize* out_offset) {
  if (out_section == nullptr || out_offset == nullptr) return -1;
  if (const auto r = proxy::phys_map::section_for_va(va)) {
    *out_section = r->first;
    *out_offset = r->second;
    return 1;
  }
  return 0;
}
