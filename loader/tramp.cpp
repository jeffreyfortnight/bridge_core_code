#include "loader/tramp.h"

namespace loader {
extern "C" u64 RTC_ORIG[MAX_HOOKS] = {};

extern "C" void rtc_tramp_0();
extern "C" void rtc_tramp_1();
extern "C" void rtc_tramp_2();
extern "C" void rtc_tramp_3();
extern "C" void rtc_tramp_4();
extern "C" void rtc_tramp_5();
extern "C" void rtc_tramp_6();
extern "C" void rtc_tramp_7();
extern "C" void rtc_tramp_8();
extern "C" void rtc_tramp_9();
extern "C" void rtc_tramp_10();
extern "C" void rtc_tramp_11();
extern "C" void rtc_tramp_12();
extern "C" void rtc_tramp_13();
extern "C" void rtc_tramp_14();
extern "C" void rtc_tramp_15();

extern "C" void on_call(u32 slot, const u64* saved) noexcept {
  if (slot >= MAX_HOOKS || saved == nullptr) return;
  HookStat& stat = STATS[slot];
  const u64 index = stat.calls.fetch_add(1, std::memory_order_relaxed);
  if (index < SAMPLES) {
    // saved[] is r9,r8,rdx,rcx,rax: args 0..3 are rcx,rdx,r8,r9 (win64).
    stat.args[index][0].store(saved[3], std::memory_order_relaxed);
    stat.args[index][1].store(saved[2], std::memory_order_relaxed);
    stat.args[index][2].store(saved[1], std::memory_order_relaxed);
    stat.args[index][3].store(saved[0], std::memory_order_relaxed);
  }
  if (on_call_extra != nullptr) on_call_extra();
}

namespace {
const TrampFn kTramps[MAX_HOOKS] = {
    rtc_tramp_0,  rtc_tramp_1,  rtc_tramp_2,  rtc_tramp_3,  rtc_tramp_4,  rtc_tramp_5,
    rtc_tramp_6,  rtc_tramp_7,  rtc_tramp_8,  rtc_tramp_9,  rtc_tramp_10, rtc_tramp_11,
    rtc_tramp_12, rtc_tramp_13, rtc_tramp_14, rtc_tramp_15,
};
} // namespace

TrampFn tramp_addr(usize index) noexcept {
  return index < MAX_HOOKS ? kTramps[index] : nullptr;
}
} // namespace loader
