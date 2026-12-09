// R2: C++ port of proxy/crates/rtc-proxy/src/vt_audit.rs.
#include "proxy/vt_audit.h"

#include "proxy/devwrap_log.h"

#include <windows.h>

#include <atomic>
#include <cstdio>
#include <mutex>
#include <string>
#include <tuple>
#include <vector>

namespace proxy::vt_audit {
namespace {

std::atomic<usize> g_on{0};
std::mutex g_reg_mutex;
std::vector<std::tuple<usize, usize, const char*>> g_reg;

bool is_exe(usize p) noexcept {
  if (p == 0) return false;
  MEMORY_BASIC_INFORMATION m{};
  if (VirtualQuery(reinterpret_cast<const void*>(p), &m, sizeof(m)) == 0) return false;
  const u32 prot = m.Protect & 0xFFu;
  return m.State == MEM_COMMIT && (prot == 0x10 || prot == 0x20 || prot == 0x40 || prot == 0x80);
}

std::string fmt_hex(u64 v) {
  char buf[32];
  std::snprintf(buf, sizeof(buf), "0x%llx", static_cast<unsigned long long>(v));
  return buf;
}

} // namespace

void enable() noexcept { g_on.store(1, std::memory_order_relaxed); }
bool is_on() noexcept { return g_on.load(std::memory_order_relaxed) != 0; }

bool is_executable(usize p) noexcept { return is_exe(p); }

usize audit(const char* kind, usize this_, const usize* vt, usize max) noexcept {
  if (!is_on()) return 0;
  usize len = 0;
  for (usize i = 0; i < max; ++i) {
    const usize p = vt[i];
    if (is_exe(p)) {
      len = i + 1;
      continue;
    }
    if (is_on()) {
      devwrap::log("VTAUDIT " + std::string(kind) + " this=" + fmt_hex(this_) +
                   " slot=" + fmt_hex(i) + " target=" + fmt_hex(p) +
                   " NULL_OR_NONEXE (exe_prefix=" + std::to_string(len) + ")");
    }
  }
  return len;
}

usize real_len(void* real, usize cap) noexcept {
  if (real == nullptr) return 0;
  const usize* vt = *reinterpret_cast<const usize* const*>(real);
  if (vt == nullptr) return 0;
  usize n = 0;
  for (usize i = 0; i < cap; ++i) {
    if (is_exe(vt[i])) {
      n = i + 1;
    } else {
      break;
    }
  }
  return n;
}

void register_kind(usize this_, usize real, const char* kind) {
  std::lock_guard<std::mutex> lock(g_reg_mutex);
  g_reg.emplace_back(this_, real, kind);
}

const char* kind_by_real(usize real) noexcept {
  std::lock_guard<std::mutex> lock(g_reg_mutex);
  for (const auto& [t, r, k] : g_reg) {
    (void)t;
    if (r == real) return k;
  }
  return nullptr;
}
} // namespace proxy::vt_audit
