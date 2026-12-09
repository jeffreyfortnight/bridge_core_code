// R2: C++ port of proxy/crates/rtc-proxy/src/null_ring.rs.
#include "proxy/null_ring.h"

#include "proxy/devwrap_log.h"

#include <cstdio>
#include <deque>
#include <mutex>
#include <tuple>

namespace proxy::null_ring {
namespace {

std::mutex g_mutex;
std::deque<std::tuple<u32, i32, usize>> g_ring;

std::string fmt_hex(u64 v) {
  char buf[32];
  std::snprintf(buf, sizeof(buf), "0x%llx", static_cast<unsigned long long>(v));
  return buf;
}

} // namespace

void note(u32 slot, i32 hr, usize out) {
  if (hr < 0 || out == 0) {
    std::lock_guard<std::mutex> lock(g_mutex);
    if (g_ring.size() >= 64) g_ring.pop_front();
    g_ring.emplace_back(slot, hr, out);
  }
}

void dump_last(const char* tag) {
  std::lock_guard<std::mutex> lock(g_mutex);
  usize shown = 0;
  for (auto it = g_ring.rbegin(); it != g_ring.rend() && shown < 16; ++it, ++shown) {
    const auto [s, hr, out] = *it;
    devwrap::log(std::string("NULLRING ") + tag + " slot=" + fmt_hex(s) +
                 " hr=" + (hr < 0 ? "-" + fmt_hex(static_cast<u64>(-(hr + 1)) + 1) : fmt_hex(static_cast<u64>(hr))) +
                 " out=" + fmt_hex(out));
  }
}
} // namespace proxy::null_ring
