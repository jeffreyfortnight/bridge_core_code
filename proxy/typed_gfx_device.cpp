// R2: C++ port of proxy/crates/rtc-proxy/src/typed_gfx_device.rs.
#include "proxy/typed_gfx_device.h"

#include "proxy/devwrap_log.h"
#include "proxy/diag_veh.h"
#include "proxy/typed_common.h"

#include <windows.h>

#include <array>
#include <atomic>
#include <cstdio>
#include <cstring>
#include <string>
#include <utility>
#include <vector>

#ifdef S_OK
#undef S_OK
#endif
#ifdef E_INVALIDARG
#undef E_INVALIDARG
#endif
#ifdef E_NOTIMPL
#undef E_NOTIMPL
#endif

namespace proxy::devwrap {
// Implemented by the devwrap port; declared here for the Real mode path.
core::i32 d3d12_xbox_create_device(void* adapter, const void* params, const proxy::Guid* riid,
                                   void** pp_device);
} // namespace proxy::devwrap

namespace proxy::gfxdev {
namespace {

inline constexpr i32 kSOK = 0;
inline constexpr i32 kENotImpl = static_cast<i32>(0x80004001u);
inline constexpr i32 kENoInterface = static_cast<i32>(0x80004002u);
inline constexpr i32 kEPointer = static_cast<i32>(0x80004003u);
inline constexpr i32 kEInvalidArg = static_cast<i32>(0x80070057u);

std::string fmt_hex(u64 v) {
  char buf[32];
  std::snprintf(buf, sizeof(buf), "0x%llx", static_cast<unsigned long long>(v));
  return buf;
}
std::string fmt_hex10(u32 v) {
  char buf[32];
  std::snprintf(buf, sizeof(buf), "0x%08x", v);
  return buf;
}
const char* mode_name(typed::DeviceMode m) noexcept {
  switch (m) {
    case typed::DeviceMode::Fail: return "Fail";
    case typed::DeviceMode::FailNull: return "FailNull";
    case typed::DeviceMode::Tripwire: return "Tripwire";
    case typed::DeviceMode::TripwireLog: return "TripwireLog";
    case typed::DeviceMode::Real: return "Real";
  }
  return "Fail";
}
const char* out_name(OutWrite o) noexcept {
  switch (o) {
    case OutWrite::Untouched: return "Untouched";
    case OutWrite::Null: return "Null";
    case OutWrite::Tripwire: return "Tripwire";
  }
  return "Untouched";
}

// ---- tripwire object (DIAG only) ----
std::atomic<u32> g_refs{1};
std::atomic<u32> g_touches{0};
std::atomic<u32> g_qi_calls{0};
inline constexpr u32 kExitCode = 0x52540005u;

i32 tw_qi(void*, const Guid* riid, void** out) {
  typed::set_last_call(typed::CALL_TRIPWIRE);
  const u32 n = g_qi_calls.fetch_add(1, std::memory_order_seq_cst) + 1;
  std::string iid;
  if (riid != nullptr && typed::readable_len(reinterpret_cast<usize>(riid), 16) >= 16) {
    Guid g;
    std::memcpy(&g, riid, sizeof(g));
    iid = guid_text(g) + " [" + known_iid_name(g) + "]";
  } else {
    iid = "unreadable(" + fmt_hex(reinterpret_cast<usize>(riid)) + ")";
  }
  if (out != nullptr && typed::readable_len(reinterpret_cast<usize>(out), 8) >= 8) *out = nullptr;
  if (n <= 64) {
    typed::trace("TRIPWIRE QueryInterface #" + std::to_string(n) + " riid=" + iid +
                 " -> E_NOINTERFACE (honest: tripwire implements no interface) caller=" +
                 diagveh::backtrace_string(0, 6));
  }
  return kENoInterface;
}
u32 tw_addref(void*) noexcept { return g_refs.fetch_add(1, std::memory_order_seq_cst) + 1; }
u32 tw_release(void*) noexcept {
  u32 cur = g_refs.load(std::memory_order_seq_cst);
  while (true) {
    const u32 next = cur > 1 ? cur - 1 : 1;
    if (g_refs.compare_exchange_weak(cur, next, std::memory_order_seq_cst)) return next;
  }
}
template <usize N>
usize tw_slot(void*) {
  typed::set_last_call(typed::CALL_TRIPWIRE);
  const u32 t = g_touches.fetch_add(1, std::memory_order_seq_cst) + 1;
  const bool stop = typed::rq5_policy().gfx_device == typed::DeviceMode::Tripwire;
  if (stop || t <= 64) {
    typed::trace("TRIPWIRE slot=" + std::to_string(N) + " touched (touch #" + std::to_string(t) +
                 "; vtable index — сопоставьте с методом по локальному заголовку) action=" +
                 (stop ? "terminate" : "return E_NOTIMPL") +
                 " caller=" + diagveh::backtrace_string(0, 8));
  }
  if (stop) {
    TerminateProcess(GetCurrentProcess(), kExitCode);
    for (;;) _mm_pause();
  }
  return static_cast<usize>(static_cast<u32>(kENotImpl));
}

struct FakeVtbl {
  const void* slots[160];
};
struct FakeObj {
  const FakeVtbl* vtbl;
  u64 tag;
};

template <usize... I>
const void* const* make_fake_vtbl(std::index_sequence<I...>) {
  static const FakeVtbl vt{[] {
    FakeVtbl t{};
    auto set = [&t](auto idx) {
      if constexpr (idx == 0) {
        t.slots[idx] = reinterpret_cast<const void*>(&tw_qi);
      } else if constexpr (idx == 1) {
        t.slots[idx] = reinterpret_cast<const void*>(&tw_addref);
      } else if constexpr (idx == 2) {
        t.slots[idx] = reinterpret_cast<const void*>(&tw_release);
      } else {
        t.slots[idx] = reinterpret_cast<const void*>(&tw_slot<idx>);
      }
    };
    (set(std::integral_constant<usize, I>{}), ...);
    return t;
  }()};
  return vt.slots;
}

void trace_adapter(const char* s) { typed::trace(s); }

void* tripwire_object_ptr() noexcept {
  static const FakeObj obj{reinterpret_cast<const FakeVtbl*>(make_fake_vtbl(std::make_index_sequence<160>{})),
                           0x5254574952450001ULL};
  return const_cast<FakeObj*>(&obj);
}

} // namespace

std::string guid_text(const Guid& g) {
  char buf[64];
  std::snprintf(buf, sizeof(buf), "%08x-%04x-%04x-%02x%02x-%02x%02x%02x%02x%02x%02x", g.d1, g.d2, g.d3,
                g.d4[0], g.d4[1], g.d4[2], g.d4[3], g.d4[4], g.d4[5], g.d4[6], g.d4[7]);
  return buf;
}

const char* known_iid_name(const Guid& g) noexcept {
  if (g == IID_IUNKNOWN) return "IUnknown";
  if (g == IID_ID3D12OBJECT) return "ID3D12Object";
  if (g == IID_ID3D12DEVICECHILD) return "ID3D12DeviceChild";
  if (g == IID_ID3D12DEVICE) return "ID3D12Device";
  if (g == IID_ID3D12DEVICE1) return "ID3D12Device1";
  return "unknown-iid(UNKNOWN: Xbox/newer interface?)";
}

std::optional<ParamsHead> decode_params_head(const u8* bytes, usize len) noexcept {
  if (len < 8) return std::nullopt;
  ParamsHead h;
  std::memcpy(&h.version, bytes, 4);
  std::memcpy(&h.process_debug_flags, bytes + 4, 4);
  return h;
}

DeviceOutcome decide(typed::DeviceMode mode, bool has_out) noexcept {
  if (!has_out) {
    return DeviceOutcome{kENotImpl, OutWrite::Untouched, "UNKNOWN",
                         "ppDevice==NULL: semantics for the Xbox variant UNKNOWN; not fabricating success"};
  }
  switch (mode) {
    case typed::DeviceMode::Fail:
      return DeviceOutcome{kENotImpl, OutWrite::Untouched, "UNKNOWN",
                           "no real Xbox-ABI device object exists; identical to the old stub (observe-only)"};
    case typed::DeviceMode::FailNull:
      return DeviceOutcome{kENotImpl, OutWrite::Null, "PRECEDENT",
                           "COM convention: out-parameter nulled on failure (not verified on this image)"};
    case typed::DeviceMode::Tripwire:
    case typed::DeviceMode::TripwireLog:
      return DeviceOutcome{kSOK, OutWrite::Tripwire, "DIAG-ONLY",
                           "S_OK with a tripwire object that is NOT a device; any vtable call (slot>=3) is "
                           "logged"};
    case typed::DeviceMode::Real:
      return DeviceOutcome{kENotImpl, OutWrite::Untouched, "UNKNOWN",
                           "real device path is handled by real::create; this arm is unreachable"};
  }
  return DeviceOutcome{kENotImpl, OutWrite::Untouched, "UNKNOWN", ""};
}
} // namespace proxy::gfxdev

extern "C" proxy::gfxdev::i32 rtc_typed_d3d12_xbox_create_device(void* adapter, const void* params,
                                                                const proxy::gfxdev::Guid* riid,
                                                                void** pp_device) {
  using namespace proxy::gfxdev;
  proxy::typed::ensure_init();
  const proxy::typed::Rq5Policy& rp = proxy::typed::rq5_policy();
  const u64 seq = proxy::typed::set_last_call(proxy::typed::CALL_GFX_CREATE_DEVICE);

  std::string riid_txt;
  if (riid != nullptr && proxy::typed::readable_len(reinterpret_cast<usize>(riid), sizeof(Guid)) >= sizeof(Guid)) {
    Guid g;
    std::memcpy(&g, riid, sizeof(g));
    riid_txt = guid_text(g) + " [" + known_iid_name(g) + "]";
  } else {
    riid_txt = "unreadable(" + fmt_hex(reinterpret_cast<usize>(riid)) + ")";
  }
  const std::vector<u8> pbytes = proxy::typed::read_bytes_guarded(reinterpret_cast<usize>(params), PARAMS_DUMP_BYTES);
  std::string head;
  if (const auto h = decode_params_head(pbytes.data(), pbytes.size())) {
    head = "version=" + fmt_hex(h->version) + " process_debug_flags=" + fmt_hex(h->process_debug_flags);
  } else {
    head = "unreadable_or_short";
  }
  const bool out_ok =
      pp_device != nullptr && proxy::typed::readable_len(reinterpret_cast<usize>(pp_device), sizeof(usize)) >= sizeof(usize);
  usize out_before = 0;
  if (out_ok) std::memcpy(&out_before, pp_device, sizeof(out_before));

  if (rp.gfx_device == proxy::typed::DeviceMode::Real) {
    i32 hr = kEInvalidArg;
    if (out_ok) {
      proxy::devwrap::set_logger(&trace_adapter);
      hr = proxy::devwrap::d3d12_xbox_create_device(adapter, params, riid, pp_device);
    }
    usize out_after = 0;
    if (out_ok) std::memcpy(&out_after, pp_device, sizeof(out_after));
    proxy::typed::ledger_ret(seq, hr);
    proxy::typed::trace("CALL typed D3D12XboxCreateDevice a0=" + fmt_hex(reinterpret_cast<usize>(adapter)) +
                 " a1=" + fmt_hex(reinterpret_cast<usize>(params)) +
                 " a2=" + fmt_hex(reinterpret_cast<usize>(riid)) +
                 " a3=" + fmt_hex(reinterpret_cast<usize>(pp_device)) + " | riid=" + riid_txt +
                 " | params[" + std::to_string(pbytes.size()) + " bytes; " + head +
                 "] | mode=Real grade=MEASURED out_before=" + fmt_hex(out_before) +
                 " out_after=" + fmt_hex(out_after) + " hr=" + fmt_hex10(static_cast<u32>(hr)) +
                 " reason=\"real ID3D12Device from the host GPU; Xbox-only methods past the base "
                 "interface are UNKNOWN\" | caller=" +
                 proxy::diagveh::backtrace_string(0, 6));
    return hr;
  }

  const DeviceOutcome o = decide(rp.gfx_device, out_ok);
  switch (o.out) {
    case OutWrite::Untouched: break;
    case OutWrite::Null: *pp_device = nullptr; break;
    case OutWrite::Tripwire: *pp_device = tripwire_object_ptr(); break;
  }
  usize out_after = 0;
  if (out_ok) std::memcpy(&out_after, pp_device, sizeof(out_after));
  proxy::typed::ledger_ret(seq, static_cast<core::i64>(static_cast<u32>(o.hr)));
  proxy::typed::trace("CALL typed D3D12XboxCreateDevice a0=" + fmt_hex(reinterpret_cast<usize>(adapter)) +
               " a1=" + fmt_hex(reinterpret_cast<usize>(params)) +
               " a2=" + fmt_hex(reinterpret_cast<usize>(riid)) +
               " a3=" + fmt_hex(reinterpret_cast<usize>(pp_device)) + " | riid=" + riid_txt +
               " | params[" + std::to_string(pbytes.size()) + " bytes read; " + head +
               "]=" + proxy::typed::hex(pbytes.data(), pbytes.size()) + " | mode=" + mode_name(rp.gfx_device) +
               " grade=" + o.grade + " out=" + out_name(o.out) + " out_before=" + fmt_hex(out_before) +
               " out_after=" + fmt_hex(out_after) + " hr=" + fmt_hex10(static_cast<u32>(o.hr)) +
               " reason=\"" + o.reason + "\" | caller=" + proxy::diagveh::backtrace_string(0, 6));
  return o.hr;
}
