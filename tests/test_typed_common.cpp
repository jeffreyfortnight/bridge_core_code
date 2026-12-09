// R2: mirror of the Rust unit tests in typed_common.rs (oracle behavior).
#include "tests/check.h"

#include "proxy/typed_common.h"

#include <optional>
#include <string>

using namespace proxy::typed;

namespace {
EnvGet getter(std::initializer_list<std::pair<const char*, const char*>> kv) {
  return [kv](const char* name) -> std::optional<std::string> {
    for (const auto& p : kv)
      if (std::string(p.first) == name) return std::string(p.second);
    return std::nullopt;
  };
}
} // namespace

TEST(typed_apu_mode_parses_only_documented_values) {
  CHECK(parse_apu_mode("1") == ApuMode::Heap);
  CHECK(parse_apu_mode(" heap ") == ApuMode::Heap);
  CHECK(parse_apu_mode("2") == ApuMode::NullCodec);
  CHECK(parse_apu_mode("nullcodec") == ApuMode::NullCodec);
  CHECK(parse_apu_mode("silent") == ApuMode::NullCodec);
  CHECK(parse_apu_mode("0") == ApuMode::Off);
  CHECK(parse_apu_mode(std::nullopt) == ApuMode::Off);
}

TEST(typed_defaults_are_honest_and_conservative) {
  const auto [p, w] = parse_policy(getter({}));
  CHECK(w.empty());
  CHECK(p.page64k == Page64k::Strip);
  CHECK(p.xmem_flags == XmemFlagsMode::Log);
  CHECK(p.gfx_vm == GfxVm::Fail);
  CHECK(p.veh);
}

TEST(typed_policy_parses_and_warns) {
  const auto [p, w] = parse_policy(getter({{"RTC_GFX_VM", "alloc_range"}, {"RTC_XMEM_64K", "bogus"}}));
  CHECK(p.gfx_vm == GfxVm::AllocRange);
  CHECK(w.size() == 1);
}

TEST(typed_rq5_defaults_are_stub_identical) {
  const auto [p, w] = parse_rq5_policy(getter({}));
  CHECK(w.empty());
  CHECK(p.gfx_device == DeviceMode::Fail);
  CHECK(p.veh_bytes && p.veh_uef);
  CHECK(!p.cpp_throw);
  CHECK(!p.oneshot);
  CHECK(!p.fault_ctx);
  CHECK(!p.break_ctx);
}

TEST(typed_cpp_throw_flag_is_opt_in_only) {
  {
    const auto [p, w] = parse_rq5_policy(getter({{"RTC_DIAG_CPP_THROW", "1"}}));
    CHECK(p.cpp_throw);
    CHECK(w.empty());
  }
  {
    const auto [p, w] = parse_rq5_policy(getter({{"RTC_DIAG_CPP_THROW", "yes"}}));
    CHECK(!p.cpp_throw);
    CHECK(w.size() == 1);
  }
  {
    const auto [p, w] = parse_rq5_policy(getter({{"RTC_DIAG_APU_ONESHOT", "1"}}));
    CHECK(p.oneshot);
    CHECK(w.empty());
  }
  {
    const auto [p, w] = parse_rq5_policy(getter({{"RTC_DIAG_FAULT_CTX", "1"}}));
    CHECK(p.fault_ctx);
    CHECK(!p.break_ctx);
    CHECK(w.empty());
  }
  {
    const auto [p, w] = parse_rq5_policy(getter({{"RTC_DIAG_FAULT_CTX", "yes"}}));
    CHECK(!p.fault_ctx);
    CHECK(!p.break_ctx);
    CHECK(w.size() == 1);
  }
}

TEST(typed_rq5_parses_modes_and_warns) {
  for (const auto& [s, m] : std::vector<std::pair<const char*, DeviceMode>>{
           {"fail", DeviceMode::Fail},
           {"fail_null", DeviceMode::FailNull},
           {"tripwire", DeviceMode::Tripwire},
           {"tripwire_log", DeviceMode::TripwireLog},
       }) {
    const auto [p, w] = parse_rq5_policy(getter({{"RTC_GFX_DEVICE", s}}));
    CHECK(p.gfx_device == m);
    CHECK(w.empty());
  }
  const auto [p, w] =
      parse_rq5_policy(getter({{"RTC_GFX_DEVICE", "success"}, {"RTC_DIAG_UEF", "0"}}));
  CHECK(p.gfx_device == DeviceMode::Fail);
  CHECK(!p.veh_uef);
  CHECK(w.size() == 1);
}

TEST(typed_ledger_orders_and_wraps) {
  Ledger l;
  CHECK(l.snapshot().empty());
  const u64 a = l.enter(CALL_XMEM_VIRTUAL_ALLOC, 7, 100);
  const u64 b = l.enter(CALL_GFX_CREATE_DEVICE, 7, 200);
  CHECK(a == 1 && b == 2);
  l.set_ret(b, 0x80004001LL);
  const auto s = l.snapshot();
  CHECK(s.size() == 2);
  CHECK(s[0].ret == RET_PENDING);
  CHECK(s[1].ret == 0x80004001LL);
  CHECK(s[0].qpc == 100 && s[1].qpc == 200);
  for (int i = 0; i < 40; ++i) l.enter(CALL_XMEM_TRANSFER_MEMORY, 1, 0);
  const auto s2 = l.snapshot();
  CHECK(s2.size() == LEDGER_LEN);
  CHECK(s2.front().seq == 42 - LEDGER_LEN + 1);
  CHECK(s2.back().seq == 42);
  l.set_ret(1, 5);
  for (const auto& e : l.snapshot()) CHECK(e.ret == RET_PENDING);
}

TEST(typed_ledger_format_is_readable) {
  const std::vector<LedgerEntry> entries = {
      LedgerEntry{1, CALL_XMEM_VIRTUAL_ALLOC, 4, 11, RET_PENDING},
      LedgerEntry{2, CALL_GFX_CREATE_DEVICE, 4, 22, 0x80004001LL},
  };
  const std::string s = ledger_format(entries, 8);
  CHECK(s.find("#1 XMemVirtualAlloc tid=4 t=11 ret=?") != std::string::npos);
  CHECK(s.find("#2 D3D12XboxCreateDevice tid=4 t=22 ret=0x80004001") != std::string::npos);
}

TEST(typed_call_names_cover_all_ids) {
  for (u32 id = 1; id <= 10; ++id) CHECK(std::string(call_name(id)) != "none");
  CHECK(std::string(call_name(0)) == "none");
}

TEST(typed_writable_protect_accepts_only_write_bits) {
  for (u32 p : {0x04u, 0x08u, 0x40u, 0x80u, 0x44u, 0x88u}) CHECK(writable_protect(p));
  for (u32 p : {0x00u, 0x01u, 0x02u, 0x20u, 0x10u, 0x104u, 0x101u}) CHECK(!writable_protect(p));
}
