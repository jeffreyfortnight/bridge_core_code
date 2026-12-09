// R2: log sink + single-region memory predicates, split out of the devwrap
// port (Rust oracle: devwrap.rs emit/log/subst_log/readable/writable).
#include "proxy/devwrap_log.h"

#include "proxy/guid.h"
#include "proxy/typed_common.h"

#include <windows.h>

#include <array>
#include <atomic>
#include <cstdio>
#include <memory>
#include <mutex>
#include <vector>
#include <filesystem>
#include <string>

namespace proxy::devwrap {
namespace {

std::atomic<usize> g_logger{0};

std::string fmt_hex(u64 v) {
  char buf[32];
  std::snprintf(buf, sizeof(buf), "0x%llx", static_cast<unsigned long long>(v));
  return buf;
}

std::optional<std::string> trace_dir() {
  if (const auto v = typed::env_get("RTC_PROXY_TRACE_DIR"); v && !v->empty()) return v;
  const auto local = typed::env_get("LOCALAPPDATA");
  if (!local) return std::nullopt;
  return *local + "\\rtc\\logs";
}

void append_line_file(const std::string& path, std::string_view msg) {
  FILE* f = std::fopen(path.c_str(), "ab");
  if (f == nullptr) return;
  std::fwrite(msg.data(), 1, msg.size(), f);
  std::fwrite("\n", 1, 1, f);
  std::fclose(f);
}

void emit(std::string_view msg) {
  const usize h = g_logger.load(std::memory_order_relaxed);
  if (h != 0) {
    reinterpret_cast<LoggerFn>(h)(std::string(msg).c_str());
  } else if (const auto dir = trace_dir()) {
    std::error_code ec;
    std::filesystem::create_directories(*dir, ec);
    append_line_file(*dir + "\\devwrap-" + BRIDGE_PROXY_MODULE + ".log", msg);
  }
  std::string b = "[devwrap] ";
  b.append(msg);
  b.push_back('\n');
  OutputDebugStringA(b.c_str());
}

bool query_ok(usize addr, usize len, bool need_write) noexcept {
  if (addr == 0 || len == 0) return false;
  if (len > static_cast<usize>(-1) - addr) return false;
  const usize end = addr + len;
  MEMORY_BASIC_INFORMATION mbi{};
  const usize got = VirtualQuery(reinterpret_cast<const void*>(addr), &mbi, sizeof(mbi));
  if (got != sizeof(mbi)) return false;
  if (mbi.State != MEM_COMMIT) return false;
  if ((mbi.Protect & (PAGE_NOACCESS | PAGE_GUARD)) != 0) return false;
  if (need_write && (mbi.Protect & 0xCCu) == 0) return false;
  return end <= reinterpret_cast<usize>(mbi.BaseAddress) + mbi.RegionSize;
}

} // namespace

void set_logger(LoggerFn f) noexcept {
  g_logger.store(reinterpret_cast<usize>(f), std::memory_order_relaxed);
}

void log(std::string_view msg) { emit(msg); }

void diag_line(std::string_view msg) {
  const auto dir = trace_dir();
  if (!dir) return;
  std::error_code ec;
  std::filesystem::create_directories(*dir, ec);
  append_line_file(*dir + "\\substitute.log", msg);
}

// Placeholder until the devwrap port lands (devwrap.cpp defines the real
// body; remove this then — bridge_tests links devwrap_log.cpp only).
core::i32 d3d12_xbox_create_device(void*, const void*, const Guid*, void**) noexcept {
  return static_cast<core::i32>(0x80004001u);
}

bool readable(usize addr, usize len) noexcept { return query_ok(addr, len, false); }
bool writable(usize addr, usize len) noexcept { return query_ok(addr, len, true); }

// ---- J1 pc_ring (port of devwrap.rs pc_ring section) ----
namespace {

constexpr usize kPcRingLen = 1024;
constexpr usize kPcCreateRingLen = 64;
constexpr usize kPcDescBytes = 64;
constexpr usize kPcWords = 6; // encoded slot, a0..a3, t_ms
constexpr usize kObjSlotFlag = 0x80000000u;

struct PcRing {
  std::unique_ptr<std::atomic<usize>[]> words;
  std::atomic<usize> seq{0};
};

using core::u8;

PcRing* make_ring(usize len) {
  auto* r = new PcRing();
  r->words = std::make_unique<std::atomic<usize>[]>(len * kPcWords);
  return r;
}

PcRing& pc_ring() {
  static PcRing* ring = make_ring(kPcRingLen);
  return *ring;
}
PcRing& pc_create_ring() {
  static PcRing* ring = make_ring(kPcCreateRingLen);
  return *ring;
}
std::unique_ptr<std::atomic<u8>[]>& pc_create_desc() {
  static auto* snap = new std::unique_ptr<std::atomic<u8>[]>(std::make_unique<std::atomic<u8>[]>(kPcCreateRingLen * kPcDescBytes));
  return *snap;
}

std::optional<std::pair<usize, usize>> pc_ring_desc_at(usize slot) noexcept {
  switch (slot) {
    case 0x1B:
    case 0x7F: return std::pair<usize, usize>{3, 56};
    case 0x1C: return std::pair<usize, usize>{1, 20};
    case 0x0E: return std::pair<usize, usize>{1, 24};
    case 0x85: return std::pair<usize, usize>{2, 56};
    default: return std::nullopt;
  }
}

std::string pc_ring_label(usize raw) {
  char buf[64];
  if ((raw & kObjSlotFlag) != 0) {
    std::snprintf(buf, sizeof(buf), "OBJ%llu(0x%llx)", static_cast<unsigned long long>((raw >> 16) & 0xFF),
                  static_cast<unsigned long long>(raw & 0xFFFF));
  } else {
    std::snprintf(buf, sizeof(buf), "DEV(0x%llx)", static_cast<unsigned long long>(raw));
  }
  return buf;
}

usize pc_ring_write(PcRing& r, usize len, u32 slot, usize a0, usize a1, usize a2, usize a3) noexcept {
  const usize k = r.seq.fetch_add(1, std::memory_order_relaxed) % len;
  const usize b = k * kPcWords;
  const usize words[kPcWords] = {slot, a0, a1, a2, a3, static_cast<usize>(typed::tick_ms())};
  for (usize i = 0; i < kPcWords; ++i) r.words[b + i].store(words[i], std::memory_order_relaxed);
  return k;
}

bool env_flag1(const char* name) noexcept {
  const auto v = typed::env_get(name);
  if (!v) return false;
  std::string_view s = *v;
  while (!s.empty() && (s.front() == ' ' || s.front() == '\t')) s.remove_prefix(1);
  while (!s.empty() && (s.back() == ' ' || s.back() == '\t')) s.remove_suffix(1);
  return s == "1";
}

} // namespace

bool pc_ring_enabled() noexcept {
  static const bool on = env_flag1("RTC_DIAG_PC_RING");
  return on;
}

u32 pc_ring_obj_slot(u32 kind, u32 slot) noexcept {
  return static_cast<u32>(kObjSlotFlag | (((kind) & 0xFFu) << 16) | (slot & 0xFFFFu));
}

void pc_ring_note(u32 slot, usize a0, usize a1, usize a2, usize a3) noexcept {
  if (!pc_ring_enabled()) return;
  pc_ring_write(pc_ring(), kPcRingLen, slot, a0, a1, a2, a3);
  if (const auto desc_at = pc_ring_desc_at(slot)) {
    const auto [i, len] = *desc_at;
    const usize k = pc_ring_write(pc_create_ring(), kPcCreateRingLen, slot, a0, a1, a2, a3);
    const usize args[4] = {a0, a1, a2, a3};
    const usize p = args[i];
    const bool ok = readable(p, len);
    auto& snap = pc_create_desc();
    const usize base = k * kPcDescBytes;
    for (usize j = 0; j < kPcDescBytes; ++j) {
      const u8 v = (ok && j < len) ? reinterpret_cast<const u8*>(p)[j] : 0;
      snap[base + j].store(v, std::memory_order_relaxed);
    }
  }
}

std::string pc_ring_dump(usize n) {
  PcRing& r = pc_ring();
  const usize total = r.seq.load(std::memory_order_relaxed);
  if (total == 0) {
    return "no calls recorded";
  }
  const usize want = n < kPcRingLen ? n : kPcRingLen;
  const usize start = total > want ? total - want : 0;
  std::string out = "count=" + std::to_string(total) + " last[" + std::to_string(start) + ".." +
                    std::to_string(total) + "]:";
  for (usize k = start; k < total; ++k) {
    const usize b = (k % kPcRingLen) * kPcWords;
    const usize raw = r.words[b].load(std::memory_order_relaxed);
    usize w[4];
    for (usize i = 0; i < 4; ++i) w[i] = r.words[b + 1 + i].load(std::memory_order_relaxed);
    const usize t = r.words[b + 5].load(std::memory_order_relaxed);
    char buf[256];
    std::snprintf(buf, sizeof(buf), " [%s a0=0x%llx a1=0x%llx a2=0x%llx a3=0x%llx t=%llu]",
                  pc_ring_label(raw).c_str(), static_cast<unsigned long long>(w[0]),
                  static_cast<unsigned long long>(w[1]), static_cast<unsigned long long>(w[2]),
                  static_cast<unsigned long long>(w[3]), static_cast<unsigned long long>(t));
    out += buf;
    const usize slot = raw & 0xFFFF;
    if ((raw & kObjSlotFlag) == 0) {
      if (const auto desc_at = pc_ring_desc_at(slot)) {
        const auto [i, len] = *desc_at;
        const usize p = w[i];
        if (readable(p, len)) {
          out += " desc=" + typed::hex(reinterpret_cast<const u8*>(p), len);
        }
      }
    }
  }
  return out;
}

std::string pc_create_ring_dump() {
  PcRing& r = pc_create_ring();
  const usize total = r.seq.load(std::memory_order_relaxed);
  if (total == 0) {
    return "no creates recorded";
  }
  const usize start = total > kPcCreateRingLen ? total - kPcCreateRingLen : 0;
  std::string out = "count=" + std::to_string(total) + " last[" + std::to_string(start) + ".." +
                    std::to_string(total) + "]:";
  for (usize k = start; k < total; ++k) {
    const usize b = (k % kPcCreateRingLen) * kPcWords;
    const usize raw = r.words[b].load(std::memory_order_relaxed);
    const usize slot = raw & 0xFFFF;
    usize w[4];
    for (usize i = 0; i < 4; ++i) w[i] = r.words[b + 1 + i].load(std::memory_order_relaxed);
    const usize t = r.words[b + 5].load(std::memory_order_relaxed);
    char buf[256];
    std::snprintf(buf, sizeof(buf), " [%s a0=0x%llx a1=0x%llx a2=0x%llx a3=0x%llx t=%llu]",
                  pc_ring_label(raw).c_str(), static_cast<unsigned long long>(w[0]),
                  static_cast<unsigned long long>(w[1]), static_cast<unsigned long long>(w[2]),
                  static_cast<unsigned long long>(w[3]), static_cast<unsigned long long>(t));
    out += buf;
    if (const auto desc_at = pc_ring_desc_at(slot)) {
      const usize len = desc_at->second;
      auto& snap = pc_create_desc();
      const usize base = (k % kPcCreateRingLen) * kPcDescBytes;
      std::string bytes;
      bytes.reserve(len * 2);
      for (usize j = 0; j < len; ++j) {
        const u8 v = snap[base + j].load(std::memory_order_relaxed);
        char hb[4];
        std::snprintf(hb, sizeof(hb), "%02x", v);
        bytes += hb;
      }
      out += " desc=" + bytes;
    }
  }
  return out;
}

bool drain_ctx_enabled() noexcept {
  static const bool on = env_flag1("RTC_DIAG_DRAIN_CTX");
  return on;
}
bool fence_trace_enabled() noexcept {
  static const bool on = env_flag1("RTC_DIAG_FENCE_TRACE");
  return on;
}

namespace pso_thread {
namespace {
struct Ent {
  u16 slot = 0;
  u32 hr = 0;
  u64 t_ms = 0;
  u64 out_val = 0;
};
thread_local Ent g_ring[N]{};
thread_local u64 g_idx = 0;
} // namespace

bool enabled() noexcept {
  static const bool on = env_flag1("RTC_DIAG_PSO_THREAD");
  return on;
}

void note(usize slot, i32 hr, u64 out_val) noexcept {
  if (!enabled()) return;
  const u64 k = g_idx;
  g_ring[k % N] = Ent{static_cast<u16>(slot), static_cast<u32>(hr), typed::tick_ms(), out_val};
  g_idx = k + 1;
}

std::string dump_here() {
  const u64 total = g_idx;
  const usize n = total < N ? static_cast<usize>(total) : N;
  if (n == 0) return "(empty)";
  const usize start = static_cast<usize>(total - n) % N;
  std::string out;
  for (usize k = 0; k < n; ++k) {
    const Ent& e = g_ring[(start + k) % N];
    char buf[256];
    std::snprintf(buf, sizeof(buf), " [%llu/%llu] slot=%s hr=%s out=%s t_ms=%llu",
                  static_cast<unsigned long long>(k + 1), static_cast<unsigned long long>(n),
                  fmt_hex(e.slot).c_str(), fmt_hex(e.hr).c_str(), fmt_hex(e.out_val).c_str(),
                  static_cast<unsigned long long>(e.t_ms));
    out += buf;
  }
  return out;
}
} // namespace pso_thread

namespace gpu_ring {
namespace {
struct Ent {
  u8 tag = 0;
  u64 t_ms = 0;
  u32 tid = 0;
  u64 a = 0;
  u64 b = 0;
};
std::mutex g_mutex;
std::array<Ent, N> g_ring{};
std::atomic<usize> g_idx{0};

void push(u8 tag, u64 a, u64 b) noexcept {
  if (!on()) return;
  const u32 tid = typed::current_tid();
  Ent e{tag, typed::tick_ms(), tid, a, b};
  std::unique_lock<std::mutex> lock(g_mutex, std::try_to_lock);
  if (!lock.owns_lock()) return;
  const usize total = g_idx.load(std::memory_order_relaxed);
  if ((tag == 2 || tag == 3 || tag == 5) && total != 0) {
    Ent& last = g_ring[(total - 1) % N];
    if (last.tag == tag && last.tid == tid) {
      last.a = a;
      last.b += 1;
      last.t_ms = e.t_ms;
      return;
    }
  }
  const usize k = g_idx.fetch_add(1, std::memory_order_relaxed) % N;
  g_ring[k] = e;
}
} // namespace

bool on() noexcept {
  static const bool f = [] {
    const auto v = typed::env_get("RTC_DIAG_DEV_WATCH");
    return v && *v == "1";
  }();
  return f;
}

void note_exec(u32 count, usize first_list) noexcept { push(1, count, first_list); }
void note_signal(u64 value) noexcept { push(2, value, 0); }
void note_wait(u64 value) noexcept { push(3, value, 0); }
void note_fallback(usize res, u64 gpu_va) noexcept { push(4, res, gpu_va); }
void note_subst(usize pso, usize) noexcept { push(5, pso, 1); }

std::string dump() {
  std::unique_lock<std::mutex> lock(g_mutex, std::try_to_lock);
  if (!lock.owns_lock()) return "(busy)";
  const usize total = g_idx.load(std::memory_order_relaxed);
  const usize n = total < N ? total : N;
  if (n == 0) return "(empty)";
  const usize start = (total - n) % N;
  std::string out;
  for (usize k = 0; k < n; ++k) {
    const Ent& e = g_ring[(start + k) % N];
    const char* name = e.tag == 1 ? "EXEC" : e.tag == 2 ? "SIG" : e.tag == 3 ? "WAIT" : e.tag == 4 ? "FALLBACK" : e.tag == 5 ? "SUBST" : "?";
    char buf[256];
    std::snprintf(buf, sizeof(buf), " [%s t_ms=%llu tid=%u a=%s b=%s]", name,
                  static_cast<unsigned long long>(e.t_ms), e.tid, fmt_hex(e.a).c_str(), fmt_hex(e.b).c_str());
    out += buf;
  }
  return out;
}
} // namespace gpu_ring

namespace exec_ring {
namespace {
struct E {
  u64 seq = 0;
  u64 t_ms = 0;
  u32 tid = 0;
  u32 count = 0;
  usize first_list = 0;
};
std::mutex g_mutex;
std::array<E, N> g_ring{};
std::atomic<u64> g_seq{0};

void record(u32 count, usize first_list, u64 t_ms, u32 tid) noexcept {
  const u64 seq = g_seq.fetch_add(1, std::memory_order_relaxed);
  E e{seq, t_ms, tid, count, first_list};
  std::unique_lock<std::mutex> lock(g_mutex, std::try_to_lock);
  if (lock.owns_lock()) g_ring[static_cast<usize>(seq) % N] = e;
}
} // namespace

void note(u32 count, usize first_list) noexcept {
  if (!gpu_ring::on()) return;
  record(count, first_list, typed::tick_ms(), typed::current_tid());
}

std::string dump() {
  std::unique_lock<std::mutex> lock(g_mutex, std::try_to_lock);
  if (!lock.owns_lock()) return "(busy)";
  const u64 total = g_seq.load(std::memory_order_relaxed);
  if (total == 0) return "(empty)";
  const u64 n = total < N ? total : N;
  const u64 start = total - n;
  std::string out = "total=" + std::to_string(total);
  for (u64 k = start; k < total; ++k) {
    const E& e = g_ring[static_cast<usize>(k) % N];
    char buf[256];
    std::snprintf(buf, sizeof(buf), " [EXEC#%llu t_ms=%llu tid=%u count=%u list=%s]",
                  static_cast<unsigned long long>(e.seq), static_cast<unsigned long long>(e.t_ms), e.tid,
                  e.count, fmt_hex(e.first_list).c_str());
    out += buf;
  }
  return out;
}
} // namespace exec_ring
} // namespace proxy::devwrap
