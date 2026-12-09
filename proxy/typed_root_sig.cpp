// R2: C++ port of proxy/crates/rtc-proxy/src/typed_root_sig.rs.
#include "proxy/typed_root_sig.h"

#include "proxy/diag_veh.h"
#include "proxy/runtime.h"
#include "proxy/typed_common.h"

#include <windows.h>

#include <atomic>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <string>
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

namespace proxy::rootsig {
namespace {

inline constexpr i32 kSOK = 0;
inline constexpr i32 kENotImpl = static_cast<i32>(0x80004001u);
inline constexpr i32 kEInvalidArg = static_cast<i32>(0x80070057u);
constexpr char kSymbol[] = "D3D12SerializeVersionedRootSignature";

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

bool rs_dump_enabled() noexcept {
  static const bool on = [] {
    const auto v = typed::env_get("RTC_ROOT_SIG_DUMP");
    return v && *v == "1";
  }();
  return on;
}

void dump_root_sig_blob(void** pp_blob, i32 hr) {
  static std::atomic<u32> seq{0};
  if (!rs_dump_enabled() || hr < 0 || pp_blob == nullptr) return;
  void* blob = *pp_blob;
  if (blob == nullptr) return;
  const usize* vt = *reinterpret_cast<const usize* const*>(blob);
  const auto get_ptr = reinterpret_cast<const u8* (*)(void*)>(vt[3]);
  const auto get_size = reinterpret_cast<usize (*)(void*)>(vt[4]);
  const u8* p = get_ptr(blob);
  const usize n = get_size(blob);
  if (p == nullptr || n == 0 || n > 0x10000) return;
  std::optional<std::string> dir;
  if (const auto v = typed::env_get("RTC_PROXY_TRACE_DIR"); v && !v->empty()) {
    dir = *v;
  } else if (const auto local = typed::env_get("LOCALAPPDATA")) {
    dir = *local + "\\rtc\\logs";
  }
  if (!dir) return;
  std::error_code ec;
  std::filesystem::create_directories(*dir, ec);
  const u32 s = seq.fetch_add(1, std::memory_order_relaxed) + 1;
  const std::string path = *dir + "\\rs-" + std::to_string(s) + "-" + fmt_hex(n) + ".bin";
  FILE* f = std::fopen(path.c_str(), "wb");
  if (f != nullptr) {
    std::fwrite(p, 1, n, f);
    std::fclose(f);
  }
  typed::trace("CALL typed D3D12SerializeVersionedRootSignature blob dumped size=" + fmt_hex(n) + " to " + path);
}

using SerializeVersionedFn = i32 (*)(const VersionedDesc*, void**, void**);

SerializeVersionedFn host_serialize() noexcept {
  static const usize addr = runtime::resolve_system32_export("d3d12.dll", kSymbol);
  return reinterpret_cast<SerializeVersionedFn>(addr);
}

} // namespace

std::pair<u32, u32> mask_console_flags(u32 flags) noexcept {
  return {flags & ~CONSOLE_FLAG_MASK, flags & CONSOLE_FLAG_MASK};
}
} // namespace proxy::rootsig

extern "C" proxy::rootsig::i32 rtc_typed_d3d12_serialize_versioned_root_signature(
    const proxy::rootsig::VersionedDesc* desc, void** pp_blob, void** pp_error_blob) {
  using namespace proxy::rootsig;
  proxy::typed::ensure_init();
  const u64 seq = proxy::typed::set_last_call(proxy::typed::CALL_GFX_ROOT_SIG);
  if (desc == nullptr) {
    proxy::typed::trace("CALL typed D3D12SerializeVersionedRootSignature a0=0x0 | E_INVALIDARG (null desc)");
    proxy::typed::ledger_ret(seq, kEInvalidArg);
    return kEInvalidArg;
  }
  const std::vector<u8> raw = proxy::typed::read_bytes_guarded(reinterpret_cast<usize>(desc), sizeof(VersionedDesc));
  if (raw.size() < sizeof(VersionedDesc)) {
    proxy::typed::trace("CALL typed D3D12SerializeVersionedRootSignature a0=" +
                 fmt_hex(reinterpret_cast<usize>(desc)) + " | E_INVALIDARG (desc unreadable: " +
                 std::to_string(raw.size()) + " of " + std::to_string(sizeof(VersionedDesc)) +
                 " bytes) | caller=" + proxy::diagveh::backtrace_string(0, 4));
    proxy::typed::ledger_ret(seq, kEInvalidArg);
    return kEInvalidArg;
  }
  VersionedDesc d;
  std::memcpy(&d, desc, sizeof(d));
  const auto [flags_pc, flags_dropped] = mask_console_flags(d.desc.flags);
  VersionedDesc masked = d;
  masked.desc.flags = flags_pc;
  const VersionedDesc* masked_ptr = &masked;
  const std::string head =
      "version=" + fmt_hex(d.version) + " num_params=" + std::to_string(d.desc.num_parameters) +
      " params=" + fmt_hex(reinterpret_cast<usize>(d.desc.parameters)) +
      " num_samplers=" + std::to_string(d.desc.num_static_samplers) +
      " samplers=" + fmt_hex(reinterpret_cast<usize>(d.desc.static_samplers)) +
      " flags=" + fmt_hex(d.desc.flags) + "->" + fmt_hex(flags_pc) + " dropped=" + fmt_hex(flags_dropped);

  if (!proxy::runtime::forward_enabled_for(kSymbol)) {
    proxy::typed::trace("CALL typed D3D12SerializeVersionedRootSignature a0=" +
                 fmt_hex(reinterpret_cast<usize>(desc)) + " | " + head +
                 " | forward=OFF grade=UNKNOWN hr=" + fmt_hex10(static_cast<u32>(kENotImpl)) +
                 " reason=\"RTC_PROXY_FWD_GFX_X_D3D12SERIALIZEVERSIONEDROOTSIGNATURE is off; masked "
                 "forward not taken, out-params untouched\" | caller=" +
                 proxy::diagveh::backtrace_string(0, 4));
    proxy::typed::ledger_ret(seq, kENotImpl);
    return kENotImpl;
  }
  const auto f = host_serialize();
  if (f == nullptr) {
    proxy::typed::trace("CALL typed D3D12SerializeVersionedRootSignature a0=" +
                 fmt_hex(reinterpret_cast<usize>(desc)) + " | " + head +
                 " | forward=ON grade=UNKNOWN hr=" + fmt_hex10(static_cast<u32>(kENotImpl)) +
                 " reason=\"System32 d3d12.dll has no such export\"");
    proxy::typed::ledger_ret(seq, kENotImpl);
    return kENotImpl;
  }
  const i32 hr = f(masked_ptr, pp_blob, pp_error_blob);
  dump_root_sig_blob(pp_blob, hr);
  proxy::typed::trace("CALL typed D3D12SerializeVersionedRootSignature a0=" +
               fmt_hex(reinterpret_cast<usize>(desc)) + " | " + head +
               " | forward=ON grade=MEASURED hr=" + fmt_hex10(static_cast<u32>(hr)) +
               " blob_out=" + fmt_hex(pp_blob == nullptr ? 0 : reinterpret_cast<usize>(*pp_blob)) +
               " err_out=" + fmt_hex(pp_error_blob == nullptr ? 0 : reinterpret_cast<usize>(*pp_error_blob)) +
               " reason=\"console flag bits dropped in a copy, then System32 d3d12.dll; nested "
               "structures passed through unchanged (UNKNOWN)\" | caller=" +
               proxy::diagveh::backtrace_string(0, 4));
  proxy::typed::ledger_ret(seq, hr);
  return hr;
}
