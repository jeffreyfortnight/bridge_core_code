// R2: log sink + single-region memory predicates, split out of the devwrap
// port (Rust oracle: devwrap.rs emit/log/subst_log/readable/writable).
#include "proxy/devwrap_log.h"

#include "proxy/typed_common.h"

#include <windows.h>

#include <atomic>
#include <cstdio>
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

bool readable(usize addr, usize len) noexcept { return query_ok(addr, len, false); }
bool writable(usize addr, usize len) noexcept { return query_ok(addr, len, true); }
} // namespace proxy::devwrap
