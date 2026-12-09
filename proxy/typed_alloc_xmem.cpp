// R2: C++ port of proxy/crates/rtc-proxy/src/typed_alloc_xmem.rs
// (XMemVirtualAlloc translation + region registry).
#include "proxy/typed_alloc_xmem.h"

#include <windows.h>

#ifdef ERROR_INVALID_PARAMETER
#undef ERROR_INVALID_PARAMETER
#endif
#ifdef ERROR_NOT_SUPPORTED
#undef ERROR_NOT_SUPPORTED
#endif
#ifdef ERROR_NOT_FOUND
#undef ERROR_NOT_FOUND
#endif

#include <atomic>
#include <cstdio>
#include <mutex>
#include <string>
#include <vector>

#ifdef S_OK
#undef S_OK
#endif

namespace proxy::xmem {
namespace {

constexpr u32 kMemKnown = MEM_COMMIT | MEM_RESERVE | MEM_REPLACE_PLACEHOLDER | MEM_RESERVE_PLACEHOLDER |
                          MEM_RESET | MEM_TOP_DOWN | MEM_WRITE_WATCH | MEM_PHYSICAL | MEM_ROTATE |
                          MEM_RESET_UNDO | MEM_LARGE_PAGES;

bool valid_protect(u32 p) noexcept {
  switch (p) {
    case 0x01:
    case 0x02:
    case 0x04:
    case 0x08:
    case 0x10:
    case 0x20:
    case 0x40:
    case 0x80:
      return true;
    default:
      return false;
  }
}

std::string fmt_hex(u64 v) {
  char buf[32];
  std::snprintf(buf, sizeof(buf), "0x%llx", static_cast<unsigned long long>(v));
  return buf;
}
std::string fmt_hex10(u32 v) {
  char buf[32];
  std::snprintf(buf, sizeof(buf), "0x%08x", v);
  return buf;
}

bool placeholder_at_reserve() noexcept {
  const auto v = proxy::typed::env_get("RTC_MAP_PLACEHOLDER");
  return v && (*v == "1" || *v == "head");
}
bool head_page_enabled() noexcept {
  const auto v = proxy::typed::env_get("RTC_MAP_PLACEHOLDER");
  return v && *v == "head";
}

std::mutex g_regions_mutex;
std::vector<Region> g_regions;
constexpr usize kMaxRegions = 256;

VirtualAlloc2Fn resolve_virtual_alloc2() noexcept {
  static const wchar_t* kDlls[] = {L"kernelbase.dll", L"api-ms-win-core-memory-l1-1-4.dll"};
  for (const wchar_t* dll : kDlls) {
    HMODULE m = GetModuleHandleW(dll);
    if (m != nullptr) {
      if (FARPROC p = GetProcAddress(m, "VirtualAlloc2")) {
        return reinterpret_cast<VirtualAlloc2Fn>(p);
      }
    }
  }
  return nullptr;
}

struct Reject {
  u32 error;
  const char* reason;
};

} // namespace

std::string decode_xmem_flags(u64 f) {
  std::string out;
  const auto push = [&](const char* name) {
    if (!out.empty()) out += "|";
    out += name;
  };
  if (f & XMEM_CPU) push("CPU");
  if (f & XMEM_GRAPHICS) push("GRAPHICS");
  if (f & XMEM_MAPPABLE) push("MAPPABLE");
  if (f & XMEM_TOOL) push("TOOL");
  if (f & XMEM_BANDWIDTH) push("BANDWIDTH");
  const u64 tag = f >> XMEM_TAG_SHIFT;
  if (tag != 0) push(("TAG=" + fmt_hex(tag)).c_str());
  return out.empty() ? std::string("-") : out;
}

Translation translate(usize size, u32 alloc_type, u64 xmem_flags, u32 protect_raw, const proxy::typed::Policy& pol) {
  Translation t;
  t.decision = Decision{false, 0, 0, proxy::typed::ERROR_INVALID_PARAMETER, "unset"};
  t.dropped_prot_bits = protect_raw & ~0xFFu;
  t.undecoded_xmem_bits = xmem_flags & ~XMEM_KNOWN_MASK;
  const auto reject = [&](u32 error, const char* reason) {
    t.decision = Decision{false, 0, 0, error, reason};
    return t;
  };

  if (size == 0) return reject(proxy::typed::ERROR_INVALID_PARAMETER, "Size==0");
  if (alloc_type & ~kMemKnown) {
    return reject(proxy::typed::ERROR_INVALID_PARAMETER, "AllocationType has unknown bits (meaning UNKNOWN)");
  }
  if (alloc_type & (MEM_RESET | MEM_RESET_UNDO | MEM_ROTATE)) {
    return reject(proxy::typed::ERROR_INVALID_PARAMETER,
                  "MEM_RESET/RESET_UNDO/ROTATE not valid for XMemVirtualAlloc (PRECEDENT)");
  }
  if (alloc_type & MEM_REPLACE_PLACEHOLDER) {
    t.notes.push_back("MEM_REPLACE_PLACEHOLDER -> VirtualAlloc2 replace/split placeholder (PRECEDENT)");
  }
  if (alloc_type & MEM_RESERVE_PLACEHOLDER) {
    t.notes.push_back("MEM_RESERVE_PLACEHOLDER -> VirtualAlloc2 reserve placeholder (PRECEDENT)");
  }
  if ((alloc_type & (MEM_COMMIT | MEM_RESERVE)) == 0) {
    return reject(proxy::typed::ERROR_INVALID_PARAMETER, "neither MEM_COMMIT nor MEM_RESERVE");
  }

  u32 protect = protect_raw & 0xFF;
  if (!valid_protect(protect)) {
    return reject(proxy::typed::ERROR_INVALID_PARAMETER, "PageProtection low byte is not a single Win32 PAGE_* value");
  }
  if (t.dropped_prot_bits != 0) {
    t.notes.push_back("PageProtection high bits " + fmt_hex(t.dropped_prot_bits) +
                      " dropped (console-specific, meaning UNKNOWN)");
  }
  t.notes.push_back("xmem[" + decode_xmem_flags(xmem_flags) + "]");
  if (t.undecoded_xmem_bits != 0) {
    t.notes.push_back("XMemFlags undecoded bits " + fmt_hex(t.undecoded_xmem_bits) + " (UNKNOWN)");
  }
  if (pol.xmem_flags == proxy::typed::XmemFlagsMode::Precedent) {
    if ((xmem_flags & (XMEM_CPU | XMEM_GRAPHICS)) == 0) {
      return reject(proxy::typed::ERROR_INVALID_PARAMETER, "precedent: neither XMEM_CPU nor XMEM_GRAPHICS");
    }
    if ((xmem_flags & XMEM_GRAPHICS) && (protect_raw & PAGE_NOCACHE)) {
      return reject(proxy::typed::ERROR_INVALID_PARAMETER, "precedent: PAGE_NOCACHE with XMEM_GRAPHICS");
    }
    if (xmem_flags & XMEM_MAPPABLE) {
      if ((alloc_type & (MEM_COMMIT | MEM_RESERVE)) != MEM_RESERVE) {
        return reject(proxy::typed::ERROR_INVALID_PARAMETER, "precedent: XMEM_MAPPABLE requires reserve-only");
      }
      if ((alloc_type & MEM_LARGE_PAGES) == 0) {
        return reject(proxy::typed::ERROR_INVALID_PARAMETER,
                      "precedent: XMEM_MAPPABLE requires MEM_LARGE_PAGES/64K pages");
      }
    }
    if (xmem_flags & XMEM_TOOL) {
      return reject(proxy::typed::ERROR_NOT_FOUND, "precedent: tools memory is never available on PC");
    }
    if ((alloc_type & MEM_COMMIT) == 0 && (xmem_flags >> XMEM_TAG_SHIFT) != 0) {
      return reject(proxy::typed::ERROR_INVALID_PARAMETER, "precedent: tag on uncommitted region");
    }
    if ((xmem_flags & XMEM_BANDWIDTH) && (alloc_type & (MEM_PHYSICAL | MEM_LARGE_PAGES)) == 0) {
      return reject(proxy::typed::ERROR_INVALID_PARAMETER, "precedent: BANDWIDTH needs 64K/2M pages");
    }
  }
  if (xmem_flags & XMEM_MAPPABLE) {
    t.notes.push_back(
        "MAPPABLE: later XMemMapPhysicalPages* must commit INSIDE this plain reservation (or switch to "
        "placeholders) — UNKNOWN which your alloc_shim does");
  }

  u32 host = alloc_type;
  if ((alloc_type & MEM_64K_PAGES) == MEM_64K_PAGES) {
    if (pol.page64k == proxy::typed::Page64k::Reject) {
      return reject(proxy::typed::ERROR_NOT_SUPPORTED,
                    "MEM_64K_PAGES unsupported on PC VirtualAlloc (policy=reject)");
    }
    host &= ~MEM_64K_PAGES;
    t.dropped_type_bits |= MEM_64K_PAGES;
    t.notes.push_back(
        "MEM_64K_PAGES hint DROPPED (PC VirtualAlloc cannot set page size). HYPOTHESIS: benign for "
        "MEM_RESERVE-only; for MEM_COMMIT the range becomes ordinary 4K-pageable memory");
  } else if (alloc_type & (MEM_PHYSICAL | MEM_LARGE_PAGES)) {
    const u32 bits = alloc_type & (MEM_PHYSICAL | MEM_LARGE_PAGES);
    if (pol.page64k == proxy::typed::Page64k::Reject) {
      return reject(proxy::typed::ERROR_NOT_SUPPORTED, "MEM_PHYSICAL/MEM_LARGE_PAGES unsupported on PC (policy=reject)");
    }
    host &= ~bits;
    t.dropped_type_bits |= bits;
    t.notes.push_back(
        "MEM_PHYSICAL/MEM_LARGE_PAGES hint DROPPED (needs AWE/large-page privilege on PC; reserving "
        "ordinary pages instead). HYPOTHESIS: benign for reservation, losing large-page backing is "
        "visible only through performance/page size.");
  }
  if ((host & (MEM_COMMIT | MEM_RESERVE)) == 0) {
    return reject(proxy::typed::ERROR_INVALID_PARAMETER, "nothing left to allocate after translation");
  }

  if (placeholder_at_reserve() && (xmem_flags & XMEM_MAPPABLE) &&
      (host & (MEM_COMMIT | MEM_RESERVE)) == MEM_RESERVE &&
      (host & (MEM_RESERVE_PLACEHOLDER | MEM_REPLACE_PLACEHOLDER)) == 0) {
    host |= MEM_RESERVE_PLACEHOLDER;
    protect = PAGE_NOACCESS;
    t.notes.push_back(
        "RTC_MAP_PLACEHOLDER: MEM_RESERVE -> MEM_RESERVE_PLACEHOLDER so section views can replace "
        "64 KiB subranges (PRECEDENT)");
  }

  if (const auto v = proxy::typed::env_get("RTC_PROBE_PROT")) {
    if ((host & (MEM_COMMIT | MEM_RESERVE)) == MEM_RESERVE &&
        (host & (MEM_RESERVE_PLACEHOLDER | MEM_REPLACE_PLACEHOLDER)) == 0) {
      std::optional<u32> p;
      if (*v == "ro") p = 0x02;
      if (*v == "noaccess") p = 0x01;
      if (*v == "rwx") p = 0x40;
      if (p) {
        protect = *p;
        t.notes.push_back("RTC_PROBE_PROT=" + *v + ": protection overridden to " + fmt_hex(*p) + " (DIAG)");
      }
    }
  }

  t.decision = Decision{true, host, protect, 0, ""};
  return t;
}

bool placeholder_enabled() noexcept {
  static const bool on = [] {
    const auto v = proxy::typed::env_get("RTC_MAP_PLACEHOLDER");
    return v && (*v == "1" || *v == "head" || *v == "late");
  }();
  return on;
}

bool record_region(const Region& r) {
  if (r.base == 0 || r.size == 0) return false;
  std::lock_guard<std::mutex> lock(g_regions_mutex);
  if (g_regions.size() >= kMaxRegions) return false;
  g_regions.push_back(r);
  return true;
}

std::vector<Region> regions_snapshot() {
  std::lock_guard<std::mutex> lock(g_regions_mutex);
  return g_regions;
}

std::optional<std::pair<usize, usize>> largest_region_containing(usize va,
                                                                const std::vector<Region>& regions) noexcept {
  std::optional<std::pair<usize, usize>> best;
  for (const Region& r : regions) {
    if (r.base != 0 && r.size != 0 && va >= r.base && va - r.base < r.size) {
      if (!best || r.size > best->second) best = std::pair<usize, usize>{r.base, r.size};
    }
  }
  return best;
}

std::optional<std::pair<usize, usize>> enclosing_region(usize va) {
  return largest_region_containing(va, regions_snapshot());
}

std::optional<Region> enclosing_region_record(usize va) {
  std::lock_guard<std::mutex> lock(g_regions_mutex);
  std::optional<Region> best;
  for (const Region& r : g_regions) {
    if (r.base != 0 && r.size != 0 && va >= r.base && va - r.base < r.size) {
      if (!best || r.size > best->size) best = r;
    }
  }
  return best;
}

std::optional<std::pair<u64, u64>> regions_span() {
  std::lock_guard<std::mutex> lock(g_regions_mutex);
  if (g_regions.empty()) return std::nullopt;
  u64 lo = ~0ULL;
  u64 hi = 0;
  for (const Region& r : g_regions) {
    lo = r.base < lo ? r.base : lo;
    const u64 end = static_cast<u64>(r.base) + r.size - 1;
    hi = end > hi ? end : hi;
  }
  return std::pair<u64, u64>{lo, hi};
}

void clear_regions_for_test() {
  std::lock_guard<std::mutex> lock(g_regions_mutex);
  g_regions.clear();
}

VirtualAlloc2Fn virtual_alloc2() noexcept {
  static std::atomic<usize> cached{0};
  usize p = cached.load(std::memory_order_relaxed);
  if (p == 0) {
    p = reinterpret_cast<usize>(resolve_virtual_alloc2());
    cached.store(p, std::memory_order_relaxed);
  }
  return reinterpret_cast<VirtualAlloc2Fn>(p);
}

} // namespace proxy::xmem

extern "C" void* rtc_typed_xmem_virtual_alloc(void* base, proxy::xmem::usize size, proxy::xmem::u32 alloc_type,
                                              proxy::xmem::u64 xmem_flags, proxy::xmem::u32 page_protection) {
  using namespace proxy::xmem;
  const proxy::typed::Policy& pol = proxy::typed::ensure_init();
  proxy::typed::set_last_call(proxy::typed::CALL_XMEM_VIRTUAL_ALLOC);
  const Translation t = translate(size, alloc_type, xmem_flags, page_protection, pol);
  char headbuf[512];
  std::snprintf(headbuf, sizeof(headbuf), "CALL typed XMemVirtualAlloc a0=%s a1=%s a2=%s a3=%s a4=%s",
                fmt_hex(reinterpret_cast<usize>(base)).c_str(), fmt_hex(size).c_str(),
                fmt_hex10(alloc_type).c_str(), fmt_hex(xmem_flags).c_str(), fmt_hex(page_protection).c_str());
  const std::string head = headbuf;
  std::string notes;
  for (usize i = 0; i < t.notes.size(); ++i) {
    if (i != 0) notes += "; ";
    notes += t.notes[i];
  }
  if (!t.decision.call) {
    proxy::typed::trace(head + " | REJECT err=" + std::to_string(t.decision.error) + " reason=\"" +
                 t.decision.reason + "\" undecoded_xmem=" + fmt_hex(t.undecoded_xmem_bits) +
                 " notes=[" + notes + "] | ret=0x0");
    SetLastError(t.decision.error);
    return nullptr;
  }
  const u32 host_type = t.decision.alloc_type;
  const u32 protect = t.decision.protect;
  void* r = nullptr;
  if (host_type & MEM_REPLACE_PLACEHOLDER) {
    if (base == nullptr) {
      SetLastError(proxy::typed::ERROR_INVALID_PARAMETER);
      r = nullptr;
    } else {
      VirtualFree(base, size, MEM_RELEASE | MEM_PRESERVE_PLACEHOLDER);
      if (const auto f = virtual_alloc2()) {
        r = f(reinterpret_cast<void*>(static_cast<std::intptr_t>(-1)), base, size, host_type, protect, nullptr, 0);
      } else {
        SetLastError(proxy::typed::ERROR_NOT_SUPPORTED);
        r = nullptr;
      }
    }
  } else if (host_type & MEM_RESERVE_PLACEHOLDER) {
    if (const auto f = virtual_alloc2()) {
      r = f(reinterpret_cast<void*>(static_cast<std::intptr_t>(-1)), base, size, host_type, protect, nullptr, 0);
    } else {
      SetLastError(proxy::typed::ERROR_NOT_SUPPORTED);
      r = nullptr;
    }
  } else {
    r = VirtualAlloc(base, size, host_type, protect);
  }
  const u32 gle = r == nullptr ? GetLastError() : 0;
  if (r != nullptr && head_page_enabled() && (host_type & MEM_RESERVE_PLACEHOLDER) && size >= 0x1000) {
    const BOOL split = VirtualFree(r, 0x1000, MEM_RELEASE | MEM_PRESERVE_PLACEHOLDER);
    const u32 split_err = split == 0 ? GetLastError() : 0;
    if (const auto f = virtual_alloc2()) {
      void* head_page = f(reinterpret_cast<void*>(static_cast<std::intptr_t>(-1)), r, 0x1000,
                          MEM_RESERVE | MEM_REPLACE_PLACEHOLDER, PAGE_NOACCESS, nullptr, 0);
      const u32 rep_err = head_page == nullptr ? GetLastError() : 0;
      void* committed = head_page == nullptr ? nullptr : VirtualAlloc(r, 0x1000, MEM_COMMIT, PAGE_READWRITE);
      const u32 commit_err = committed == nullptr ? GetLastError() : 0;
      char buf[512];
      std::snprintf(buf, sizeof(buf),
                    "PROBE head page base=%s split=%d split_err=%u replace=%s replace_err=%u commit=%s "
                    "commit_err=%u",
                    fmt_hex(reinterpret_cast<usize>(r)).c_str(), static_cast<int>(split), split_err,
                    fmt_hex(reinterpret_cast<usize>(head_page)).c_str(), rep_err,
                    fmt_hex(reinterpret_cast<usize>(committed)).c_str(), commit_err);
      proxy::typed::trace(buf);
    }
  }
  const bool recorded =
      r != nullptr && record_region(Region{reinterpret_cast<usize>(r), size, xmem_flags, alloc_type, host_type});
  {
    char buf[1024];
    std::snprintf(buf, sizeof(buf),
                  "%s | host_type=%s host_prot=%s dropped_type=%s dropped_prot=%s undecoded_xmem=%s "
                  "notes=[%s] | ret=%s gle=%u recorded=%s",
                  head.c_str(), fmt_hex(host_type).c_str(), fmt_hex(protect).c_str(),
                  fmt_hex(t.dropped_type_bits).c_str(), fmt_hex(t.dropped_prot_bits).c_str(),
                  fmt_hex(t.undecoded_xmem_bits).c_str(), notes.c_str(),
                  fmt_hex(reinterpret_cast<usize>(r)).c_str(), gle, recorded ? "true" : "false");
    proxy::typed::trace(buf);
  }
  return r;
}
