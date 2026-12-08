#include "tests/check.h"

#include "loader/tramp.h"

extern "C" void rtc_test_clobber_xmm();

extern "C" core::u64 orig_add(core::u64 a, core::u64 b, core::u64 c, core::u64 d) {
  return a + b + c + d;
}

extern "C" float orig_float_sum(float a, float b, float c, float d) {
  return a + b + c + d;
}

TEST(tramp_preserves_gpr_and_samples_args_in_win64_order) {
  loader::RTC_ORIG[0] = reinterpret_cast<core::u64>(&orig_add);
  loader::STATS[0].calls.store(0);
  using Fn = core::u64 (*)(core::u64, core::u64, core::u64, core::u64);
  auto fn = reinterpret_cast<Fn>(loader::tramp_addr(0));
  CHECK(fn != nullptr);
  CHECK(fn(0x11, 0x22, 0x33, 0x44) == 0xaa);
  CHECK(loader::STATS[0].calls.load() == 1);
  CHECK(loader::STATS[0].args[0][0].load() == 0x11);
  CHECK(loader::STATS[0].args[0][1].load() == 0x22);
  CHECK(loader::STATS[0].args[0][2].load() == 0x33);
  CHECK(loader::STATS[0].args[0][3].load() == 0x44);
}

TEST(tramp_preserves_xmm_across_the_on_call_callback) {
  loader::RTC_ORIG[2] = reinterpret_cast<core::u64>(&orig_float_sum);
  loader::STATS[2].calls.store(0);
  loader::on_call_extra = &rtc_test_clobber_xmm;
  using Fn = float (*)(float, float, float, float);
  const float result = reinterpret_cast<Fn>(loader::tramp_addr(2))(1.5f, 2.5f, 3.5f, 4.5f);
  loader::on_call_extra = nullptr;
  CHECK(result == 12.0f);
}

TEST(tramp_addr_out_of_range_is_null) {
  CHECK(loader::tramp_addr(loader::MAX_HOOKS) == nullptr);
}
