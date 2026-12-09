// R2: log sink + single-region memory predicates, split out of the devwrap
// port (Rust oracle: devwrap.rs emit/log/subst_log/readable/writable).
#include "proxy/devwrap_log.h"

#include "proxy/guid.h"
#include "proxy/typed_common.h"

#include <windows.h>

#include <atomic>
#include <cstdio>
#include <memory>
#include <vector>
#include <filesystem>
#include <string>

namespace proxy::devwrap {
namespace {

std::atomic<usize> g_logger{0};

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
} // namespace proxy::devwrap
