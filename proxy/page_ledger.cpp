// R2: C++ port of proxy/crates/rtc-proxy/src/page_ledger.rs.
#include "proxy/page_ledger.h"

#include "proxy/typed_common.h"

#include <array>
#include <atomic>
#include <cstdio>
#include <mutex>
#include <optional>

namespace proxy::page_ledger {
namespace {

struct Rec {
  u64 tick = 0;
  u32 tid = 0;
  u8 site = 0;
  u8 kind = 0;
  usize array = 0;
  usize n = 0;
  usize first = 0;
  usize last = 0;
  u32 nonzero = 0;
  u64 crc = 0;
  i32 ret = 0;
  u32 gle = 0;
};

constexpr usize kCap = 512;
std::array<Rec, kCap> g_ring{};
std::atomic<usize> g_head{0};
std::atomic<bool> g_lock{false};
std::atomic<usize> g_tick{0};

struct SpinGuard {
  explicit SpinGuard(bool h = false) : held(h) {}
  bool held = false;
  static std::optional<SpinGuard> take() {
    if (g_lock.exchange(true, std::memory_order_acquire)) return std::nullopt;
    return SpinGuard{true};
  }
  ~SpinGuard() {
    if (held) g_lock.store(false, std::memory_order_release);
  }
  SpinGuard(const SpinGuard&) = delete;
  SpinGuard& operator=(const SpinGuard&) = delete;
  SpinGuard(SpinGuard&& o) noexcept : held(o.held) { o.held = false; }
};

const char* kind_name(u8 kind) noexcept {
  switch (kind) {
    case 1: return "Null";
    case 2: return "AllZero";
    case 3: return "Mixed";
    case 4: return "Filled";
    default: return "-";
  }
}

std::string fmt_hex(u64 v) {
  char buf[32];
  std::snprintf(buf, sizeof(buf), "0x%llx", static_cast<unsigned long long>(v));
  return buf;
}

void emit(const Rec& r) {
  char buf[512];
  std::snprintf(buf, sizeof(buf),
                "PAGELEDGER tick=%llu tid=%u site=%s array=%s n=%llu first=%s last=%s nonzero=%u crc=%s "
                "ret=%d gle=%u kind=%s",
                static_cast<unsigned long long>(r.tick), r.tid, site_name(r.site),
                fmt_hex(r.array).c_str(), static_cast<unsigned long long>(r.n), fmt_hex(r.first).c_str(),
                fmt_hex(r.last).c_str(), r.nonzero, fmt_hex(r.crc).c_str(), r.ret, r.gle,
                kind_name(r.kind));
  proxy::typed::trace(buf);
}

} // namespace

const char* site_name(u8 site) noexcept {
  switch (site) {
    case SITE_ALLOC: return "alloc";
    case SITE_MAP: return "map";
    case SITE_SCATTER: return "scatter";
    case SITE_FREE: return "free";
    case SITE_READBACK: return "readback";
    default: return "?";
  }
}

u64 checksum(const usize* words, usize n) noexcept {
  u64 h = 0xcbf29ce484222325ull;
  for (usize i = 0; i < n; ++i) {
    const u64 w = words[i];
    for (int b = 0; b < 8; ++b) {
      h ^= static_cast<u8>((w >> (8 * b)) & 0xFF);
      h *= 0x100000001b3ull;
    }
  }
  return h;
}

u64 tick() noexcept { return g_tick.fetch_add(1, std::memory_order_relaxed) + 1; }

bool enabled() noexcept {
  static const bool on = [] {
    const auto v = proxy::typed::env_get("RTC_DIAG_PAGE_LEDGER");
    return v && *v == "1";
  }();
  return on;
}

void record(u8 site, u8 kind, usize array, usize n, const usize* words, usize words_len, i32 ret,
            u32 gle) noexcept {
  if (!enabled()) return;
  const auto guard = SpinGuard::take();
  if (!guard) return;
  const usize slot = g_head.fetch_add(1, std::memory_order_relaxed) % kCap;
  u32 nonzero = 0;
  for (usize i = 0; i < words_len; ++i)
    if (words[i] != 0) ++nonzero;
  Rec r;
  r.tick = tick();
  r.tid = proxy::typed::current_tid();
  r.site = site;
  r.kind = kind;
  r.array = array;
  r.n = n;
  r.first = words_len > 0 ? words[0] : 0;
  r.last = words_len > 0 ? words[words_len - 1] : 0;
  r.nonzero = nonzero;
  r.crc = checksum(words, words_len);
  r.ret = ret;
  r.gle = gle;
  g_ring[slot] = r;
}

void dump(const char* reason) {
  const usize head = g_head.load(std::memory_order_relaxed);
  const usize n = head < kCap ? head : kCap;
  proxy::typed::trace(std::string("PAGELEDGER dump reason=") + reason +
                      " records=" + std::to_string(n) + " head=" + std::to_string(head));
  for (usize i = 0; i < n; ++i) {
    const usize slot = head >= kCap ? (head + i) % kCap : i;
    emit(g_ring[slot]);
  }
}

void dump_covering(usize addr, usize value) {
  const usize head = g_head.load(std::memory_order_relaxed);
  const usize n = head < kCap ? head : kCap;
  usize hits = 0;
  for (usize i = 0; i < n; ++i) {
    const usize slot = head >= kCap ? (head + i) % kCap : i;
    const Rec& r = g_ring[slot];
    if (r.array == addr || (value != 0 && (r.first == value || r.last == value))) {
      emit(r);
      ++hits;
    }
  }
  char buf[256];
  std::snprintf(buf, sizeof(buf), "PAGELEDGER covering addr=%s value=%s hits=%llu",
                fmt_hex(addr).c_str(), fmt_hex(value).c_str(), static_cast<unsigned long long>(hits));
  proxy::typed::trace(buf);
}
} // namespace proxy::page_ledger
