#pragma once
#include "core/base.h"

#include <array>
#include <chrono>
#include <functional>
#include <optional>
#include <string>
#include <tuple>
#include <vector>

namespace proxy::framepace {
using core::i32;
using core::u32;
using core::u64;
using core::usize;

inline constexpr usize SLOT_SET_FRAME_INTERVAL = 78;
inline constexpr usize SLOT_SCHEDULE_FRAME_EVENT = 79;
inline constexpr usize SLOT_WAIT_FRAME_EVENT = 80;
inline constexpr usize MAX_RECORDED_EVENTS = 256;
inline constexpr u32 EVENT_ORIGIN = 0;
inline constexpr u32 EVENT_DISPLAY_VBLANK = 1;
inline constexpr u32 EVENT_DISPLAY_FLIP = 2;

enum class Level { Off = 0, Intervals = 1, IntervalsAndWaitTrace = 2 };
[[nodiscard]] Level level_parse(std::optional<std::string_view> value) noexcept;
[[nodiscard]] Level level() noexcept;
[[nodiscard]] const char* level_name(Level l) noexcept;

struct Interval {
  usize output = 0;
  u32 length_us = 0;
  u32 period = 0;
  u32 flags = 0;
  bool operator==(const Interval&) const noexcept = default;
};

struct FrameEvent {
  u32 event_type = 0;
  u32 offset_us = 0;
  usize params = 0;
  u32 flags = 0;
};

struct State {
  std::optional<Interval> interval;
  std::optional<std::chrono::steady_clock::time_point> start;
  u64 first = 0;
  u64 frame = 0;
  std::array<u64, 3> last{};
  std::vector<FrameEvent> events;
  u64 dropped_events = 0;
  u64 wait_calls = 0;
};

std::pair<i32, std::string> set_frame_interval(State& st, Level level, const Interval& iv);
std::pair<i32, std::string> schedule_frame_event(State& st, Level level, const FrameEvent& ev);
std::tuple<i32, std::optional<std::string>, u64> wait_frame_event(State& st, Level level, u32 kind,
                                                                  u32 timeout_ms, u32 flags);

enum class PaceKind { NotSet, Sync, Unrepresentable };
struct PacePlan {
  PaceKind kind = PaceKind::NotSet;
  u32 value = 0; // Sync: ratio; Unrepresentable: ratio_milli
  bool operator==(const PacePlan&) const noexcept = default;
};
[[nodiscard]] PacePlan plan_for(std::optional<Interval> interval, u32 refresh_mhz) noexcept;

void install(const std::function<void(usize, usize)>& set);
} // namespace proxy::framepace

extern "C" proxy::framepace::i32 slot78_set_frame_interval(void* this_, void* output,
                                                           proxy::framepace::u32 length_us,
                                                           proxy::framepace::u32 period,
                                                           proxy::framepace::u32 flags);
extern "C" proxy::framepace::i32 slot79_schedule_frame_event(void* this_, proxy::framepace::u32 event_type,
                                                             proxy::framepace::u32 offset_us,
                                                             const void* params, proxy::framepace::u32 flags);
extern "C" proxy::framepace::i32 slot80_wait_frame_event(void* this_, proxy::framepace::u32 event_type,
                                                         proxy::framepace::u32 timeout_ms,
                                                         const void* ancillary, proxy::framepace::u32 flags,
                                                         proxy::framepace::u64* token);
