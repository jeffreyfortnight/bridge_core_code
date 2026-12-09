// R2: C++ port of proxy/crates/rtc-proxy/src/typed_xmem_phys.rs.
#include "proxy/typed_xmem_phys.h"

#include "proxy/abi_pages.h"
#include "proxy/diag_veh.h"
#include "proxy/page_ledger.h"
#include "proxy/page_pool.h"
#include "proxy/phys_map.h"
#include "proxy/typed_common.h"

#include <windows.h>

#ifdef ERROR_INVALID_PARAMETER
#undef ERROR_INVALID_PARAMETER
#endif
#ifdef ERROR_NOT_SUPPORTED
#undef ERROR_NOT_SUPPORTED
#endif

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdio>
#include <cstring>
#include <string>
#include <utility>
#include <vector>

#ifdef S_OK
#undef S_OK
#endif
#ifdef E_INVALIDARG
#undef E_INVALIDARG
#endif

namespace proxy::xmem_phys {
namespace {

inline constexpr i32 kSOK = 0;
inline constexpr u32 kErrorInvalidParameter = 87;
constexpr char kReason[] =
    "no PC backend for physical-page semantics; identical to the old stub (FALSE); observe-only. "
    "Whether the image needs a real mapping here: UNKNOWN";

std::string fmt_hex(u64 v) {
  char buf[32];
  std::snprintf(buf, sizeof(buf), "0x%llx", static_cast<unsigned long long>(v));
  return buf;
}
std::string fmt_ptr(const void* p) { return fmt_hex(reinterpret_cast<usize>(p)); }

bool race_flag(std::optional<std::string_view> v) noexcept { return v && *v == "1"; }

bool race_enabled() noexcept {
  static const bool on = [] {
    const auto v = typed::env_get("RTC_DIAG_SCATTER_RACE");
    return race_flag(v ? std::optional<std::string_view>(*v) : std::nullopt);
  }();
  return on;
}
bool mixed_enabled() noexcept {
  static const bool on = [] {
    const auto v = typed::env_get("RTC_XMEM_SCATTER_MIXED");
    return race_flag(v ? std::optional<std::string_view>(*v) : std::nullopt);
  }();
  return on;
}

const std::chrono::steady_clock::time_point& race_base() {
  static const auto base = std::chrono::steady_clock::now();
  return base;
}
u64 race_now_ns() noexcept {
  return static_cast<u64>(
      std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now() - race_base())
          .count());
}

std::atomic<u64> g_race_seq{0};
std::tuple<u64, u32, u64> race_start() noexcept {
  return {g_race_seq.fetch_add(1, std::memory_order_relaxed), GetCurrentThreadId(), race_now_ns()};
}

std::vector<std::tuple<usize, usize, usize>> race_spans(const std::vector<usize>& vas) {
  std::vector<usize> sorted = vas;
  std::sort(sorted.begin(), sorted.end());
  sorted.erase(std::unique(sorted.begin(), sorted.end()), sorted.end());
  std::vector<std::tuple<usize, usize, usize>> out;
  for (const usize va : sorted) {
    if (va > static_cast<usize>(-1) - page_pool::PAGE) continue;
    const usize end = va + page_pool::PAGE;
    if (!out.empty() && va == std::get<1>(out.back())) {
      std::get<1>(out.back()) = end;
      std::get<2>(out.back()) += 1;
      continue;
    }
    out.emplace_back(va, end, 1);
  }
  return out;
}

void race_log_call(const char* op, u64 seq, u32 tid, u64 t0, u64 t1, usize va_min, usize va_max, usize pages,
                   usize spans, const char* kind, bool ok, u32 gle, usize array) {
  char buf[640];
  std::snprintf(buf, sizeof(buf),
                "SCATTER_RACE seq=%llu op=%s tid=%u t0=%llu t1=%llu va_min=%s va_max=%s pages=%llu "
                "spans=%llu kind=%s ok=%s gle=%u array=%s",
                static_cast<unsigned long long>(seq), op, tid, static_cast<unsigned long long>(t0),
                static_cast<unsigned long long>(t1), fmt_hex(va_min).c_str(), fmt_hex(va_max).c_str(),
                static_cast<unsigned long long>(pages), static_cast<unsigned long long>(spans), kind,
                ok ? "true" : "false", gle, fmt_hex(array).c_str());
  typed::trace(buf);
}

void race_log_span(const char* op, u64 seq, u32 tid, u64 t0, u64 t1, usize va_min, usize va_max, usize pages,
                   bool ok) {
  char buf[512];
  std::snprintf(buf, sizeof(buf),
                "SCATTER_SPAN seq=%llu op=%s tid=%u t0=%llu t1=%llu va_min=%s va_max=%s pages=%llu ok=%s",
                static_cast<unsigned long long>(seq), op, tid, static_cast<unsigned long long>(t0),
                static_cast<unsigned long long>(t1), fmt_hex(va_min).c_str(), fmt_hex(va_max).c_str(),
                static_cast<unsigned long long>(pages), ok ? "true" : "false");
  typed::trace(buf);
}

i32 finish(u64 seq, const char* name, const std::string& head, const std::string& detail) {
  const auto [ret, gle] = fail_outcome();
  SetLastError(gle);
  typed::ledger_ret(seq, ret);
  typed::trace(std::string("CALL typed ") + name + " " + head + " | " + detail +
               " | ret=" + std::to_string(ret) + " gle=" + std::to_string(gle) +
               " grade=UNKNOWN reason=\"" + kReason + "\" | caller=" +
               diagveh::backtrace_string(0, 6));
  return ret;
}

u8 kind_code(abi_pages::ArrayKind kind) noexcept {
  switch (kind) {
    case abi_pages::ArrayKind::Null: return 1;
    case abi_pages::ArrayKind::AllZero: return 2;
    case abi_pages::ArrayKind::Mixed: return 3;
    case abi_pages::ArrayKind::Filled: return 4;
  }
  return 0;
}

bool phys_backing_enabled() noexcept {
  const auto v = typed::env_get("RTC_XMEM_PHYS");
  return !(v && *v == "off");
}

} // namespace

std::optional<std::pair<xmem::Region, usize>> find_region(usize va,
                                                          const std::vector<xmem::Region>& regions) {
  for (const xmem::Region& r : regions) {
    if (r.base != 0 && va >= r.base && va - r.base < r.size) return std::pair<xmem::Region, usize>{r, va - r.base};
  }
  return std::nullopt;
}

std::string describe_region(usize va, const std::vector<xmem::Region>& regions) {
  if (const auto found = find_region(va, regions)) {
    return "in_region(base=" + fmt_hex(found->first.base) + " off=" + fmt_hex(found->second) +
           " size=" + fmt_hex(found->first.size) + " xmem[" + xmem::decode_xmem_flags(found->first.xmem_flags) +
           "] orig_type=" + fmt_hex(found->first.orig_type) + ")";
  }
  return "NOT_in_any_recorded_region";
}

std::vector<usize> read_all_words(usize ptr, usize count) {
  if (ptr == 0 || count == 0 || count > (usize{1} << 20)) return {};
  const std::vector<u8> bytes = typed::read_bytes_guarded(ptr, count * sizeof(usize));
  std::vector<usize> out;
  for (usize i = 0; i + sizeof(usize) <= bytes.size(); i += sizeof(usize)) {
    usize v;
    std::memcpy(&v, bytes.data() + i, sizeof(v));
    out.push_back(v);
  }
  return out;
}

std::string preview_words(const std::vector<usize>& words, usize total) {
  std::string joined;
  for (usize i = 0; i < words.size(); ++i) {
    if (i != 0) joined += ",";
    joined += fmt_hex(words[i]);
  }
  const usize more = total > words.size() ? total - words.size() : 0;
  if (more > 0) return "[" + joined + " ... +" + std::to_string(more) + " more]";
  return "[" + joined + "]";
}

std::vector<usize> read_words(usize ptr, usize count, usize max) {
  const usize n = count < max ? count : max;
  const std::vector<u8> bytes = typed::read_bytes_guarded(ptr, n * sizeof(usize));
  std::vector<usize> out;
  for (usize i = 0; i + sizeof(usize) <= bytes.size(); i += sizeof(usize)) {
    usize v;
    std::memcpy(&v, bytes.data() + i, sizeof(v));
    out.push_back(v);
  }
  return out;
}

std::pair<i32, u32> fail_outcome() noexcept { return {0, typed::ERROR_NOT_SUPPORTED}; }

std::vector<std::tuple<usize, usize, usize>> race_spans_for_test(const std::vector<usize>& vas) {
  return race_spans(vas);
}

} // namespace proxy::xmem_phys

extern "C" proxy::xmem_phys::i32 rtc_typed_xmem_map_physical_pages(void* va, proxy::xmem_phys::usize n,
                                                                  const proxy::xmem_phys::usize* page_array) {
  using namespace proxy::xmem_phys;
  proxy::typed::ensure_init();
  const u64 seq = proxy::typed::set_last_call(proxy::typed::CALL_XMEM_MAP_PHYSICAL_PAGES);
  const std::vector<proxy::xmem::Region> regions = proxy::xmem::regions_snapshot();
  const std::vector<usize> preview = read_words(reinterpret_cast<usize>(page_array), n, PREVIEW_MAX);
  const std::string head = "CALL typed XMemMapPhysicalPages a0=" + fmt_hex(reinterpret_cast<usize>(va)) +
                           " a1=" + fmt_hex(n) + " a2=" + fmt_hex(reinterpret_cast<usize>(page_array)) +
                           " | va " + describe_region(reinterpret_cast<usize>(va), regions) +
                           " | pages" + preview_words(preview, n) +
                           " (read " + std::to_string(preview.size()) + "/" + std::to_string(n) + ")";

  const auto batch = proxy::phys_map::BatchLock::take();
  (void)batch;
  u64 rs = 0;
  u32 rtid = 0;
  u64 rt0 = 0;
  if (race_enabled()) std::tie(rs, rtid, rt0) = race_start();
  std::expected<usize, u32> result;
  if (page_array == nullptr) {
    result = proxy::phys_map::unmap(va, n);
  } else {
    const std::vector<usize> full = read_all_words(reinterpret_cast<usize>(page_array), n);
    if (full.size() != n) {
      result = std::unexpected(kErrorInvalidParameter);
    } else {
      result = proxy::phys_map::map_contiguous(va, full.data(), full.size());
    }
  }
  if (rtid != 0) {
    const usize v = reinterpret_cast<usize>(va);
    const usize end = v + n * proxy::page_pool::PAGE;
    const char* op = page_array == nullptr ? "clear" : "map";
    const char* kind = page_array == nullptr ? "Null" : "contiguous";
    const u32 gle = result ? 0u : result.error();
    const u64 t1 = race_now_ns();
    race_log_call(op, rs, rtid, rt0, t1, v, end, n, 1, kind, result.has_value(), gle,
                  reinterpret_cast<usize>(page_array));
    race_log_span(op, rs, rtid, rt0, t1, v, end, n, result.has_value());
  }
  if (result) {
    proxy::typed::ledger_ret(seq, 1);
    proxy::typed::trace(head + " | ret=1 gle=0 grade=MEASURED-MAPPING mapped=" + std::to_string(*result) +
                 " | caller=" + proxy::diagveh::backtrace_string(0, 6));
    return 1;
  }
  SetLastError(result.error());
  proxy::typed::ledger_ret(seq, 0);
  proxy::typed::trace(head + " | ret=0 gle=" + std::to_string(result.error()) +
               " grade=HONEST-FAILURE reason=\"section mapping refused\" | caller=" +
               proxy::diagveh::backtrace_string(0, 6));
  return 0;
}

extern "C" proxy::xmem_phys::i32 rtc_typed_xmem_map_physical_pages_scatter(
    void** va_array, proxy::xmem_phys::usize n, const proxy::xmem_phys::usize* page_array) {
  using namespace proxy::xmem_phys;
  proxy::typed::ensure_init();
  const u64 seq = proxy::typed::set_last_call(proxy::typed::CALL_XMEM_MAP_PHYSICAL_PAGES_SCATTER);
  const std::vector<proxy::xmem::Region> regions = proxy::xmem::regions_snapshot();
  const std::vector<usize> va_preview = read_words(reinterpret_cast<usize>(va_array), n, PREVIEW_MAX);
  const std::vector<usize> page_preview = read_words(reinterpret_cast<usize>(page_array), n, PREVIEW_MAX);
  const std::string first = va_preview.empty() ? "no_va_read" : describe_region(va_preview[0], regions);
  const std::string head = "CALL typed XMemMapPhysicalPagesScatter a0=" +
                           fmt_hex(reinterpret_cast<usize>(va_array)) + " a1=" + fmt_hex(n) +
                           " a2=" + fmt_hex(reinterpret_cast<usize>(page_array)) +
                           " | va_array" + preview_words(va_preview, n) + " first_va " + first +
                           " | pages" + preview_words(page_preview, n);

  const std::vector<usize> vas = read_all_words(reinterpret_cast<usize>(va_array), n);
  const std::vector<usize> pages = read_all_words(reinterpret_cast<usize>(page_array), n);
  const auto batch = proxy::phys_map::BatchLock::take();
  (void)batch;
  u64 rs = 0;
  u32 rtid = 0;
  u64 rt0 = 0;
  if (race_enabled()) std::tie(rs, rtid, rt0) = race_start();
  const auto spans = rtid != 0 ? race_spans(vas) : std::vector<std::tuple<usize, usize, usize>>{};
  const proxy::abi_pages::ArrayKind kind =
      page_array == nullptr ? proxy::abi_pages::ArrayKind::Null : proxy::abi_pages::classify_words(pages.data(), pages.size());
  const bool allow_mixed = mixed_enabled();
  const proxy::phys_map::MapOp plan = proxy::phys_map::plan_scatter_ex(kind, n, allow_mixed);
  usize mapped = 0;
  u32 error = 0;
  std::optional<std::tuple<usize, usize, usize, u32>> failed_at;
  if (vas.size() == n && pages.size() == n) {
    if (plan.kind == proxy::phys_map::MapOpKind::Fail) {
      usize zero = 0;
      for (const usize v : pages)
        if (v == 0) ++zero;
      std::optional<usize> first_nonzero;
      for (usize i = 0; i < pages.size(); ++i) {
        if (pages[i] != 0) {
          first_nonzero = i;
          break;
        }
      }
      proxy::typed::trace(std::string("SCATTERSHAPE kind=") + proxy::abi_pages::array_kind_name(kind) +
                   " pages=" + std::to_string(pages.size()) + " zero=" + std::to_string(zero) +
                   " nonzero=" + std::to_string(pages.size() - zero) + " first_nonzero=" +
                   (first_nonzero ? ("Some(" + std::to_string(*first_nonzero) + ")") : "None"));
      error = plan.gle;
    } else if (plan.kind == proxy::phys_map::MapOpKind::Unmap) {
      for (const usize va : vas) {
        (void)proxy::phys_map::unmap(reinterpret_cast<void*>(va), 1);
        ++mapped;
      }
    } else {
      for (usize i = 0; i < vas.size(); ++i) {
        const usize va = vas[i];
        const usize number = pages[i];
        if (number == 0) {
          (void)proxy::phys_map::unmap(reinterpret_cast<void*>(va), 1);
          ++mapped;
          continue;
        }
        const auto r = proxy::phys_map::map_contiguous(reinterpret_cast<void*>(va), &number, 1);
        if (r) {
          ++mapped;
        } else {
          error = r.error();
          failed_at = std::tuple<usize, usize, usize, u32>{i, va, number, error};
          break;
        }
      }
    }
  } else {
    error = kErrorInvalidParameter;
  }
  if (failed_at) {
    const auto [i, va, number, e] = *failed_at;
    proxy::typed::trace("SCATTERFAIL i=" + std::to_string(i) + "/" + std::to_string(n) + " va=" + fmt_hex(va) +
                 " page=" + fmt_hex(number) + " gle=" + std::to_string(e) +
                 " kind=" + proxy::abi_pages::array_kind_name(kind) + " mapped_before=" + std::to_string(mapped) +
                 " va_region=" + describe_region(va, regions));
    proxy::page_ledger::dump_covering(va, number);
    for (usize j = 0; j < i; ++j) {
      (void)proxy::phys_map::unmap(reinterpret_cast<void*>(vas[j]), 1);
    }
  }
  if (rtid != 0) {
    usize va_min = 0;
    usize va_max = 0;
    if (!spans.empty()) {
      va_min = std::get<0>(spans.front());
      va_max = std::get<1>(spans.back());
    }
    const char* op = plan.kind == proxy::phys_map::MapOpKind::Unmap    ? "clear"
                     : plan.kind == proxy::phys_map::MapOpKind::Map ? "scatter"
                                                             : "scatter_fail";
    const u64 t1 = race_now_ns();
    race_log_call(op, rs, rtid, rt0, t1, va_min, va_max, n, spans.size(),
                  proxy::abi_pages::array_kind_name(kind), error == 0, error, reinterpret_cast<usize>(page_array));
    for (const auto& [start, end, count] : spans) {
      race_log_span(op, rs, rtid, rt0, t1, start, end, count, error == 0);
    }
  }
  proxy::page_ledger::record(proxy::page_ledger::SITE_SCATTER, kind_code(kind), reinterpret_cast<usize>(page_array),
                      pages.size(), pages.data(), pages.size(), error == 0 ? 1 : 0, error);
  if (error == 0) {
    proxy::typed::ledger_ret(seq, 1);
    proxy::typed::trace(head + " | ret=1 gle=0 grade=MEASURED-MAPPING mapped=" + std::to_string(mapped) +
                 " | caller=" + proxy::diagveh::backtrace_string(0, 6));
    return 1;
  }
  SetLastError(error);
  proxy::typed::ledger_ret(seq, 0);
  proxy::typed::trace(head + " | ret=0 gle=" + std::to_string(error) + " grade=HONEST-FAILURE mapped=" +
               std::to_string(mapped) + " | caller=" + proxy::diagveh::backtrace_string(0, 6));
  return 0;
}

extern "C" proxy::xmem_phys::i32 rtc_typed_xmem_allocate_physical_pages(
    proxy::xmem_phys::u64 xmem_flags, proxy::xmem_phys::usize* number_of_pages,
    proxy::xmem_phys::usize* page_array) {
  using namespace proxy::xmem_phys;
  proxy::typed::ensure_init();
  const u64 seq = proxy::typed::set_last_call(proxy::typed::CALL_XMEM_ALLOCATE_PHYSICAL_PAGES);
  std::optional<usize> n_in;
  if (const auto v = read_words(reinterpret_cast<usize>(number_of_pages), 1, 1); !v.empty()) n_in = v[0];

  if (phys_backing_enabled() && n_in) {
    const usize n = *n_in;
    const auto a = proxy::page_pool::allocate(n, page_array);
    if (a) {
      const std::vector<usize> back = read_all_words(reinterpret_cast<usize>(page_array), n);
      bool all_valid = back.size() == n;
      if (all_valid) {
        for (const usize v : back)
          if (!proxy::abi_pages::page_number_ok(v)) all_valid = false;
      }
      proxy::page_ledger::record(proxy::page_ledger::SITE_READBACK, all_valid ? 4 : 3,
                          reinterpret_cast<usize>(page_array), back.size(), back.data(), back.size(),
                          all_valid ? 1 : 0, 0);
      if (!all_valid) {
        usize invalid = 0;
        for (const usize v : back)
          if (!proxy::abi_pages::page_number_ok(v)) ++invalid;
        proxy::typed::trace("PAGENUM alloc readback MISMATCH n=" + std::to_string(n) +
                     " back_len=" + std::to_string(back.size()) +
                     " first=" + fmt_hex(back.empty() ? 0 : back[0]) +
                     " invalid=" + std::to_string(invalid) + " -> contract violation");
      }
      proxy::typed::ledger_ret(seq, 1);
      proxy::typed::trace("CALL typed XMemAllocatePhysicalPages a0=" + fmt_hex(xmem_flags) +
                   " a1=" + fmt_hex(reinterpret_cast<usize>(number_of_pages)) +
                   " a2=" + fmt_hex(reinterpret_cast<usize>(page_array)) + " | xmem[" +
                   proxy::xmem::decode_xmem_flags(xmem_flags) + "] pages=" + std::to_string(a->pages) +
                   " bytes=" + std::to_string(a->bytes) + " first_page=" + fmt_hex(a->first_page) +
                   " | ret=1 grade=MEASURED-BACKING reason=\"real pagefile-backed section; page "
                   "numbers are ours, 16-frame units; mapping via phys_map (P-0021/P-0040)\" | caller=" +
                   proxy::diagveh::backtrace_string(0, 6));
      return 1;
    }
    SetLastError(a.error());
    proxy::typed::ledger_ret(seq, 0);
    proxy::typed::trace("CALL typed XMemAllocatePhysicalPages a0=" + fmt_hex(xmem_flags) + " | xmem[" +
                 proxy::xmem::decode_xmem_flags(xmem_flags) + "] pages=" + std::to_string(n) +
                 " | ret=0 gle=" + std::to_string(a.error()) +
                 " reason=\"section creation failed\" | caller=" + proxy::diagveh::backtrace_string(0, 6));
    return 0;
  }

  const std::string n_txt = n_in ? ("*NumberOfPages(in)=" + fmt_hex(*n_in) + " (unchanged: call fails)")
                                 : "NumberOfPages unreadable";
  return finish(seq, "XMemAllocatePhysicalPages",
                "a0=" + fmt_hex(xmem_flags) + " a1=" + fmt_hex(reinterpret_cast<usize>(number_of_pages)) +
                    " a2=" + fmt_hex(reinterpret_cast<usize>(page_array)),
                "xmem[" + proxy::xmem::decode_xmem_flags(xmem_flags) + "] " + n_txt);
}

extern "C" proxy::xmem_phys::i32 rtc_typed_xmem_transfer_memory(proxy::xmem_phys::u32 transfer_type,
                                                                proxy::xmem_phys::usize transfer_size) {
  using namespace proxy::xmem_phys;
  proxy::typed::ensure_init();
  const u64 seq = proxy::typed::set_last_call(proxy::typed::CALL_XMEM_TRANSFER_MEMORY);
  return finish(seq, "XMemTransferMemory",
                "a0=" + fmt_hex(transfer_type) + " a1=" + fmt_hex(transfer_size),
                "TransferType meaning UNKNOWN (not decoded)");
}
