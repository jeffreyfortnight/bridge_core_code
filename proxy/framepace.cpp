// R2: C++ port of proxy/crates/rtc-proxy/src/framepace.rs.
#include "proxy/framepace.h"

#include "proxy/devwrap_log.h"
#include "proxy/typed_common.h"

#include <atomic>
#include <cstdio>
#include <mutex>
#include <thread>

namespace proxy::framepace {
namespace {

inline constexpr i32 kSOK = 0;
inline constexpr i32 kSFalse = 1;
inline constexpr i32 kENotImpl = static_cast<i32>(0x80004001u);
inline constexpr u32 kTokenOnTimeout = 2;

std::string fmt_hex(u64 v) {
  char buf[32];
  std::snprintf(buf, sizeof(buf), "0x%llx", static_cast<unsigned long long>(v));
  return buf;
}

std::string hz_text(u32 length_us) {
  if (length_us == 0) return "n/a Hz";
  char buf[64];
  std::snprintf(buf, sizeof(buf), "%.2f Hz", 1000000.0 / static_cast<double>(length_us));
  return buf;
}

const char* event_name(u32 t) noexcept {
  switch (t) {
    case EVENT_ORIGIN: return "ORIGIN";
    case EVENT_DISPLAY_VBLANK: return "DISPLAY_VBLANK";
    case EVENT_DISPLAY_FLIP: return "DISPLAY_FLIP";
    default: return "UNKNOWN";
  }
}

} // namespace

struct GlobalState {
  State st;
};
std::mutex g_mutex;
GlobalState g_global;

template <typename F>
auto with_state(F&& f) -> decltype(f(g_global.st)) {
  std::lock_guard<std::mutex> lock(g_mutex);
  return f(g_global.st);
}

Level level_parse(std::optional<std::string_view> value) noexcept {
  if (!value) return Level::Off;
  std::string_view s = *value;
  while (!s.empty() && (s.front() == ' ' || s.front() == '\t')) s.remove_prefix(1);
  while (!s.empty() && (s.back() == ' ' || s.back() == '\t')) s.remove_suffix(1);
  if (s == "1") return Level::Intervals;
  if (s == "2") return Level::IntervalsAndWaitTrace;
  return Level::Off;
}

Level level() noexcept {
  static const Level lvl = [] {
    const auto v = typed::env_get("RTC_FRAMEPACE_X");
    return level_parse(v ? std::optional<std::string_view>(*v) : std::nullopt);
  }();
  return lvl;
}

const char* level_name(Level l) noexcept {
  switch (l) {
    case Level::Intervals: return "Intervals";
    case Level::IntervalsAndWaitTrace: return "IntervalsAndWaitTrace";
    case Level::Off: return "Off";
  }
  return "Off";
}

std::pair<i32, std::string> set_frame_interval(State& st, Level level, const Interval& iv) {
  const std::string head = "FRAME slot=0x4e SetFrameIntervalX(HYPOTHESIS) output=" + fmt_hex(iv.output) +
                           " length_us=" + std::to_string(iv.length_us) +
                           " third=" + std::to_string(iv.period) + " flags=" + fmt_hex(iv.flags);
  if (level < Level::Intervals) {
    return {kENotImpl, head + " -> 0x80004001 (control off)"};
  }
  st.interval = iv;
  u64 mx = 0;
  for (const u64 v : st.last) mx = v > mx ? v : mx;
  st.first = mx;
  st.start = std::chrono::steady_clock::now();
  return {kSOK, head + " -> 0x0 (" + hz_text(iv.length_us) + ")"};
}

std::pair<i32, std::string> schedule_frame_event(State& st, Level level, const FrameEvent& ev) {
  const std::string head = "FRAME slot=0x4f ScheduleFrameEventX(HYPOTHESIS) type=" +
                           std::to_string(ev.event_type) + " (" + event_name(ev.event_type) +
                           ") offset_us=" + std::to_string(ev.offset_us) +
                           " params=" + fmt_hex(ev.params) + " flags=" + fmt_hex(ev.flags);
  if (level < Level::Intervals) {
    return {kENotImpl, head + " -> 0x80004001 (control off)"};
  }
  if (st.events.size() >= MAX_RECORDED_EVENTS) {
    st.dropped_events += 1;
  } else {
    st.events.push_back(ev);
  }
  return {kSOK, head + " -> 0x0"};
}

std::tuple<i32, std::optional<std::string>, u64> wait_frame_event(State& st, Level level, u32 kind,
                                                                  u32 timeout_ms, u32 flags) {
  st.wait_calls += 1;
  if (level < Level::Intervals) return {kENotImpl, std::nullopt, st.frame};
  const u64 interval_us = st.interval && st.interval->length_us > 0 ? st.interval->length_us : 16667;
  if (!st.start) st.start = std::chrono::steady_clock::now();
  const u64 elapsed = static_cast<u64>(
      std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now() - *st.start)
          .count());
  const usize ki = kind < 2 ? kind : 2;
  u64 tick = st.first + elapsed / interval_us + 1;
  if (tick < st.last[ki] + 1) tick = st.last[ki] + 1;
  u64 wait = (tick - st.first) * interval_us;
  const u64 limit = static_cast<u64>(timeout_ms) * 1000;
  if (wait <= limit && tick > st.last[ki] + 1) {
    tick -= 1;
    wait = 0;
  }
  i32 hr = 0;
  if (wait > limit) {
    std::this_thread::sleep_for(std::chrono::microseconds(limit));
    hr = kSFalse;
  } else {
    std::this_thread::sleep_for(std::chrono::microseconds(wait));
    st.last[ki] = tick;
    hr = kSOK;
  }
  const bool origin = kind == EVENT_ORIGIN;
  u64 token = st.frame;
  if (origin && (hr == kSOK || (flags & kTokenOnTimeout) != 0)) {
    st.frame += 1;
    token = st.frame;
  }
  static std::atomic<bool> first_tick{false};
  const bool marker_empty = first_tick.exchange(true, std::memory_order_relaxed);
  const std::string marker = marker_empty ? "" : "E1K firsttick ";
  std::optional<std::string> line;
  if (level >= Level::IntervalsAndWaitTrace || !marker.empty()) {
    char buf[512];
    std::snprintf(buf, sizeof(buf),
                  "%st_ms=%llu FRAME slot=0x50 WaitFrameEventX kind=%u period_us=%llu timeout_ms=%u "
                  "flags=%s call#%llu token=%llu hr=%s",
                  marker.c_str(), static_cast<unsigned long long>(typed::tick_ms()), kind,
                  static_cast<unsigned long long>(interval_us), timeout_ms, fmt_hex(flags).c_str(),
                  static_cast<unsigned long long>(st.wait_calls), static_cast<unsigned long long>(token),
                  fmt_hex(static_cast<u32>(hr)).c_str());
    line = buf;
  }
  return {hr, line, token};
}

PacePlan plan_for(std::optional<Interval> interval, u32 refresh_mhz) noexcept {
  if (!interval) return PacePlan{PaceKind::NotSet, 0};
  if (refresh_mhz == 0) return PacePlan{PaceKind::Unrepresentable, 0};
  const u32 ratio_milli =
      static_cast<u32>(((static_cast<u64>(interval->length_us) * refresh_mhz) + 500000) / 1000000);
  const u32 nearest = (ratio_milli + 500) / 1000;
  const u32 err = ratio_milli > nearest * 1000 ? ratio_milli - nearest * 1000 : nearest * 1000 - ratio_milli;
  if (nearest >= 1 && nearest <= 4 && err <= 50) return PacePlan{PaceKind::Sync, nearest};
  return PacePlan{PaceKind::Unrepresentable, ratio_milli};
}

void install(const std::function<void(usize, usize)>& set) {
  const Level lvl = level();
  devwrap::log(std::string("FRAME opt-in level=") + level_name(lvl) + " (default Off)");
  if (lvl >= Level::Intervals) {
    set(SLOT_SET_FRAME_INTERVAL, reinterpret_cast<usize>(&slot78_set_frame_interval));
    set(SLOT_SCHEDULE_FRAME_EVENT, reinterpret_cast<usize>(&slot79_schedule_frame_event));
    set(SLOT_WAIT_FRAME_EVENT, reinterpret_cast<usize>(&slot80_wait_frame_event));
  }
}
} // namespace proxy::framepace

extern "C" proxy::framepace::i32 slot78_set_frame_interval(void*, void* output, proxy::framepace::u32 length_us,
                                                           proxy::framepace::u32 period,
                                                           proxy::framepace::u32 flags) {
  using namespace proxy::framepace;
  const Interval iv{reinterpret_cast<usize>(output), length_us, period, flags};
  const auto [hr, line] = with_state([&](State& s) { return set_frame_interval(s, level(), iv); });
  proxy::devwrap::log(line);
  return hr;
}

extern "C" proxy::framepace::i32 slot79_schedule_frame_event(void*, proxy::framepace::u32 event_type,
                                                             proxy::framepace::u32 offset_us,
                                                             const void* params,
                                                             proxy::framepace::u32 flags) {
  using namespace proxy::framepace;
  const FrameEvent ev{event_type, offset_us, reinterpret_cast<usize>(params), flags};
  const auto [hr, line] = with_state([&](State& s) { return schedule_frame_event(s, level(), ev); });
  proxy::devwrap::log(line);
  return hr;
}

extern "C" proxy::framepace::i32 slot80_wait_frame_event(void*, proxy::framepace::u32 event_type,
                                                         proxy::framepace::u32 timeout_ms, const void*,
                                                         proxy::framepace::u32 flags,
                                                         proxy::framepace::u64* token) {
  using namespace proxy::framepace;
  const auto [hr, line, value] =
      with_state([&](State& s) { return wait_frame_event(s, level(), event_type, timeout_ms, flags); });
  const bool write_token =
      event_type == EVENT_ORIGIN && (hr == 0 || (flags & 2u) != 0);
  if (write_token && token != nullptr && proxy::devwrap::writable(reinterpret_cast<usize>(token), 8)) {
    *token = value;
  }
  if (line) proxy::devwrap::log(*line);
  return hr;
}
