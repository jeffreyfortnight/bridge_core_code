// R2: C++ port of proxy/crates/rtc-proxy/src/typed_gfx.rs.
#include "proxy/typed_gfx.h"

#include <cstdio>
#include <cstring>
#include <string>

#ifdef S_OK
#undef S_OK
#endif
#ifdef E_INVALIDARG
#undef E_INVALIDARG
#endif
#ifdef E_POINTER
#undef E_POINTER
#endif

namespace proxy::gfx {
namespace {

inline constexpr i32 kSOK = 0;
inline constexpr i32 kENotImpl = static_cast<i32>(0x80004001u);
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
const char* vm_name(typed::GfxVm m) noexcept {
  switch (m) {
    case typed::GfxVm::Fail: return "Fail";
    case typed::GfxVm::Precedent: return "Precedent";
    case typed::GfxVm::AllocRange: return "AllocRange";
  }
  return "Fail";
}

} // namespace

Outcome decide(typed::GfxVm mode, std::optional<std::pair<u64, u64>> span) {
  switch (mode) {
    case typed::GfxVm::Fail:
      return Outcome{kENotImpl, std::nullopt, "UNKNOWN",
                     "no PC-derived values exist; refusing to fabricate success; output untouched"};
    case typed::GfxVm::Precedent:
      return Outcome{kSOK, std::pair<u64, u64>{PRECEDENT_MIN, PRECEDENT_MAX}, "PRECEDENT",
                     "console-layout numbers from a third-party layer (single source, max is an estimate); "
                     "NOT PC values"};
    case typed::GfxVm::AllocRange:
      if (span && span->first <= span->second) {
        return Outcome{kSOK, span, "HYPOTHESIS",
                       "range of XMemVirtualAlloc regions actually handed out (CPU VA, not a real GPU VA)"};
      }
      return Outcome{kENotImpl, std::nullopt, "UNKNOWN",
                     "alloc_range requested but no XMem regions recorded yet; output untouched"};
  }
  return Outcome{kENotImpl, std::nullopt, "UNKNOWN", ""};
}

std::vector<const char*> input_warnings(const VmConfig& c) {
  std::vector<const char*> w;
  if (c.page_table_4mb_pages > PRECEDENT_PAGE_TABLE_MAX) {
    w.push_back("page_table_4mb_pages > 33 (outside PRECEDENT clamp)");
  }
  if (c.fb_preserve_bytes > PRECEDENT_FB_PRESERVE_MAX && c.fb_preserve_bytes != 0xFFFFFFFFu) {
    w.push_back("fb_preserve_bytes > 64 MiB and != 0xFFFFFFFF (outside PRECEDENT clamp)");
  }
  if (c.pad != 0) {
    w.push_back("_pad != 0 (caller garbage; left untouched)");
  }
  return w;
}
} // namespace proxy::gfx

extern "C" proxy::gfx::i32 rtc_typed_d3d12_configure_virtual_memory_x(proxy::gfx::VmConfig* p) {
  using namespace proxy::gfx;
  const proxy::typed::Policy& pol = proxy::typed::ensure_init();
  proxy::typed::set_last_call(proxy::typed::CALL_GFX_CONFIGURE_VM);
  if (p == nullptr) {
    proxy::typed::trace("CALL typed D3D12ConfigureVirtualMemoryX a0=0x0 | E_POINTER (null config)");
    return kEPointer;
  }
  if (reinterpret_cast<usize>(p) % alignof(VmConfig) != 0) {
    proxy::typed::trace("CALL typed D3D12ConfigureVirtualMemoryX a0=" + fmt_hex(reinterpret_cast<usize>(p)) +
                 " | E_INVALIDARG (not 8-aligned)");
    return kEInvalidArg;
  }
  VmConfig cfg;
  std::memcpy(&cfg, p, sizeof(cfg));
  u8 pre[32];
  std::memcpy(pre, p, 32);
  const std::vector<const char*> warns = input_warnings(cfg);
  // Rust region_bridge is cfg(not(alloc_shim)) => None in the gfx_x DLL.
  const Outcome out = decide(pol.gfx_vm, std::nullopt);
  if (out.outputs) {
    p->min_valid_gpu_addr = out.outputs->first;
    p->max_valid_gpu_addr = out.outputs->second;
  }
  u8 post[32];
  std::memcpy(post, p, 32);
  u64 post_lo = 0;
  u64 post_hi = 0;
  std::memcpy(&post_lo, post + 16, 8);
  std::memcpy(&post_hi, post + 24, 8);
  std::string warn_join;
  for (usize i = 0; i < warns.size(); ++i) {
    if (i != 0) warn_join += "; ";
    warn_join += warns[i];
  }
  char buf[1024];
  std::snprintf(buf, sizeof(buf),
                "CALL typed D3D12ConfigureVirtualMemoryX a0=%s | in: flags=%s pt4mb=%u fb_preserve=%s "
                "pad=%s | out_pre: min=%s max=%s | policy=%s grade=%s hr=%s reason=\"%s\" warn=[%s] "
                "| out_post: min=%s max=%s | pre=%s post=%s",
                fmt_hex(reinterpret_cast<usize>(p)).c_str(), fmt_hex(cfg.flags).c_str(),
                cfg.page_table_4mb_pages, fmt_hex(cfg.fb_preserve_bytes).c_str(), fmt_hex(cfg.pad).c_str(),
                fmt_hex(cfg.min_valid_gpu_addr).c_str(), fmt_hex(cfg.max_valid_gpu_addr).c_str(),
                vm_name(pol.gfx_vm), out.grade, fmt_hex10(static_cast<u32>(out.hr)).c_str(), out.reason,
                warn_join.c_str(), fmt_hex(post_lo).c_str(), fmt_hex(post_hi).c_str(),
                proxy::typed::hex(pre, 32).c_str(), proxy::typed::hex(post, 32).c_str());
  proxy::typed::trace(buf);
  return out.hr;
}
