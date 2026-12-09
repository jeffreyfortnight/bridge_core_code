// R2: mirror of the Rust unit tests in framepace.rs (oracle behavior).
#include "tests/check.h"

#include "proxy/framepace.h"

using namespace proxy::framepace;

namespace {
constexpr Interval kIv{0, 33333, 3, 0};
} // namespace

TEST(framepace_strict_level_parse) {
  CHECK(level_parse(std::nullopt) == Level::Off);
  CHECK(level_parse("0") == Level::Off);
  CHECK(level_parse("1") == Level::Intervals);
  CHECK(level_parse(" 2 ") == Level::IntervalsAndWaitTrace);
}

TEST(framepace_interval_and_event_stay_honest) {
  State st;
  CHECK(set_frame_interval(st, Level::Off, kIv).first == static_cast<i32>(0x80004001u));
  const auto [hr, line] = set_frame_interval(st, Level::Intervals, kIv);
  CHECK(hr == 0);
  CHECK(line.find("length_us=33333") != std::string::npos);
  CHECK(line.find("third=3") != std::string::npos);
  const FrameEvent ev{EVENT_DISPLAY_FLIP, 0, 0, 0};
  const auto [hr2, line2] = schedule_frame_event(st, Level::Intervals, ev);
  CHECK(hr2 == 0);
  CHECK(line2.find("DISPLAY_FLIP") != std::string::npos);
}

TEST(framepace_frame_clock_advances_and_off_stays_honest) {
  State st;
  CHECK(std::get<0>(wait_frame_event(st, Level::Off, EVENT_ORIGIN, 0, 0)) == static_cast<i32>(0x80004001u));
  const auto [hr, line, token] = wait_frame_event(st, Level::Intervals, EVENT_ORIGIN, 100, 0);
  CHECK(hr == 0);
  CHECK(token >= 1);
  CHECK(line && line->find("token=") != std::string::npos);
  CHECK(st.wait_calls == 2);
}

TEST(framepace_event_buffer_is_bounded) {
  State st;
  const FrameEvent ev{0, 0, 0, 0};
  for (usize i = 0; i < MAX_RECORDED_EVENTS + 5; ++i) schedule_frame_event(st, Level::Intervals, ev);
  CHECK(st.events.size() == MAX_RECORDED_EVENTS);
  CHECK(st.dropped_events == 5);
}

#pragma warning(push)
#pragma warning(disable : 4127)
TEST(framepace_present_plan_uses_present_sync_interval) {
  CHECK(plan_for(std::nullopt, 60000).kind == PaceKind::NotSet);
  CHECK(plan_for(kIv, 60000) == (PacePlan{PaceKind::Sync, 2}));
  CHECK(plan_for(kIv, 120000) == (PacePlan{PaceKind::Sync, 4}));
  CHECK(plan_for(kIv, 30000) == (PacePlan{PaceKind::Sync, 1}));
  CHECK(plan_for(kIv, 144000).kind == PaceKind::Unrepresentable);
}
#pragma warning(pop)
