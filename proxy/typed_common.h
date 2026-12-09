#pragma once
#include "core/base.h"

#include <functional>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#ifndef BRIDGE_PROXY_ALIAS
#define BRIDGE_PROXY_ALIAS "?"
#endif

namespace proxy::typed {
using core::i32;
using core::i64;
using core::u8;
using core::u16;
using core::u32;
using core::u64;
using core::usize;

inline constexpr i32 S_OK = 0;
inline constexpr i32 E_NOTIMPL = static_cast<i32>(0x80004001u);
inline constexpr i32 E_NOINTERFACE = static_cast<i32>(0x80004002u);
inline constexpr i32 E_POINTER = static_cast<i32>(0x80004003u);
inline constexpr i32 E_INVALIDARG = static_cast<i32>(0x80070057u);
inline constexpr u32 ERROR_NOT_SUPPORTED = 50;
inline constexpr u32 ERROR_INVALID_PARAMETER = 87;
inline constexpr u32 ERROR_NOT_FOUND = 1168;

inline constexpr u32 CALL_NONE = 0;
inline constexpr u32 CALL_XMEM_VIRTUAL_ALLOC = 1;
inline constexpr u32 CALL_GFX_CONFIGURE_VM = 2;
inline constexpr u32 CALL_GFX_CREATE_DEVICE = 3;
inline constexpr u32 CALL_XMEM_MAP_PHYSICAL_PAGES = 4;
inline constexpr u32 CALL_XMEM_MAP_PHYSICAL_PAGES_SCATTER = 5;
inline constexpr u32 CALL_XMEM_ALLOCATE_PHYSICAL_PAGES = 6;
inline constexpr u32 CALL_XMEM_TRANSFER_MEMORY = 7;
inline constexpr u32 CALL_TRIPWIRE = 8;
inline constexpr u32 CALL_GFX_ROOT_SIG = 9;
inline constexpr u32 CALL_XG_TEX_COMPUTER = 10;

[[nodiscard]] const char* call_name(u32 id) noexcept;
[[nodiscard]] const char* last_call_name() noexcept;
u64 set_last_call(u32 id) noexcept;  // returns the ledger seq

[[nodiscard]] u64 now_qpc() noexcept;
[[nodiscard]] u32 current_tid() noexcept;
// Process-wide monotonic-ish ms (same clock in every proxy DLL and the launcher).
[[nodiscard]] u64 tick_ms() noexcept;

[[nodiscard]] usize readable_len(usize addr, usize want) noexcept;
[[nodiscard]] usize writable_len(usize addr, usize want) noexcept;
[[nodiscard]] bool writable_protect(u32 protect) noexcept;
[[nodiscard]] std::vector<u8> read_bytes_guarded(usize addr, usize n);

inline constexpr usize LEDGER_LEN = 32;
inline constexpr i64 RET_PENDING = INT64_MIN;

struct LedgerEntry {
  u64 seq = 0;
  u32 id = 0;
  u32 tid = 0;
  u64 qpc = 0;
  i64 ret = RET_PENDING;
};

class Ledger {
 public:
  u64 enter(u32 id, u32 tid, u64 qpc) noexcept;
  void set_ret(u64 seq, i64 ret) noexcept;
  [[nodiscard]] std::vector<LedgerEntry> snapshot() const;

 private:
  u64 count_ = 0;
  LedgerEntry buf_[LEDGER_LEN];
};

u64 ledger_enter(u32 id) noexcept;
void ledger_ret(u64 seq, i64 ret) noexcept;
[[nodiscard]] std::string ledger_format(const std::vector<LedgerEntry>& entries, usize max);
[[nodiscard]] std::string ledger_dump_try(usize max);

// Typed-log sink (%TEMP%\rtc-typed-<pid>.log, or $RTC_TYPED_TRACE).
void trace(std::string_view line);
void trace_try(std::string_view line) noexcept;
[[nodiscard]] std::string hex(const u8* bytes, usize n);

enum class Page64k { Strip, Reject };
enum class XmemFlagsMode { Log, Precedent };
enum class GfxVm { Fail, Precedent, AllocRange };

struct Policy {
  Page64k page64k = Page64k::Strip;
  XmemFlagsMode xmem_flags = XmemFlagsMode::Log;
  GfxVm gfx_vm = GfxVm::Fail;
  bool veh = true;
};

using EnvGet = std::function<std::optional<std::string>(const char*)>;
[[nodiscard]] std::optional<std::string> env_get(const char* name);
std::pair<Policy, std::vector<std::string>> parse_policy(const EnvGet& get);
[[nodiscard]] const Policy& policy() noexcept;

enum class DeviceMode { Fail, FailNull, Tripwire, TripwireLog, Real };

struct Rq5Policy {
  DeviceMode gfx_device = DeviceMode::Fail;
  bool veh_bytes = true;
  bool veh_uef = true;
  bool cpp_throw = false;
  bool oneshot = false;
  bool fault_ctx = false;
  bool break_ctx = false;
};

std::pair<Rq5Policy, std::vector<std::string>> parse_rq5_policy(const EnvGet& get);
[[nodiscard]] const Rq5Policy& rq5_policy() noexcept;

enum class ApuMode { Off, Heap, NullCodec };
[[nodiscard]] ApuMode parse_apu_mode(std::optional<std::string_view> value) noexcept;
[[nodiscard]] ApuMode apu_mode() noexcept;
[[nodiscard]] bool apu_bridge_enabled() noexcept;
[[nodiscard]] bool apu_nullcodec() noexcept;

// One-shot init (typed-log banner + policy warnings + VEH install).
const Policy& ensure_init() noexcept;
} // namespace proxy::typed
