// R2: C++ port of proxy/crates/rtc-proxy/src/devwrap.rs (Xbox device wrapper:
// console vtable translation to PC D3D12, slot-85 placed resources, alloc2,
// dev-watch). Format strings mirror the Rust oracle (typed/substitute logs).
#include "proxy/devwrap.h"

#include "proxy/alloc_info.h"
#include "proxy/devwrap_log.h"
#include "proxy/diag_veh.h"
#include "proxy/framepace.h"
#include "proxy/heapwrap.h"
#include "proxy/null_ring.h"
#include "proxy/objwrap.h"
#include "proxy/reswrap.h"
#include "proxy/runtime.h"
#include "proxy/stop_ring.h"
#include "proxy/typed_common.h"
#include "proxy/vt_audit.h"

#include <windows.h>
#include <tlhelp32.h>

#include <algorithm>
#include <atomic>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <mutex>
#include <string>
#include <thread>
#include <tuple>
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
#ifdef E_POINTER
#undef E_POINTER
#endif
#ifdef E_FAIL
#undef E_FAIL
#endif
#ifdef E_OUTOFMEMORY
#undef E_OUTOFMEMORY
#endif

extern "C" const void* const bridge_stub_lo_tbl[];
extern "C" const void* const bridge_stub_sret_tbl[];
extern "C" const void* const bridge_stub_hi_tbl[];
extern "C" void alloc2_entry();
extern "C" usize bridge_alloc2_ret;

extern "C" usize bridge_alloc2_ret = 0;

namespace proxy::devwrap {
namespace {

inline constexpr i32 kSOK = 0;
inline constexpr i32 kENotImpl = static_cast<i32>(0x80004001u);
inline constexpr i32 kEInvalidArg = static_cast<i32>(0x80070057u);
inline constexpr i32 kENoInterface = static_cast<i32>(0x80004002u);
inline constexpr i32 kEPointer = static_cast<i32>(0x80004003u);
inline constexpr i32 kEFail = static_cast<i32>(0x80004005u);
inline constexpr i32 kEOutOfMemory = static_cast<i32>(0x8007000Eu);
inline constexpr u32 kLoadLibrarySearchSystem32 = 0x800;
inline constexpr usize kHeapWindow = 0x10000;
inline constexpr std::array<usize, 2> kSretSlots{25, 26};

const Guid kIidUnknown{0, 0, 0, {0xC0, 0, 0, 0, 0, 0, 0, 0x46}};
const Guid kIidPcDev{0x189819F1u, 0x1DB6, 0x4B57, {0xBE, 0x54, 0x18, 0x21, 0x33, 0x9B, 0x85, 0xF7}};
const Guid kIidXboxDev{0x5405C344u, 0xD457, 0x444E, {0xB4, 0xDD, 0x23, 0x66, 0xE4, 0x5A, 0xEE, 0x39}};
const Guid kIidIdxgiDevice{0x54EC77FAu, 0x1377, 0x44E6, {0x8C, 0x32, 0x88, 0xFD, 0x5F, 0x44, 0xC8, 0x4C}};
const Guid kIidPcDebug{0x344488B7u, 0x6846, 0x474B, {0xB9, 0x89, 0xF0, 0x27, 0x44, 0x82, 0x45, 0xE0}};
const Guid kIidPcInfoQueue{0x0742A90Bu, 0xC387, 0x483F, {0xB9, 0x46, 0x30, 0xA7, 0xE4, 0xE6, 0x14, 0x58}};
const Guid kIidPcQueue{0x0EC870A6u, 0x5D7E, 0x4C22, {0x8C, 0xFC, 0x5B, 0xAA, 0xE0, 0x76, 0x16, 0xED}};
const Guid kIidPcResource{0x696442BEu, 0xA72E, 0x4059, {0xBC, 0x79, 0x5B, 0x5C, 0x98, 0x04, 0x0F, 0xAD}};
const Guid kIidPcDevice3{0x81DADC15u, 0x2BAD, 0x4392, {0x93, 0xC5, 0x10, 0x13, 0x45, 0xC4, 0xAA, 0x98}};
const Guid kIidPcHeap{0x6B3B2502u, 0x6E51, 0x45B3, {0x90, 0xEE, 0x98, 0x84, 0x26, 0x5E, 0x8D, 0xF3}};
const Guid kIidPcDebug1{0xAFFAA4CAu, 0x63FE, 0x4D8E, {0xB8, 0xAD, 0x15, 0x90, 0x00, 0xAF, 0x43, 0x04}};

struct HeapProps {
  u32 ty;
  u32 cpu_page;
  u32 pool;
  u32 creation_node_mask;
  u32 visible_node_mask;
};
static_assert(sizeof(HeapProps) == 20);
inline constexpr HeapProps kSentinel{0xAAAAAAAAu, 0xAAAAAAAAu, 0xAAAAAAAAu, 0xAAAAAAAAu, 0xAAAAAAAAu};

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
std::string fmt_ptr(const void* p) { return fmt_hex(reinterpret_cast<usize>(p)); }
std::string fmt_guid(const Guid& g) {
  char buf[64];
  std::snprintf(buf, sizeof(buf), "{%08x-%04x-%04x-%02x%02x-%02x%02x%02x%02x%02x%02x}", g.d1, g.d2, g.d3,
                g.d4[0], g.d4[1], g.d4[2], g.d4[3], g.d4[4], g.d4[5], g.d4[6], g.d4[7]);
  return buf;
}
void dlog(const std::string& s) { devwrap::log(s); }
void subst_log(const std::string& s) { devwrap::diag_line(s); }

std::optional<std::string> trace_dir() {
  if (const auto v = typed::env_get("RTC_PROXY_TRACE_DIR"); v && !v->empty()) return v;
  const auto local = typed::env_get("LOCALAPPDATA");
  if (!local) return std::nullopt;
  return *local + "\\rtc\\logs";
}

void append_file_line(const std::string& path, std::string_view line) {
  FILE* f = std::fopen(path.c_str(), "ab");
  if (f == nullptr) return;
  std::fwrite(line.data(), 1, line.size(), f);
  std::fwrite("\n", 1, 1, f);
  std::fclose(f);
}

bool flag_is_on_impl(std::optional<std::string_view> v) noexcept {
  return v && *v == "1";
}

bool read_guid_text(usize p, std::string& out) noexcept {
  if (p == 0 || !devwrap::readable(p, 16)) return false;
  Guid g;
  std::memcpy(&g, reinterpret_cast<const void*>(p), sizeof(g));
  out = fmt_guid(g);
  return true;
}

std::atomic<usize> g_calls{0};
std::atomic<usize> g_nimpl_calls{0};
std::atomic<usize> g_wrapper{0};

// ---- PSO diag ring ----
constexpr usize kPsoRingLen = 8;
constexpr usize kPsoWords = 4;
struct PsoDiagRing {
  std::array<std::atomic<usize>, kPsoRingLen * kPsoWords> words{};
  std::atomic<usize> seq{0};
};
PsoDiagRing& pso_ring() {
  static PsoDiagRing* ring = [] {
    auto* r = new PsoDiagRing();
    for (auto& a : r->words) a.store(0, std::memory_order_relaxed);
    return r;
  }();
  return *ring;
}
std::atomic<usize> g_pso86_calls{0};
std::atomic<usize> g_pso57_calls{0};

void pso_diag_note(usize slot, u32 hr, u64 out_arg, u64 out_val) noexcept {
  PsoDiagRing& r = pso_ring();
  const usize n = r.seq.fetch_add(1, std::memory_order_relaxed);
  const usize base = (n % kPsoRingLen) * kPsoWords;
  r.words[base].store(slot, std::memory_order_relaxed);
  r.words[base + 1].store(hr, std::memory_order_relaxed);
  r.words[base + 2].store(static_cast<usize>(out_arg), std::memory_order_relaxed);
  r.words[base + 3].store(static_cast<usize>(out_val), std::memory_order_relaxed);
  if (slot == 86) {
    g_pso86_calls.fetch_add(1, std::memory_order_relaxed);
  } else if (slot == 57) {
    g_pso57_calls.fetch_add(1, std::memory_order_relaxed);
  }
}

bool pso_diag_constructed() noexcept {
  static std::atomic<bool> made{false};
  return made.exchange(true, std::memory_order_relaxed);
}

void dump_effective_flags_impl() {
  std::vector<std::pair<std::string, std::string>> v;
  wchar_t* env = GetEnvironmentStringsW();
  if (env != nullptr) {
    for (const wchar_t* cur = env; *cur != L'\0'; cur += std::wcslen(cur) + 1) {
      std::wstring entry(cur);
      const std::size_t eq = entry.find(L'=');
      if (eq == std::wstring::npos) continue;
      std::string key, val;
      for (wchar_t c : entry.substr(0, eq)) key.push_back(c < 128 ? static_cast<char>(c) : '?');
      for (wchar_t c : entry.substr(eq + 1)) val.push_back(c < 128 ? static_cast<char>(c) : '?');
      if (key.starts_with("RTC_")) v.emplace_back(key, val);
    }
    FreeEnvironmentStringsW(env);
  }
  std::sort(v.begin(), v.end());
  u64 hash = 0xcbf29ce484222325ull;
  for (const auto& [k, val] : v) {
    for (const unsigned char b : k) {
      hash ^= b;
      hash *= 0x100000001b3ull;
    }
    for (const unsigned char b : val) {
      hash ^= b;
      hash *= 0x100000001b3ull;
    }
    dlog("CFG " + k + "=" + val);
  }
  dlog("CFG fingerprint=" + fmt_hex(hash) + " count=" + std::to_string(v.size()));
}

u64 drain_rd64(usize a) noexcept {
  return devwrap::readable(a, 8) ? *reinterpret_cast<const u64*>(a) : ~0ULL;
}

std::string owner_name(u64 p) {
  if (p == 0 || p == ~0ULL) return "-";
  return diagveh::module_basename(static_cast<usize>(p));
}

void pso_probe_log(const std::string& line) {
  if (const auto dir = trace_dir()) {
    std::error_code ec;
    std::filesystem::create_directories(*dir, ec);
    append_file_line(*dir + "\\pso_probe.log", line);
  }
}

u64 fnv1a64(const u8* data, usize n) noexcept {
  u64 h = 0xcbf29ce484222325ull;
  for (usize i = 0; i < n; ++i) {
    h ^= data[i];
    h *= 0x100000001b3ull;
  }
  return h;
}

void pso_deserialize_probe(u64, u64 state, u64 riid, u64 out) {
  static const bool on = [] {
    const auto v = typed::env_get("RTC_PSO_DUMP");
    return v && *v == "1";
  }();
  if (!on) return;
  static std::atomic<usize> count{0};
  const usize n = count.fetch_add(1, std::memory_order_relaxed) + 1;
  constexpr usize kHdr = 0x28;
  constexpr usize kSh = 0x20;
  constexpr usize kNsh = 7;
  constexpr usize total = kHdr + kSh * kNsh;
  if (state == 0 || !devwrap::readable(static_cast<usize>(state), total)) {
    pso_probe_log("#" + std::to_string(n) + " state=" + fmt_hex(state) + " unreadable");
    return;
  }
  const auto* bytes = reinterpret_cast<const u8*>(static_cast<usize>(state));
  const auto rd = [&](usize off) {
    u64 v;
    std::memcpy(&v, bytes + off, 8);
    return v;
  };
  const u64 root = rd(0);
  const u64 packet = rd(8);
  const u64 packet_size = rd(0x10);
  const u64 meta = rd(0x18);
  const u64 meta_size = rd(0x20);
  static constexpr const char* kNames[kNsh] = {"PS", "VS", "GS", "ES", "HS", "LS", "FS"};
  pso_probe_log("#" + std::to_string(n) + " root=" + fmt_hex(root) + " packet=" + fmt_hex(packet) + "/" +
                fmt_hex(packet_size) + " meta=" + fmt_hex(meta) + "/" + fmt_hex(meta_size) +
                " out=" + fmt_hex(out) + " riid=" + fmt_hex(riid));
  for (usize i = 0; i < kNsh; ++i) {
    const usize off = kHdr + i * kSh;
    const u64 gp = rd(off);
    const u64 gp_size = rd(off + 8);
    const u64 sm = rd(off + 0x10);
    const u64 sm_size = rd(off + 0x18);
    std::string head;
    if (gp != 0 && devwrap::readable(static_cast<usize>(gp), 16)) {
      head = typed::hex(reinterpret_cast<const u8*>(static_cast<usize>(gp)), 16);
    } else {
      head = "<unreadable(" + fmt_hex(gp) + ")>";
    }
    u64 hash = 0;
    if (gp != 0 && gp_size != 0 && devwrap::readable(static_cast<usize>(gp), static_cast<usize>(gp_size))) {
      hash = fnv1a64(reinterpret_cast<const u8*>(static_cast<usize>(gp)), static_cast<usize>(gp_size));
    }
    pso_probe_log("  " + std::string(kNames[i]) + " gp=" + fmt_hex(gp) + "/" + fmt_hex(gp_size) +
                  " meta=" + fmt_hex(sm) + "/" + fmt_hex(sm_size) + " head=" + head +
                  " fnv=" + fmt_hex(hash));
    if (n == 1) {
      if (const auto dir = trace_dir()) {
        std::error_code ec;
        std::filesystem::create_directories(*dir, ec);
        if (gp != 0 && gp_size != 0 && devwrap::readable(static_cast<usize>(gp), static_cast<usize>(gp_size))) {
          FILE* f = std::fopen((*dir + "\\pso_" + kNames[i] + "_gp.bin").c_str(), "wb");
          if (f != nullptr) {
            std::fwrite(reinterpret_cast<const void*>(static_cast<usize>(gp)), 1,
                        static_cast<usize>(gp_size), f);
            std::fclose(f);
          }
        }
        if (sm != 0 && sm_size != 0 && devwrap::readable(static_cast<usize>(sm), static_cast<usize>(sm_size))) {
          FILE* f = std::fopen((*dir + "\\pso_" + kNames[i] + "_meta.bin").c_str(), "wb");
          if (f != nullptr) {
            std::fwrite(reinterpret_cast<const void*>(static_cast<usize>(sm)), 1,
                        static_cast<usize>(sm_size), f);
            std::fclose(f);
          }
        }
      }
    }
  }
  if (n == 1) {
    if (const auto dir = trace_dir()) {
      std::error_code ec;
      std::filesystem::create_directories(*dir, ec);
      const auto dump_file = [&](u64 ptr, u64 size, const char* name) {
        if (ptr == 0 || size == 0 ||
            !devwrap::readable(static_cast<usize>(ptr), static_cast<usize>(size)))
          return;
        FILE* f = std::fopen((*dir + "\\" + name).c_str(), "wb");
        if (f != nullptr) {
          std::fwrite(reinterpret_cast<const void*>(static_cast<usize>(ptr)), 1, static_cast<usize>(size),
                      f);
          std::fclose(f);
        }
      };
      dump_file(packet, packet_size, "pso_packet.bin");
      dump_file(meta, meta_size, "pso_meta.bin");
    }
  }
}

void compute_pso_probe(usize n, u64 this_, u64 desc, u64 ext_count, u64 ext, u64 iid, u64 out) {
  static const bool on = [] {
    const auto v = typed::env_get("RTC_DEV_COMPUTE_PSO_DUMP");
    return v && *v == "1";
  }();
  if (!on) return;
  constexpr usize kN = 0x40;
  std::string desc_hex;
  if (devwrap::readable(static_cast<usize>(desc), kN)) {
    desc_hex = typed::hex(reinterpret_cast<const u8*>(static_cast<usize>(desc)), kN);
  } else {
    desc_hex = "<unreadable(" + fmt_hex(desc) + ")>";
  }
  std::string iid_txt;
  if (devwrap::readable(static_cast<usize>(iid), 16)) {
    Guid g;
    std::memcpy(&g, reinterpret_cast<const void*>(static_cast<usize>(iid)), sizeof(g));
    iid_txt = fmt_guid(g);
  } else {
    iid_txt = "unreadable(" + fmt_hex(iid) + ")";
  }
  std::string ext_hex;
  if (ext != 0 && devwrap::readable(static_cast<usize>(ext), kN)) {
    ext_hex = typed::hex(reinterpret_cast<const u8*>(static_cast<usize>(ext)), kN);
  } else {
    ext_hex = fmt_hex(ext);
  }
  dlog("DEV slot=0x1f0 CreateComputePipelineStateX (#" + std::to_string(n) + ") this=" + fmt_hex(this_) +
       " desc=" + fmt_hex(desc) + " ext_count=" + std::to_string(ext_count) + " ext=" + fmt_hex(ext) +
       " iid=" + iid_txt + " out=" + fmt_hex(out) + " | desc_bytes=" + desc_hex +
       " ext_bytes=" + ext_hex +
       " note=\"console compute PSO; PC form UNKNOWN, translation not implemented\"");
}

struct DevWrap {
  const usize* vtbl;
  void* real;
  std::atomic<u32> refs;
  std::atomic<u32> freed;
};

std::array<std::atomic<usize>, SLOT_COUNT> g_vtbl{};
std::once_flag g_vtbl_once;

void release_com(void* p) noexcept {
  if (p == nullptr) return;
  const usize* vt = *reinterpret_cast<const usize* const*>(p);
  reinterpret_cast<u32 (*)(void*)>(vt[2])(p);
}
void add_ref_com(void* p) noexcept {
  if (p == nullptr) return;
  const usize* vt = *reinterpret_cast<const usize* const*>(p);
  reinterpret_cast<u32 (*)(void*)>(vt[1])(p);
}

u32 w_add_ref(void* this_) noexcept;
u32 w_release(void* this_) noexcept;
i32 w_query_interface(void* this_, const Guid* riid, void** out);

using QiFn = i32 (*)(void*, const Guid*, void**);

i32 device_reason(void* real) noexcept {
  const usize* vt = *reinterpret_cast<const usize* const*>(real);
  return reinterpret_cast<i32 (*)(void*)>(vt[37])(real);
}

void dev_create_cbv(void* this_, const void* desc, usize dest) {
  auto* w = reinterpret_cast<DevWrap*>(this_);
  if (w->real == nullptr) return;
  const usize* vt = *reinterpret_cast<const usize* const*>(w->real);
  reinterpret_cast<void (*)(void*, const void*, usize)>(vt[17])(w->real, desc, dest);
  devwrap::pso_thread::note(17, kSOK, dest);
}
void dev_create_srv(void* this_, void* res, const void* desc, usize dest) {
  auto* w = reinterpret_cast<DevWrap*>(this_);
  if (w->real == nullptr) return;
  const usize* vt = *reinterpret_cast<const usize* const*>(w->real);
  reinterpret_cast<void (*)(void*, void*, const void*, usize)>(vt[18])(w->real, res, desc, dest);
  devwrap::pso_thread::note(18, kSOK, dest);
}
void dev_create_uav(void* this_, void* res, void* counter, const void* desc, usize dest) {
  auto* w = reinterpret_cast<DevWrap*>(this_);
  if (w->real == nullptr) return;
  const usize* vt = *reinterpret_cast<const usize* const*>(w->real);
  reinterpret_cast<void (*)(void*, void*, void*, const void*, usize)>(vt[19])(w->real, res, counter, desc,
                                                                               dest);
  devwrap::pso_thread::note(19, kSOK, dest);
}

} // namespace

const char* const kDevNames[83] = {
    "QueryInterface", "AddRef", "Release", "GetPrivateData", "SetPrivateData",
    "SetPrivateDataInterface", "SetName", "GetNodeCount", "CreateCommandQueue",
    "CreateCommandAllocator", "CreateGraphicsPipelineState", "CreateComputePipelineState",
    "CreateCommandList", "CheckFeatureSupport", "CreateDescriptorHeap",
    "GetDescriptorHandleIncrementSize", "CreateRootSignature", "CreateConstantBufferView",
    "CreateShaderResourceView", "CreateUnorderedAccessView", "CreateRenderTargetView",
    "CreateDepthStencilView", "CreateSampler", "CopyDescriptors", "CopyDescriptorsSimple",
    "GetResourceAllocationInfo", "GetCustomHeapProperties", "CreateCommittedResource", "CreateHeap",
    "CreatePlacedResource", "CreateReservedResource", "CreateSharedHandle", "OpenSharedHandle",
    "OpenSharedHandleByName", "MakeResident", "Evict", "CreateFence", "GetDeviceRemovedReason",
    "GetCopyableFootprints", "CreateQueryHeap", "SetStablePowerState", "CreateCommandSignature",
    "GetResourceTiling", "GetAdapterLuid", "CreatePlacedResourceX",
    "CreateComponentPlacedResourceX", "CreatePlacedShaderResourceViewX",
    "CreatePlacedUnorderedAccessViewX", "CreateCommandQueueX", "SetDriverHintX",
    "SetHangCallbacksX", "ReportGpuHangX", "SetDebugFlagsX", "GetDebugFlagsX", "SetDebugCallbackX",
    "CreateDerivedGraphicsPipelineStateX", "SerializeGraphicsPipelineStateX",
    "DeserializeGraphicsPipelineStateX", "EnableManualGraphicsTLBInvalidationX",
    "GetDefaultMSAAParametersX", "CreateGraphicsPipelineStateX", "CreateSamplerX",
    "CreateComputePipelineStateX", "CreateDerivedComputePipelineStateX",
    "RegisterCustomFenceLocationX", "UnregisterCustomFenceLocationX",
    "SerializeComputePipelineStateX", "DeserializeComputePipelineStateX",
    "GetGpuHardwareConfigurationX", "SetDebugErrorFilterX", "CreatePlacedRawShaderResourceViewX",
    "CreatePlacedRawUnorderedAccessViewX", "SetGpuMemoryPriorityX", "CreateCommandListX",
    "RegisterPagePoolX", "UnregisterPagePoolX", "CreateCommittedResourceX",
    "CreateComponentPlacedResourceX1", "SetFrameIntervalX", "ScheduleFrameEventX",
    "WaitFrameEventX", "GetFrameStatisticsX", "CreateCounterSetX",
};

const char* slot_name(usize slot) noexcept {
  return slot < 83 ? kDevNames[slot] : "?";
}

bool flag_is_on(std::optional<std::string_view> value) noexcept {
  return value && *value == "1";
}

bool env_flag(std::initializer_list<const char*> names) noexcept {
  for (const char* n : names) {
    if (const auto v = typed::env_get(n); flag_is_on(v ? std::optional<std::string_view>(*v) : std::nullopt))
      return true;
  }
  return false;
}

std::optional<u32> console_increment(u32 kind) noexcept {
  switch (kind) {
    case 0: return 32;
    case 1: return 16;
    case 2:
    case 3: return 128;
    default: return std::nullopt;
  }
}

namespace {

bool riid_index(usize slot, usize& idx) noexcept {
  if (slot == 8 || slot == 9 || slot == 14) {
    idx = 2;
    return true;
  }
  if (slot == 36) {
    idx = 3;
    return true;
  }
  return false;
}

std::mutex g_slot_ring_mutex;
stop_ring::StopRing g_slot_ring;

} // namespace

extern "C" void bridge_dev_log_call(u32 slot, usize a0, usize a1, usize a2, usize a3) {
  const usize s = slot;
  devwrap::pc_ring_note(slot, a0, a1, a2, a3);
  const usize n = g_calls.fetch_add(1, std::memory_order_relaxed) + 1;
  const char* name = slot < 83 ? kDevNames[s] : "?";
  const usize w = g_wrapper.load(std::memory_order_relaxed);
  const bool sret = s == 25 || s == 26;
  char buf[640];
  if (sret) {
    std::snprintf(buf, sizeof(buf),
                  "DEV slot=%s off=%s %s (#%llu) SRET rcx=%s rdx=%s r8=%s r9=%s | "
                  "rcx_is_wrapper=%s rdx_is_wrapper=%s",
                  fmt_hex(s).c_str(), fmt_hex(s * 8).c_str(), name, static_cast<unsigned long long>(n),
                  fmt_hex(a0).c_str(), fmt_hex(a1).c_str(), fmt_hex(a2).c_str(), fmt_hex(a3).c_str(),
                  a0 == w ? "true" : "false", a1 == w ? "true" : "false");
  } else {
    std::snprintf(buf, sizeof(buf),
                  "DEV slot=%s off=%s %s (#%llu) rcx=%s rdx=%s r8=%s r9=%s | rcx_is_wrapper=%s",
                  fmt_hex(s).c_str(), fmt_hex(s * 8).c_str(), name, static_cast<unsigned long long>(n),
                  fmt_hex(a0).c_str(), fmt_hex(a1).c_str(), fmt_hex(a2).c_str(), fmt_hex(a3).c_str(),
                  a0 == w ? "true" : "false");
  }
  devwrap::log(buf);
  if (!sret) {
    usize idx = 0;
    if (riid_index(s, idx)) {
      const usize args[4] = {a0, a1, a2, a3};
      std::string g;
      if (read_guid_text(args[idx], g)) {
        devwrap::log("DEV slot=" + fmt_hex(s) + " riid=" + g);
      }
    }
  }
}

namespace {

void pso_probe_log2(const std::string& line) { pso_probe_log(line); }

void dump_compute_container(u32 n, const ComputeHead& head) {
  static const bool on = [] {
    const auto v = typed::env_get("RTC_DEV_COMPUTE_PSO_DUMP");
    return v && *v == "1";
  }();
  if (!on) return;
  const usize len = head.size;
  if (head.code == nullptr || len == 0 || len > 0x100000 ||
      !devwrap::readable(reinterpret_cast<usize>(head.code), len)) {
    dlog("DEV slot=0x1f0 (#" + std::to_string(n) + ") container unreadable code=" + fmt_ptr(head.code) +
         " size=" + fmt_hex(len));
    return;
  }
  const std::string head_hex = typed::hex(head.code, len < 0x20 ? len : 0x20);
  if (const auto dir = trace_dir()) {
    std::error_code ec;
    std::filesystem::create_directories(*dir, ec);
    const std::string path = *dir + "\\compute-" + std::to_string(n) + "-" + fmt_hex(len) + ".bin";
    FILE* f = std::fopen(path.c_str(), "wb");
    if (f != nullptr) {
      std::fwrite(head.code, 1, len, f);
      std::fclose(f);
    }
    dlog("DEV slot=0x1f0 (#" + std::to_string(n) + ") container dumped size=" + fmt_hex(len) + " to " +
         path + " head=" + head_hex);
  } else {
    dlog("DEV slot=0x1f0 (#" + std::to_string(n) + ") container size=" + fmt_hex(len) +
         " head=" + head_hex + " (no trace dir)");
  }
}

std::string memory_line() {
  PROCESS_MEMORY_COUNTERS pmc{};
  pmc.cb = sizeof(pmc);
  GetProcessMemoryInfo(GetCurrentProcess(), &pmc, pmc.cb);
  PERFORMANCE_INFORMATION pi{};
  pi.cb = sizeof(pi);
  const BOOL ok = GetPerformanceInfo(&pi, pi.cb);
  const u64 page = ok != 0 && pi.PageSize != 0 ? pi.PageSize : 4096;
  const u64 used = (static_cast<u64>(pi.CommitTotal) * page) >> 20;
  const u64 limit = (static_cast<u64>(pi.CommitLimit) * page) >> 20;
  char buf[256];
  std::snprintf(buf, sizeof(buf), "proc_commit=%lluMB sys_commit=%llu/%lluMB free=%lluMB",
                static_cast<unsigned long long>(pmc.PagefileUsage >> 20),
                static_cast<unsigned long long>(used), static_cast<unsigned long long>(limit),
                static_cast<unsigned long long>(limit >= used ? limit - used : 0));
  return buf;
}

struct DevWrap {
  const usize* vtbl;
  void* real;
  std::atomic<u32> refs;
  std::atomic<u32> freed;
};

void ensure_vtbl() {
  std::call_once(g_vtbl_once, [] {
    for (usize i = 0; i < SLOT_COUNT; ++i) {
      usize p = 0;
      if (i == 0) {
        p = reinterpret_cast<usize>(&w_query_interface);
      } else if (i == 1) {
        p = reinterpret_cast<usize>(&w_add_ref);
      } else if (i == 2) {
        p = reinterpret_cast<usize>(&w_release);
      } else if (i == 25) {
        p = reinterpret_cast<usize>(bridge_stub_sret_tbl[0]);
      } else if (i == 26) {
        p = reinterpret_cast<usize>(bridge_stub_sret_tbl[1]);
      } else if (i == 17 && devwrap::pso_thread::enabled()) {
        p = reinterpret_cast<usize>(&dev_create_cbv);
      } else if (i == 18 && devwrap::pso_thread::enabled()) {
        p = reinterpret_cast<usize>(&dev_create_srv);
      } else if (i == 19 && devwrap::pso_thread::enabled()) {
        p = reinterpret_cast<usize>(&dev_create_uav);
      } else if (i < PC_SLOTS) {
        p = reinterpret_cast<usize>(bridge_stub_lo_tbl[i]);
      } else {
        p = reinterpret_cast<usize>(bridge_stub_hi_tbl[i - PC_SLOTS]);
      }
      g_vtbl[i].store(p, std::memory_order_relaxed);
    }
  });
}

i32 w_query_interface(void* this_, const Guid* riid, void** out) {
  if (out == nullptr) return kEPointer;
  *out = nullptr;
  if (riid == nullptr) return kEPointer;
  const Guid g = *riid;
  if (g == kIidUnknown || g == kIidPcDev || g == kIidXboxDev) {
    w_add_ref(this_);
    *out = this_;
    dlog("DEV QueryInterface iid=" + fmt_guid(g) + " -> wrapper");
    return kSOK;
  }
  if (g == kIidIdxgiDevice) {
    auto* w = reinterpret_cast<DevWrap*>(this_);
    const usize* vt = *reinterpret_cast<const usize* const*>(w->real);
    const auto qi = reinterpret_cast<QiFn>(vt[0]);
    const i32 hr = qi(w->real, &kIidIdxgiDevice, out);
    dlog("DEV QueryInterface iid=" + fmt_guid(g) + " -> real IDXGIDevice hr=" + fmt_hex(static_cast<u32>(hr)) +
         " out=" + fmt_ptr(*out));
    return hr;
  }
  dlog("DEV QueryInterface iid=" + fmt_guid(g) + " -> E_NOINTERFACE");
  return kENoInterface;
}

u32 w_add_ref(void* this_) noexcept {
  return reinterpret_cast<DevWrap*>(this_)->refs.fetch_add(1, std::memory_order_relaxed) + 1;
}

u32 w_release(void* this_) noexcept {
  auto* w = reinterpret_cast<DevWrap*>(this_);
  const u32 prev = w->refs.fetch_sub(1, std::memory_order_relaxed);
  if (prev == 0) {
    w->refs.store(0, std::memory_order_relaxed);
    return 0;
  }
  const u32 now = prev - 1;
  if (now == 0 && w->freed.exchange(1, std::memory_order_relaxed) == 0) {
    const usize* vt = *reinterpret_cast<const usize* const*>(w->real);
    reinterpret_cast<u32 (*)(void*)>(vt[2])(w->real);
  }
  return now;
}

bool debug_layer_enabled() noexcept {
  const auto v = typed::env_get("RTC_D3D12_DEBUG");
  return v && (*v == "1" || *v == "2");
}
bool debug_breaks_cleared() noexcept {
  const auto v = typed::env_get("RTC_D3D12_DEBUG");
  return v && *v == "2";
}

void enable_debug_layer() {
  static const wchar_t kDll[] = L"d3d12.dll";
  HMODULE h = LoadLibraryExW(kDll, nullptr, kLoadLibrarySearchSystem32);
  if (h == nullptr) {
    dlog("debug layer: LoadLibraryExW(d3d12.dll) failed");
    return;
  }
  FARPROC p = GetProcAddress(h, "D3D12GetDebugInterface");
  if (p == nullptr) {
    dlog("debug layer: D3D12GetDebugInterface not found");
    return;
  }
  const auto get = reinterpret_cast<i32 (*)(const Guid*, void**)>(p);
  void* dbg = nullptr;
  const i32 hr = get(&kIidPcDebug, &dbg);
  if (hr < 0 || dbg == nullptr) {
    dlog("debug layer: D3D12GetDebugInterface hr=" + fmt_hex(static_cast<u32>(hr)) + " -> unavailable");
    return;
  }
  const usize* vt = *reinterpret_cast<const usize* const*>(dbg);
  reinterpret_cast<void (*)(void*)>(vt[3])(dbg);
  if (env_flag({"RTC_D3D12_GBV"})) {
    const Guid kIidDebug1{0xAFFAA4CAu, 0x63FE, 0x4D8E, {0xB8, 0xAD, 0x15, 0x90, 0x00, 0xAF, 0x43, 0x04}};
    void* dbg1 = nullptr;
    const auto qi = reinterpret_cast<QiFn>(vt[0]);
    if (qi(dbg, &kIidDebug1, &dbg1) >= 0 && dbg1 != nullptr) {
      const usize* v1 = *reinterpret_cast<const usize* const*>(dbg1);
      reinterpret_cast<void (*)(void*, i32)>(v1[4])(dbg1, 1);
      release_com(dbg1);
      dlog("debug layer: GPU-based validation enabled");
    } else {
      dlog("debug layer: ID3D12Debug1 unavailable");
    }
  }
  release_com(dbg);
  dlog("debug layer enabled; info queue messages are logged on a failed placement");
}

void log_info_queue(void* device, const char* tag) {
  const usize* vt = *reinterpret_cast<const usize* const*>(device);
  const auto qi = reinterpret_cast<QiFn>(vt[0]);
  void* q = nullptr;
  const i32 hr = qi(device, &kIidPcInfoQueue, &q);
  if (hr < 0 || q == nullptr) {
    subst_log(std::string("infoq ") + tag + " unavailable hr=" + fmt_hex(static_cast<u32>(hr)));
    return;
  }
  const usize* qvt = *reinterpret_cast<const usize* const*>(q);
  const auto count = reinterpret_cast<u64 (*)(void*)>(qvt[8]);
  const auto get = reinterpret_cast<i32 (*)(void*, u64, u8*, usize*)>(qvt[5]);
  const u64 total = count(q);
  subst_log(std::string("infoq ") + tag + " " + std::to_string(total) + " message(s), last 8:");
  u64 i = total > 8 ? total - 8 : 0;
  while (i < total) {
    usize size = 0;
    get(q, i, nullptr, &size);
    if (size > 0) {
      std::vector<u8> buf(size);
      if (get(q, i, buf.data(), &size) >= 0 && buf.size() >= 32) {
        const u8* p_desc = nullptr;
        usize len = 0;
        std::memcpy(&p_desc, buf.data() + 16, sizeof(p_desc));
        std::memcpy(&len, buf.data() + 24, sizeof(len));
        if (p_desc != nullptr && len > 1) {
          subst_log(std::string("infoq ") + tag + " [" + std::to_string(i) + "] " +
                    std::string(reinterpret_cast<const char*>(p_desc), len - 1));
        }
      }
    }
    ++i;
  }
  release_com(q);
}

void drain_infoq_errors(void* device) {
  if (device == nullptr || !debug_breaks_cleared() || !gpu_ring::on()) return;
  static std::atomic<usize> printed{0};
  constexpr usize kMaxSize = 0x10000;
  constexpr u64 kMaxScan = 4096;
  constexpr usize kMaxPerPoll = 32;
  constexpr usize kMaxTotal = 512;
  const usize* vt = *reinterpret_cast<const usize* const*>(device);
  const auto qi = reinterpret_cast<QiFn>(vt[0]);
  void* q = nullptr;
  if (qi(device, &kIidPcInfoQueue, &q) < 0 || q == nullptr) return;
  const usize* qvt = *reinterpret_cast<const usize* const*>(q);
  const auto count = reinterpret_cast<u64 (*)(void*)>(qvt[8]);
  const auto get = reinterpret_cast<i32 (*)(void*, u64, u8*, usize*)>(qvt[5]);
  const auto clear = reinterpret_cast<void (*)(void*)>(qvt[4]);
  u64 total = count(q);
  if (total > kMaxScan) total = kMaxScan;
  u64 i = 0;
  usize shown = 0;
  while (i < total && shown < kMaxPerPoll) {
    usize size = 0;
    if (get(q, i, nullptr, &size) >= 0 && size >= 32 && size <= kMaxSize) {
      std::vector<u8> buf(size);
      usize got = size;
      if (get(q, i, buf.data(), &got) >= 0 && got >= 32) {
        if (const auto h = parse_infoq_header(buf.data(), got < buf.size() ? got : buf.size())) {
          if (h->severity <= 1) {
            std::string text;
            if (h->desc_len > 1 && h->desc_len <= kMaxSize &&
                devwrap::readable(h->desc_ptr, h->desc_len)) {
              text.assign(reinterpret_cast<const char*>(h->desc_ptr), h->desc_len - 1);
              for (char& c : text)
                if (c == '\n' || c == '\r') c = ' ';
            } else {
              text = "<desc ptr=" + fmt_hex(h->desc_ptr) + " len=" + fmt_hex(h->desc_len) + ">";
            }
            const usize n = printed.fetch_add(1, std::memory_order_relaxed) + 1;
            if (n <= kMaxTotal) {
              typed::trace_try("INFOQ t_ms=" + std::to_string(typed::tick_ms()) +
                               " sev=" + std::to_string(h->severity) +
                               " cat=" + std::to_string(h->category) + " id=" + fmt_hex(h->id) +
                               " seq=" + std::to_string(n) + " " + text);
              ++shown;
            }
          }
        }
      }
    }
    ++i;
  }
  clear(q);
  release_com(q);
}

using CreateFn = i32 (*)(void*, u32, const Guid*, void**);
std::atomic<usize> g_real_create{0};

std::optional<CreateFn> real_create() {
  usize c = g_real_create.load(std::memory_order_relaxed);
  if (c != 0) return reinterpret_cast<CreateFn>(c);
  static const wchar_t kDll[] = L"d3d12.dll";
  HMODULE h = LoadLibraryExW(kDll, nullptr, kLoadLibrarySearchSystem32);
  if (h == nullptr) {
    dlog("LoadLibraryExW(d3d12.dll, SYSTEM32) failed");
    return std::nullopt;
  }
  FARPROC p = GetProcAddress(h, "D3D12CreateDevice");
  if (p == nullptr) {
    dlog("GetProcAddress(D3D12CreateDevice) failed");
    return std::nullopt;
  }
  c = reinterpret_cast<usize>(p);
  g_real_create.store(c, std::memory_order_relaxed);
  return reinterpret_cast<CreateFn>(c);
}

void self_test(DevWrap* w) {
  void* real = w->real;
  const usize* rvt = *reinterpret_cast<const usize* const*>(real);
  using PcFn = HeapProps* (*)(void*, HeapProps*, u32, u32);
  using ImgFn = HeapProps* (*)(HeapProps*, void*, u32, u32);
  for (u32 heap_type = 1; heap_type <= 3; ++heap_type) {
    const auto pc = reinterpret_cast<PcFn>(rvt[26]);
    HeapProps a = kSentinel;
    HeapProps* ra = pc(real, &a, 1, heap_type);
    const usize* wvt = w->vtbl;
    const auto img = reinterpret_cast<ImgFn>(wvt[26]);
    HeapProps b = kSentinel;
    HeapProps* rb = img(&b, w, 1, heap_type);
    const bool a_eq = std::memcmp(&a, &kSentinel, sizeof(a)) != 0;
    const bool ok = std::memcmp(&a, &b, sizeof(a)) == 0 && a_eq && ra == &a && rb == &b;
    auto fmt_props = [](const HeapProps& pr) {
      char buf[256];
      std::snprintf(buf, sizeof(buf), "HeapProps { ty: %u (0x%x), cpu_page: %u (0x%x), pool: %u (0x%x), creation_node_mask: %u (0x%x), visible_node_mask: %u (0x%x) }",
                    pr.ty, pr.ty, pr.cpu_page, pr.cpu_page, pr.pool, pr.pool, pr.creation_node_mask,
                    pr.creation_node_mask, pr.visible_node_mask, pr.visible_node_mask);
      return std::string(buf);
    };
    dlog("SELFTEST GetCustomHeapProperties(1," + std::to_string(heap_type) + ") pc=" + fmt_props(a) +
         " via_wrapper=" + fmt_props(b) + " -> " + (ok ? "OK" : "MISMATCH"));
  }
}

void clear_debug_breaks(void* device) {
  const usize* vt = *reinterpret_cast<const usize* const*>(device);
  const auto qi = reinterpret_cast<QiFn>(vt[0]);
  void* q = nullptr;
  if (qi(device, &kIidPcInfoQueue, &q) < 0 || q == nullptr) return;
  const usize* qvt = *reinterpret_cast<const usize* const*>(q);
  const auto set = reinterpret_cast<void (*)(void*, u32, i32)>(qvt[31]);
  set(q, 0, 0);
  set(q, 1, 0);
  release_com(q);
}

i32 create_queue_x(void* this_, const u32* desc, const Guid* iid, void** out);
i32 create_list_x(void* this_, const u32* desc, void* allocator, void* pipeline, const Guid* iid,
                  void** out);

struct QueueDescPc {
  u32 ty;
  i32 priority;
  u32 flags;
  u32 node_mask;
};
using CreateQueueFn = i32 (*)(void*, const QueueDescPc*, const Guid*, void**);

i32 create_queue_x(void* this_, const u32* desc, const Guid* iid, void** out) {
  if (desc == nullptr || out == nullptr) return kEPointer;
  *out = nullptr;
  if (!devwrap::readable(reinterpret_cast<usize>(desc), 16)) {
    dlog("DEV CreateCommandQueueX desc=" + fmt_ptr(desc) + " unreadable -> E_INVALIDARG");
    return kEInvalidArg;
  }
  const u32 d[4] = {desc[0], desc[1], desc[2], desc[3]};
  const QueueDescPc pc{d[0], 0, d[3], 1};
  const std::string asked = iid != nullptr ? fmt_guid(*iid) : "null";
  auto* w = reinterpret_cast<DevWrap*>(this_);
  const usize* vt = *reinterpret_cast<const usize* const*>(w->real);
  const auto f = reinterpret_cast<CreateQueueFn>(vt[8]);
  const i32 hr = f(w->real, &pc, &kIidPcQueue, out);
  void* raw = out != nullptr ? *out : nullptr;
  dlog("DEV CreateCommandQueueX xbox_desc=[" + std::to_string(d[0]) + "," + std::to_string(d[1]) + "," +
       std::to_string(d[2]) + "," + std::to_string(d[3]) + "] asked=" + asked +
       " -> pc_desc={ty=" + std::to_string(pc.ty) + ",prio=0,flags=" + std::to_string(pc.flags) +
       ",node=1} hr=" + fmt_hex(static_cast<u32>(hr)) + " raw=" + fmt_ptr(raw));
  if (hr >= 0 && raw != nullptr) {
    objwrap::bind_from_header(objwrap::Kind::Queue, raw);
    *out = objwrap::wrap(objwrap::Kind::Queue, raw);
  }
  return hr;
}

using CreateAllocatorFn = i32 (*)(void*, u32, const Guid*, void**);
using CreateFenceFn = i32 (*)(void*, u64, u32, const Guid*, void**);
using CreateDescriptorHeapFn = i32 (*)(void*, const u32*, const Guid*, void**);

} // namespace

std::pair<u32, u32> translate_resource_flags(u32 flags, u32 heap_flags) noexcept {
  u32 pc = flags & PC_RESOURCE_FLAGS_MASK;
  pc = drop_uav_on_depth(pc, depth_uav_xlat());
  const u32 dropped = flags & ~PC_RESOURCE_FLAGS_MASK;
  if ((heap_flags & HEAP_FLAG_SHARED_CROSS_ADAPTER) != 0) {
    pc |= RESOURCE_FLAG_ALLOW_CROSS_ADAPTER;
  } else {
    pc &= ~RESOURCE_FLAG_ALLOW_CROSS_ADAPTER;
  }
  return {pc, dropped};
}

namespace {

bool slot85_heap_cache_enabled() noexcept {
  static const bool on = [] {
    const auto v = typed::env_get("RTC_SLOT85_HEAP_CACHE");
    return v && *v == "1";
  }();
  return on;
}

void heap_cache_put(usize base, void* heap, u64 size) {
  if (base == 0 || heap == nullptr) return;
  auto& cache = heap_cache();
  std::lock_guard<std::mutex> lock(g_heap_cache_mutex);
  const CacheOp op = cache.store(base, 0, size, true);
  if (op.kind == CacheOpKind::Store) {
    add_ref_com(heap);
    cache.store(base, reinterpret_cast<usize>(heap), size, false);
    dlog("HEAP_CACHE open base=" + fmt_hex(base) + " heap=" + fmt_ptr(heap) + " size=" + fmt_hex(size) +
         " live=" + std::to_string(cache.len()));
  } else if (op.kind == CacheOpKind::Replace) {
    add_ref_com(heap);
    const CacheOp applied = cache.store(base, reinterpret_cast<usize>(heap), size, false);
    if (applied.kind == CacheOpKind::Replace) {
      release_com(reinterpret_cast<void*>(applied.old));
      dlog("HEAP_CACHE close base=" + fmt_hex(base) + " heap=" + fmt_hex(applied.old) +
           " -> open heap=" + fmt_ptr(heap) + " size=" + fmt_hex(size) +
           " live=" + std::to_string(cache.len()));
    }
  }
}

using CommitFn = i32 (*)(void*, const u8*, u32, const u8*, u32, const void*, const Guid*, void**);

std::atomic<u32> g_slot85_calls{0};
std::atomic<usize> g_reserve_windows{0};

u64 resource_gpu_va(void* res) noexcept {
  if (res == nullptr) return 0;
  const usize* vt = *reinterpret_cast<const usize* const*>(res);
  return reinterpret_cast<u64 (*)(void*)>(vt[11])(res);
}

i32 committed_from_desc(void* real, const usize* rvt, const void* desc, u32 state, const void* clear,
                        const Guid* iid, void** out, u32 n) {
  const u32* desc32 = reinterpret_cast<const u32*>(desc);
  const u32 old_flags = desc32[12];
  const auto [pc_flags, dropped] = translate_resource_flags(old_flags, 0);
  const u32 old_layout = desc32[11];
  std::array<u64, 7> d{};
  std::memcpy(d.data(), desc, 56);
  if (old_layout > 3) d[5] &= 0xFFFFFFFFull;
  d[6] = (d[6] & ~0xFFFFFFFFull) | (pc_flags & ~RESOURCE_FLAG_ALLOW_CROSS_ADAPTER);
  const u32 st = legal_ds_state(pc_flags & ~RESOURCE_FLAG_ALLOW_CROSS_ADAPTER, state_for_layout(state),
                                depth_uav_xlat());
  const u32 heap_props[5] = {1, 0, 0, 0, 0};
  const auto commit = reinterpret_cast<CommitFn>(rvt[27]);
  void* res = nullptr;
  const i32 hr = commit(real, reinterpret_cast<const u8*>(heap_props), 0,
                        reinterpret_cast<const u8*>(d.data()), st, clear, iid, &res);
  dlog("DEV slot=0x85 (#" + std::to_string(n) + ") heap-open fallback -> committed flags " +
       fmt_hex(old_flags) + " -> " + fmt_hex(pc_flags) + " (dropped " + fmt_hex(dropped) +
       ") state=" + fmt_hex(st) + " hr=" + fmt_hex(static_cast<u32>(hr)) + " res=" + fmt_ptr(res));
  if (hr >= 0 && res != nullptr) {
    *out = res;
    devwrap::pso_thread::note(133, kSOK, reinterpret_cast<u64>(reinterpret_cast<usize>(res)));
    devwrap::gpu_ring::note_fallback(reinterpret_cast<usize>(res), resource_gpu_va(res));
    reswrap::wrap_out(out, reswrap::KIND_RESOURCE);
    return kSOK;
  }
  devwrap::pso_thread::note(133, hr < 0 ? hr : kEFail, 0);
  return hr < 0 ? hr : kEFail;
}

using OpenHeapFn = i32 (*)(void*, const void*, const Guid*, void**);
using PlacedFn = i32 (*)(void*, void*, u64, const void*, u32, const void*, const Guid*, void**);

std::atomic<usize> g_section_lookup{0};
using SectionForVaFn = i32 (*)(usize, usize*, usize*);

std::optional<SectionForVaFn> section_lookup() noexcept {
  usize c = g_section_lookup.load(std::memory_order_relaxed);
  if (c == static_cast<usize>(-1)) return std::nullopt;
  if (c != 0) return reinterpret_cast<SectionForVaFn>(c);
  usize found = 0;
  HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32, GetCurrentProcessId());
  if (snap != nullptr && snap != INVALID_HANDLE_VALUE) {
    MODULEENTRY32W e{};
    e.dwSize = sizeof(e);
    BOOL ok = Module32FirstW(snap, &e);
    while (ok) {
      FARPROC p = GetProcAddress(e.hModule, "rtc_xmem_section_for_va");
      if (p != nullptr) {
        found = reinterpret_cast<usize>(p);
        break;
      }
      ok = Module32NextW(snap, &e);
    }
    CloseHandle(snap);
  }
  g_section_lookup.store(found == 0 ? static_cast<usize>(-1) : found, std::memory_order_relaxed);
  if (found == 0) return std::nullopt;
  return reinterpret_cast<SectionForVaFn>(found);
}

i32 create_placed_resource_x(void* this_, usize va, const void* desc, u32 state, const void* clear,
                             const Guid* iid, void** out) {
  devwrap::pc_ring_note(0x85, reinterpret_cast<usize>(this_), va, reinterpret_cast<usize>(desc), state);
  const u32 n = g_slot85_calls.fetch_add(1, std::memory_order_relaxed) + 1;
  subst_log("0x85 enter #" + std::to_string(n) + " va=" + fmt_hex(va));
  if (out == nullptr || !devwrap::writable(reinterpret_cast<usize>(out), sizeof(void*))) {
    dlog("DEV slot=0x85 (#" + std::to_string(n) + ") out=" + fmt_ptr(out) + " unusable -> E_POINTER");
    return kEPointer;
  }
  *out = nullptr;
  std::string asked;
  const bool asked_ok = read_guid_text(reinterpret_cast<usize>(iid), asked);
  std::string guard = "?";
  if (const auto gs = diagveh::guard_state()) {
    guard = std::to_string(gs->first) + "/" + fmt_hex(gs->second);
  }
  dlog("DEV slot=0x85 [label UNPROVEN: past the 83-entry header table; the argument shape is a "
       "placed-resource create over a VA] (#" +
       std::to_string(n) + ") this=" + fmt_ptr(this_) + " va=" + fmt_hex(va) +
       " desc=" + fmt_ptr(desc) + " state=" + fmt_hex(state) + " clear=" + fmt_ptr(clear) +
       " riid=" + (asked_ok ? asked : std::string("<unreadable>")) + " out=" + fmt_ptr(out) +
       " guard=" + guard);
  if (this_ == nullptr || desc == nullptr || iid == nullptr || !asked_ok) {
    dlog("DEV slot=0x85 (#" + std::to_string(n) + ") null/unreadable pointer argument -> E_POINTER");
    return kEPointer;
  }
  if (va == 0) {
    dlog("DEV slot=0x85 (#" + std::to_string(n) + ") va is NULL -> E_INVALIDARG");
    return kEInvalidArg;
  }
  if (!devwrap::readable(reinterpret_cast<usize>(desc), 56)) {
    dlog("DEV slot=0x85 (#" + std::to_string(n) + ") desc not readable for 56 bytes -> E_POINTER");
    return kEPointer;
  }
  {
    std::string words;
    const u32* w = reinterpret_cast<const u32*>(desc);
    for (usize i = 0; i < 14; ++i) {
      if (i != 0) words += ", ";
      char b[16];
      std::snprintf(b, sizeof(b), "%x", w[i]);
      words += b;
    }
    dlog("DEV slot=0x85 (#" + std::to_string(n) + ") desc words=[" + words + "]");
    subst_log("0x85 #" + std::to_string(n) + " desc words=[" + words + "]");
  }
  MEMORY_BASIC_INFORMATION mbi{};
  const usize got = VirtualQuery(reinterpret_cast<const void*>(va), &mbi, sizeof(mbi));
  const bool reserved_ok = slot85_reserved_ok();
  if (got == 0 || !region_state_ok(mbi.State, reserved_ok) || mbi.AllocationBase == nullptr ||
      mbi.Type == MEM_IMAGE) {
    dlog("DEV slot=0x85 (#" + std::to_string(n) + ") VirtualQuery got=" + std::to_string(got) +
         " state=" + fmt_hex(mbi.State) + " type=" + fmt_hex(mbi.Type) +
         " alloc_base=" + fmt_hex(reinterpret_cast<usize>(mbi.AllocationBase)) +
         " reserved_ok=" + (reserved_ok ? "true" : "false") + " -> E_INVALIDARG");
    devwrap::pso_thread::note(133, kEInvalidArg, 0);
    return kEInvalidArg;
  }
  if (mbi.State == MEM_RESERVE) {
    dlog("DEV slot=0x85 (#" + std::to_string(n) + ") accepted RESERVED region base=" +
         fmt_hex(reinterpret_cast<usize>(mbi.AllocationBase)) +
         " region_size=" + fmt_hex(mbi.RegionSize) + " va=" + fmt_hex(va) +
         " protect=" + fmt_hex(mbi.Protect) + " (RTC_SLOT85_RESERVED_OK=1)");
    if (reserve_commit()) {
      const auto [base, size] = commit_window(va);
      void* committed = VirtualAlloc(reinterpret_cast<void*>(base), size, MEM_COMMIT, PAGE_READWRITE);
      if (committed == nullptr) {
        dlog("DEV slot=0x85 (#" + std::to_string(n) + ") reserve commit base=" + fmt_hex(base) +
             " size=" + fmt_hex(size) + " FAILED -> E_INVALIDARG");
        devwrap::pso_thread::note(133, kEInvalidArg, 0);
        return kEInvalidArg;
      }
      const usize windows = g_reserve_windows.fetch_add(1, std::memory_order_relaxed) + 1;
      dlog("DEV slot=0x85 (#" + std::to_string(n) + ") reserve commit base=" + fmt_hex(base) +
           " size=" + fmt_hex(size) + " -> " + fmt_hex(reinterpret_cast<usize>(committed)) +
           " RESERVE_WINDOWS n=" + std::to_string(windows) + " (RTC_SLOT85_RESERVE_COMMIT=1)");
    }
  }
  const auto offset_opt = heap_offset(va, reinterpret_cast<usize>(mbi.AllocationBase));
  if (!offset_opt) return kEInvalidArg;
  const u64 offset0 = *offset_opt;
  dlog("DEV slot=0x85 (#" + std::to_string(n) + ") region alloc_base=" +
       fmt_hex(reinterpret_cast<usize>(mbi.AllocationBase)) + " region_size=" + fmt_hex(mbi.RegionSize) +
       " type=" + fmt_hex(mbi.Type) + " protect=" + fmt_hex(mbi.Protect) +
       " -> heap offset=" + fmt_hex(offset0));

  auto* w = reinterpret_cast<DevWrap*>(this_);
  void* real = w->real;
  const usize* rvt = *reinterpret_cast<const usize* const*>(real);
  const auto qi = reinterpret_cast<QiFn>(rvt[0]);
  static const Guid kIidDevice3{0x81DADC15u, 0x2BAD, 0x4392, {0x93, 0xC5, 0x10, 0x13, 0x45, 0xC4, 0xAA, 0x98}};
  void* dev3 = nullptr;
  const i32 hr_qi = qi(real, &kIidDevice3, &dev3);
  if (hr_qi < 0 || dev3 == nullptr) {
    dlog("DEV slot=0x85 (#" + std::to_string(n) + ") QueryInterface(ID3D12Device3) hr=" +
         fmt_hex(static_cast<u32>(hr_qi)) + " -> returned unchanged");
    return hr_qi < 0 ? hr_qi : kENoInterface;
  }
  const usize* d3vt = *reinterpret_cast<const usize* const*>(dev3);
  void* heap = nullptr;
  u64 heap_offset = offset0;
  bool opened = false;
  bool from_cache = false;
  static const Guid kIidHeap{0x6B3B2502u, 0x6E51, 0x45B3, {0x90, 0xEE, 0x98, 0x84, 0x26, 0x5E, 0x8D, 0xF3}};

  {
    const auto heap_env = typed::env_get("RTC_SLOT85_HEAP");
    if (heap_env && *heap_env == "section") {
      if (const auto lookup = section_lookup()) {
        usize section = 0;
        usize section_offset = 0;
        const i32 found = lookup(va, &section, &section_offset);
        subst_log("0x85 #" + std::to_string(n) + " section lookup found=" + std::to_string(found) +
                  " section=" + fmt_hex(section) + " off=" + fmt_hex(section_offset));
        if (found == 1 && section != 0) {
          const auto open_section = reinterpret_cast<OpenHeapFn>(d3vt[49]);
          const i32 hr_section = open_section(dev3, reinterpret_cast<const void*>(section), &kIidHeap, &heap);
          dlog("DEV slot=0x85 (#" + std::to_string(n) + ") OpenExistingHeapFromFileMapping section=" +
               fmt_hex(section) + " off=" + fmt_hex(section_offset) +
               " hr=" + fmt_hex(static_cast<u32>(hr_section)) + " heap=" + fmt_ptr(heap));
          subst_log("0x85 #" + std::to_string(n) + " OpenExistingHeapFromFileMapping hr=" +
                    fmt_hex(static_cast<u32>(hr_section)) + " heap=" + fmt_ptr(heap));
          if (hr_section >= 0 && heap != nullptr) {
            heap_offset = section_offset;
            opened = true;
          } else {
            release_com(dev3);
            return hr_section < 0 ? hr_section : kEFail;
          }
        } else {
          dlog("DEV slot=0x85 (#" + std::to_string(n) + ") no section for va=" + fmt_hex(va) +
               " (found=" + std::to_string(found) + "); falling back to the address heap");
        }
      } else {
        dlog("DEV slot=0x85 (#" + std::to_string(n) +
             ") section lookup symbol not found; falling back to the address heap");
      }
    }
  }

  if (!opened) {
    const usize base = reinterpret_cast<usize>(mbi.AllocationBase);
    if (slot85_heap_cache_enabled()) {
      if (const auto cached = heap_cache().get(base)) {
        if (offset0 < cached->second) {
          dlog("HEAPCACHE hit base=" + fmt_hex(base) + " heap=" + fmt_hex(cached->first) +
               " size=" + fmt_hex(cached->second) + " off=" + fmt_hex(offset0) + " (#" +
               std::to_string(n) + ")");
          heap = reinterpret_cast<void*>(cached->first);
          opened = true;
          from_cache = true;
        } else {
          dlog("HEAPCACHE miss base=" + fmt_hex(base) + " cached_size=" + fmt_hex(cached->second) +
               " off=" + fmt_hex(offset0) + " -> reopen (#" + std::to_string(n) + ")");
        }
      }
    }
  }
  if (!opened) {
    const auto open = reinterpret_cast<OpenHeapFn>(d3vt[48]);
    const i32 hr_addr = open(dev3, mbi.AllocationBase, &kIidHeap, &heap);
    dlog("DEV slot=0x85 (#" + std::to_string(n) + ") OpenExistingHeapFromAddress hr=" +
         fmt_hex(static_cast<u32>(hr_addr)) + " heap=" + fmt_ptr(heap));
    subst_log("0x85 #" + std::to_string(n) + " OpenExistingHeapFromAddress hr=" +
              fmt_hex(static_cast<u32>(hr_addr)) + " heap=" + fmt_ptr(heap));
    if (hr_addr < 0 || heap == nullptr) {
      const u32 dimension = *reinterpret_cast<const u32*>(desc);
      const bool use_fallback = fallback_applies(heap_fallback(), dimension);
      release_com(dev3);
      if (use_fallback) {
        dlog("DEV slot=0x85 (#" + std::to_string(n) + ") OpenExistingHeapFromAddress failed (hr=" +
             fmt_hex(static_cast<u32>(hr_addr)) +
             "); RTC_SLOT85_HEAP_FALLBACK -> committed resource (larp heaps precedent)");
        return committed_from_desc(real, rvt, desc, state, clear, iid, out, n);
      }
      devwrap::pso_thread::note(133, hr_addr < 0 ? hr_addr : kEFail, 0);
      return hr_addr < 0 ? hr_addr : kEFail;
    }
  }
  release_com(dev3);

  const usize* hvt = *reinterpret_cast<const usize* const*>(heap);
  const auto get_desc = reinterpret_cast<void (*)(void*, u8*)>(hvt[8]);
  u64 heap_words[6]{};
  get_desc(heap, reinterpret_cast<u8*>(heap_words));
  const u32 heap_flags = static_cast<u32>(heap_words[5]);
  const char* cache_tag = !slot85_heap_cache_enabled() ? "off" : (opened && !from_cache ? "miss" : "hit");
  if (slot85_heap_cache_enabled() && heap != nullptr) {
    heap_cache_put(reinterpret_cast<usize>(mbi.AllocationBase), heap, heap_words[0]);
  }
  {
    const auto diag_env = typed::env_get("RTC_SLOT85_DIAG");
    if (diag_env && *diag_env == "1") {
      dlog("DEV slot=0x85 (#" + std::to_string(n) + ") heap desc size=" + std::to_string(heap_words[0]) +
           " bytes (" + fmt_hex(heap_words[0]) + ") align=" + fmt_hex(heap_words[4]) +
           " flags=" + fmt_hex(heap_flags));
      subst_log("0x85 #" + std::to_string(n) + " heap size=" + fmt_hex(heap_words[0]) +
                " align=" + fmt_hex(heap_words[4]) + " flags=" + fmt_hex(heap_flags));
    }
  }

  const u32 st = translate_initial_state(state);
  if (st != state) {
    dlog("DEV slot=0x85 (#" + std::to_string(n) + ") state " + fmt_hex(state) +
         " -> COMMON (PC rejects non-COMMON at create; P-0032)");
  }
  const u32 old_flags = reinterpret_cast<const u32*>(desc)[12];
  const auto [pc_flags, dropped] = translate_resource_flags(old_flags, heap_flags);
  std::array<u64, 7> desc_copy{};
  std::memcpy(desc_copy.data(), desc, 56);
  desc_copy[6] = (desc_copy[6] & ~0xFFFFFFFFull) | pc_flags;
  if (pc_flags != old_flags) {
    dlog("DEV slot=0x85 (#" + std::to_string(n) + ") desc flags " + fmt_hex(old_flags) + " -> " +
         fmt_hex(pc_flags) + " (heap flags " + fmt_hex(heap_flags) + ", dropped " + fmt_hex(dropped) + ")");
  }
  const u32 old_layout = reinterpret_cast<const u32*>(desc)[11];
  if (old_layout > 3) {
    desc_copy[5] &= 0xFFFFFFFFull;
    dlog("DEV slot=0x85 (#" + std::to_string(n) + ") console tile layout " + fmt_hex(old_layout) +
         " -> UNKNOWN");
  }
  if (slot85_layout_swizzle() && (heap_flags & HEAP_FLAG_SHARED_CROSS_ADAPTER) != 0 && old_layout == 0 &&
      (desc_copy[0] & 0xFFFFFFFFull) != 1) {
    desc_copy[5] = (desc_copy[5] & 0xFFFFFFFFull) | (3ull << 32);
    dlog("DEV slot=0x85 (#" + std::to_string(n) +
         ") desc layout UNKNOWN -> 64KB_STANDARD_SWIZZLE (cross-adapter heap)");
    subst_log("0x85 #" + std::to_string(n) + " layout UNKNOWN -> 64KB_STANDARD_SWIZZLE");
  }
  const auto place = reinterpret_cast<PlacedFn>(rvt[29]);
  if ((desc_copy[0] & 0xFFFFFFFFull) == 1 && (heap_offset & 0xFFFFu) != 0) {
    const u64 aligned = (heap_offset + 0xFFFFu) & ~0xFFFFull;
    subst_log("0x85 #" + std::to_string(n) + " buffer offset " + fmt_hex(heap_offset) + " -> " +
              fmt_hex(aligned) + " (64 KiB placement)");
    heap_offset = aligned;
  }
  void* res = nullptr;
  const i32 hr = place(real, heap, heap_offset, desc_copy.data(), st, clear, iid, &res);
  dlog("DEV slot=0x85 (#" + std::to_string(n) + ") REAL CreatePlacedResource hr=" +
       fmt_hex(static_cast<u32>(hr)) + " res=" + fmt_ptr(res) + " off=" + fmt_hex(heap_offset));
  if (create_log_enabled()) {
    const u64 width = *reinterpret_cast<const u64*>(reinterpret_cast<const u8*>(desc) + 16);
    const u32 dim = *reinterpret_cast<const u32*>(desc);
    dlog("CREATE kind=placed n=" + std::to_string(n) + " heap=" + fmt_ptr(heap) +
         " heap_size=" + fmt_hex(heap_words[0]) + " heap_align=" + fmt_hex(heap_words[4]) +
         " heap_flags=" + fmt_hex(heap_flags) + " offset=" + fmt_hex(heap_offset) +
         " dim=" + std::to_string(dim) + " width=" + fmt_hex(width) + " desc_size=" + fmt_hex(width) +
         " flags=" + fmt_hex(pc_flags) + " state=" + fmt_hex(state) +
         " hr=" + fmt_hex(static_cast<u32>(hr)) + " cache=" + cache_tag +
         " caller=" + heapwrap::caller_desc());
  }
  const i32 reason = device_reason(w->real);
  subst_log("0x85 #" + std::to_string(n) + " CreatePlacedResource hr=" + fmt_hex(static_cast<u32>(hr)) +
            " res=" + fmt_ptr(res) + " off=" + fmt_hex(heap_offset) +
            " device_reason=" + fmt_hex(static_cast<u32>(reason)));

  if (hr < 0 || res == nullptr) {
    if (debug_layer_enabled()) log_info_queue(real, ("0x85 (#" + std::to_string(n) + ")").c_str());
    const u32 dimension = *reinterpret_cast<const u32*>(desc);
    const u32 sample_count = reinterpret_cast<const u32*>(desc)[9];
    const u64 width = *reinterpret_cast<const u64*>(reinterpret_cast<const u8*>(desc) + 16);
    const u32 height = reinterpret_cast<const u32*>(desc)[6];
    if (slot85_msaa_committed() && dimension != 1) {
      std::array<u64, 7> committed{};
      std::memcpy(committed.data(), desc, 56);
      if (old_layout > 3) committed[5] &= 0xFFFFFFFFull;
      committed[6] = (committed[6] & ~0xFFFFFFFFull) | (pc_flags & ~RESOURCE_FLAG_ALLOW_CROSS_ADAPTER);
      const u32 heap_props[5] = {1, 0, 0, 0, 0};
      const auto commit = reinterpret_cast<CommitFn>(rvt[27]);
      const u32 committed_state =
          legal_ds_state(pc_flags & ~RESOURCE_FLAG_ALLOW_CROSS_ADAPTER, state_for_layout(state),
                         depth_uav_xlat());
      if (committed_state != state_for_layout(state)) {
        dlog("DEV slot=0x85 (#" + std::to_string(n) + ") committed DS state " +
             fmt_hex(state_for_layout(state)) + " -> " + fmt_hex(committed_state) +
             " (RTC_SLOT85_DEPTH_UAV_XLAT=1)");
      }
      void* res2 = nullptr;
      const i32 hr2 = commit(real, reinterpret_cast<const u8*>(heap_props), 0,
                             reinterpret_cast<const u8*>(committed.data()), committed_state, clear, iid, &res2);
      dlog("DEV slot=0x85 (#" + std::to_string(n) + ") texture dim=" + std::to_string(dimension) + " " +
           std::to_string(width) + "x" + std::to_string(height) + " samples=" + std::to_string(sample_count) +
           " placed hr=" + fmt_hex(static_cast<u32>(hr)) + " -> committed state=" +
           fmt_hex(committed_state) + " hr=" + fmt_hex(static_cast<u32>(hr2)) + " res=" + fmt_ptr(res2));
      subst_log("0x85 #" + std::to_string(n) + " texture " + std::to_string(width) + "x" +
                std::to_string(height) + " samples=" + std::to_string(sample_count) +
                " placed hr=" + fmt_hex(static_cast<u32>(hr)) + " -> committed state=" +
                fmt_hex(committed_state) + " hr=" + fmt_hex(static_cast<u32>(hr2)) +
                " res=" + fmt_ptr(res2) + " (pool VA unused)");
      if (create_log_enabled()) {
        dlog("CREATE kind=committed n=" + std::to_string(n) + " heap=" + fmt_ptr(heap) +
             " heap_size=" + fmt_hex(heap_words[0]) + " heap_flags=" + fmt_hex(heap_flags) +
             " offset=" + fmt_hex(heap_offset) + " dim=" + std::to_string(dimension) +
             " width=" + fmt_hex(width) + " desc_size=" + fmt_hex(width) +
             " flags=" + fmt_hex(pc_flags) + " state=" + fmt_hex(committed_state) +
             " hr=" + fmt_hex(static_cast<u32>(hr2)) + " placed_hr=" + fmt_hex(static_cast<u32>(hr)) +
             " cache=" + cache_tag + " caller=" + heapwrap::caller_desc());
      }
      if (hr2 < 0 && debug_layer_enabled()) {
        log_info_queue(real, ("0x85 (#" + std::to_string(n) + ") committed texture").c_str());
      }
      if (hr2 >= 0 && res2 != nullptr) {
        subst_log("res_va committed tex res=" + fmt_ptr(res2) + " gpu=" + fmt_hex(resource_gpu_va(res2)));
        if (!from_cache) release_com(heap);
        devwrap::pso_thread::note(133, kSOK, reinterpret_cast<u64>(reinterpret_cast<usize>(res2)));
        *out = res2;
        reswrap::wrap_out(out, reswrap::KIND_RESOURCE);
        return kSOK;
      }
    }
    if (dimension != 1 && !slot85_msaa_committed()) {
      const u32 fmt = reinterpret_cast<const u32*>(desc)[8];
      const u32 flags = reinterpret_cast<const u32*>(desc)[12];
      devwrap::diag_line("0x85 (#" + std::to_string(n) + ") refused texture " + std::to_string(width) + "x" +
                         std::to_string(height) + " dim=" + std::to_string(dimension) +
                         " samples=" + std::to_string(sample_count) + " fmt=" + fmt_hex(fmt) +
                         " flags=" + fmt_hex(flags) + " layout=" + fmt_hex(old_layout) +
                         " -> honest failure (no committed fallback: would decouple pool VA)");
    }
    if (!from_cache) release_com(heap);
    devwrap::pso_thread::note(133, hr < 0 ? hr : kEFail, 0);
    return hr < 0 ? hr : kEFail;
  }

  devwrap::pso_thread::note(133, kSOK, reinterpret_cast<u64>(reinterpret_cast<usize>(res)));
  *out = res;
  reswrap::wrap_out(out, reswrap::KIND_RESOURCE);
  return kSOK;
}

} // namespace

bool depth_uav_xlat() noexcept {
  static const bool on = env_flag({"RTC_SLOT85_DEPTH_UAV_XLAT"});
  return on;
}
bool heap_fallback() noexcept {
  static const bool on = env_flag({"RTC_SLOT85_HEAP_FALLBACK"});
  return on;
}
bool slot85_reserved_ok() noexcept {
  static const bool on = env_flag({"RTC_SLOT85_RESERVED_OK"});
  return on;
}
bool reserve_commit() noexcept {
  static const bool on = env_flag({"RTC_SLOT85_RESERVE_COMMIT"});
  return on;
}
bool alloc2_no_poison() noexcept {
  static const bool on = env_flag({"RTC_ALLOC2_NO_POISON"});
  return on;
}
bool slot85_layout_swizzle() noexcept {
  static const bool on = [] {
    const auto v = typed::env_get("RTC_SLOT85_LAYOUT");
    return v && *v == "swizzle";
  }();
  return on;
}
bool slot85_msaa_committed() noexcept {
  static const bool on = [] {
    const auto v = typed::env_get("RTC_SLOT85_MSAA");
    return v && *v == "committed";
  }();
  return on;
}
bool create_log_enabled() noexcept {
  static const bool on = [] {
    const auto v = typed::env_get("RTC_DIAG_CREATE_LOG");
    return v && *v == "1";
  }();
  return on;
}
bool sampler_unbounded_enabled() noexcept {
  static const bool on = env_flag({"RTC_DEV_SAMPLER_UNBOUNDED"});
  return on;
}
bool cbv_raw_enabled() noexcept {
  static const bool on = env_flag({"RTC_DEV_CBV_RAW"});
  return on;
}
bool root_sig_diag_enabled() noexcept {
  static const bool on = env_flag({"RTC_DIAG_ROOT_SIG"});
  return on;
}
bool desc_heap_abi() noexcept {
  static const bool on = env_flag({"RTC_DESC_HEAP_ABI"});
  return on;
}
bool slot25_args() noexcept {
  static const bool on = env_flag({"RTC_SLOT25_ARGS"});
  return on;
}
bool page_pool_enabled() noexcept {
  static const bool on = env_flag({"RTC_DEV_PAGE_POOL"});
  return on;
}
bool cmdsig_dump_enabled() noexcept {
  static const bool on = env_flag({"RTC_DEV_CMDSIG_DUMP"});
  return on;
}
bool cmdsig_xlat_enabled() noexcept {
  static const bool on = env_flag({"RTC_DEV_CMDSIG_XLAT"});
  return on;
}
bool compute_pso_enabled() noexcept {
  static const bool on = env_flag({"RTC_DEV_COMPUTE_PSO"});
  return on;
}
bool compute_pso_dump_enabled() noexcept {
  static const bool on = env_flag({"RTC_DEV_COMPUTE_PSO_DUMP"});
  return on;
}
bool committed3_enabled() noexcept {
  static const bool on = env_flag({"RTC_DEV_COMMITTED3"});
  return on;
}
bool slot85_impl_enabled() noexcept {
  static const bool on = env_flag({"RTC_DEV_SLOT85_IMPL"});
  return on;
}

enum class Alloc2Mode { Off, Pc, Model };
Alloc2Mode alloc2_mode() noexcept {
  static const Alloc2Mode mode = [] {
    if (!env_flag({"RTC_DEV_ALLOC2"})) return Alloc2Mode::Off;
    const auto v = typed::env_get("RTC_DEV_ALLOC2");
    if (v && v->size() == 5) {
      std::string lower = *v;
      for (char& c : lower)
        if (c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
      if (lower == "model") return Alloc2Mode::Model;
    }
    return Alloc2Mode::Pc;
  }();
  return mode;
}
bool alloc2_enabled() noexcept { return alloc2_mode() != Alloc2Mode::Off; }

std::vector<usize> parse_skip_sizes_impl(std::string_view value) {
  std::vector<usize> out;
  usize pos = 0;
  while (pos <= value.size()) {
    const usize comma = value.find(',', pos);
    const std::string_view tok_raw =
        comma == std::string_view::npos ? value.substr(pos) : value.substr(pos, comma - pos);
    std::string_view t = tok_raw;
    while (!t.empty() && (t.front() == ' ' || t.front() == '\t')) t.remove_prefix(1);
    while (!t.empty() && (t.back() == ' ' || t.back() == '\t')) t.remove_suffix(1);
    if (!t.empty()) {
      char* end = nullptr;
      unsigned long long v = 0;
      bool ok = false;
      if (t.size() > 2 && t[0] == '0' && (t[1] == 'x' || t[1] == 'X')) {
        v = std::strtoull(std::string(t.substr(2)).c_str(), &end, 16);
        ok = end != nullptr && *end == '\0';
      } else {
        v = std::strtoull(std::string(t).c_str(), &end, 10);
        ok = end != nullptr && *end == '\0' && end != t.data();
      }
      if (ok) out.push_back(static_cast<usize>(v));
    }
    if (comma == std::string_view::npos) break;
    pos = comma + 1;
  }
  return out;
}

const std::vector<usize>& compute_pso_substitute_sizes() noexcept {
  static const std::vector<usize> sizes = [] {
    const auto v = typed::env_get("RTC_DEV_COMPUTE_PSO_SUBSTITUTE");
    return v ? parse_skip_sizes_impl(*v) : std::vector<usize>{};
  }();
  return sizes;
}

std::mutex g_last_compiled_mutex;
std::optional<std::pair<usize, std::vector<u8>>> g_last_compiled;

void trace25(const std::string& line) {
  if (!env_flag({"RTC_SLOT25_TRACE"})) return;
  if (const auto dir = trace_dir()) {
    std::error_code ec;
    std::filesystem::create_directories(*dir, ec);
    append_file_line(*dir + "\\slot25.log", line);
  }
}

void trace_alloc2(const std::string& line) {
  static const bool on = env_flag({"RTC_DEV_ALLOC2_TRACE"});
  if (!on) return;
  if (const auto dir = trace_dir()) {
    std::error_code ec;
    std::filesystem::create_directories(*dir, ec);
    append_file_line(*dir + "\\alloc2.log", line);
  }
}

std::array<u8, 64> xbox_desc_to_pc(const u8* src) noexcept {
  std::array<u8, 64> d{};
  std::memcpy(d.data(), src, 64);
  u32 flags = 0;
  std::memcpy(&flags, src + 48, 4);
  flags &= PC_RESOURCE_FLAGS_MASK;
  std::memcpy(d.data() + 48, &flags, 4);
  u32 layout = 0;
  std::memcpy(&layout, src + 44, 4);
  const u32 pc_layout = layout <= 3 ? layout : 0;
  std::memcpy(d.data() + 44, &pc_layout, 4);
  std::memset(d.data() + 52, 0, 12);
  return d;
}

using Alloc2Fn = u64* (*)(void*, u64*, u32, u32, const u8*, u8*);

extern "C" u64* bridge_get_resource_allocation_info2_x(u64* out, void* this_, u32 visible_mask, u32 count,
                                                      const u8* descs, u8* info1);

void dump_drain_ctx_impl(usize img, u32 tid, usize slot12_result) {
  const auto rd = [](usize a) { return drain_rd64(a); };
  const auto owner = [](u64 p) { return owner_name(p); };
  const u32 ridx = static_cast<u32>(rd(img + 0x75DDB74));
  const u32 widx = static_cast<u32>(rd(img + 0x75DDB78));
  typed::trace_try("DRAIN tid=" + std::to_string(tid) + " ring ridx=" + std::to_string(ridx) +
                   " widx=" + std::to_string(widx));
  for (usize k = 0; k < 2; ++k) {
    const u64 obj = rd(img + 0x75DDB60 + k * 8);
    if (obj == 0 || obj == ~0ULL) continue;
    const u64 vt = rd(static_cast<usize>(obj));
    const u64 s12 = vt == ~0ULL ? ~0ULL : rd(static_cast<usize>(vt) + 0x60);
    typed::trace_try("DRAIN ring[" + std::to_string(k) + "] obj=" + fmt_hex(obj) + " vt=" + fmt_hex(vt) +
                     " owner=" + owner(vt) + " slot12fn=" + fmt_hex(s12) + " slot12_owner=" + owner(s12));
    const usize tag = static_cast<usize>((obj >> 0x38) & 7);
    const u64 bucket = rd(img + 0x68929D0 + tag * 8);
    const u64 verified = (bucket == 0 || bucket == ~0ULL) ? 0 : rd(static_cast<usize>(bucket) + 0x10);
    const u64 vvt = verified == 0 ? 0 : rd(static_cast<usize>(verified));
    const u64 vs12 = (vvt == 0 || vvt == ~0ULL) ? ~0ULL : rd(static_cast<usize>(vvt) + 0x60);
    typed::trace_try("DRAIN ring[" + std::to_string(k) + "] tag=" + fmt_hex(tag) +
                     " bucket=" + fmt_hex(bucket) + " verified=" + fmt_hex(verified) +
                     " verified_vt=" + fmt_hex(vvt) + " owner=" + owner(vvt) +
                     " verified_slot12=" + fmt_hex(vs12) + " slot12_owner=" + owner(vs12));
    if (k == 0 && verified != 0 && verified != ~0ULL) {
      static const wchar_t kXs[] = L"d3d12_xs.dll";
      const usize base = reinterpret_cast<usize>(GetModuleHandleW(kXs));
      const u64 rva = base != 0 ? vs12 - base : ~0ULL;
      const u64 magic = rd(static_cast<usize>(verified) + 0x18);
      const u64 real = rd(static_cast<usize>(verified) + 0x08);
      const u64 auxv = rd(static_cast<usize>(verified) + 0x30);
      const u64 real_vt = (real == 0 || real == ~0ULL) ? 0 : rd(static_cast<usize>(real));
      const u64 mirror = (auxv == 0 || auxv == ~0ULL) ? ~0ULL : rd(static_cast<usize>(auxv));
      typed::trace_try("F2 verified=" + fmt_hex(verified) + " module_base=" + fmt_hex(base) +
                       " slot12_rva=" + fmt_hex(rva) + " magic=" + fmt_hex(magic) +
                       " kind=" + std::to_string(magic & 0xFF) + " real=" + fmt_hex(real) +
                       " real_vt=" + fmt_hex(real_vt) + " real_owner=" + owner(real_vt) +
                       " aux=" + fmt_hex(auxv) + " mirror=" + fmt_hex(mirror));
    }
    std::string words;
    for (const usize off : {usize{0}, usize{8}, usize{0x10}, usize{0x18}, usize{0x20}}) {
      if (!words.empty()) words += " ";
      words += "+" + fmt_hex(off) + "=" + fmt_hex(rd(static_cast<usize>(obj) + off));
    }
    typed::trace_try("DRAIN ring[" + std::to_string(k) + "] obj_words:" + words);
  }
  if (slot12_result != 0 && slot12_result != static_cast<usize>(-1)) {
    typed::trace_try("DRAIN slot12_result rdi=" + fmt_hex(slot12_result) +
                     " owner=" + owner(slot12_result) + " [rdi]=" + fmt_hex(rd(slot12_result)) +
                     " [rdi+8]=" + fmt_hex(rd(slot12_result + 8)) +
                     " [rdi+0x10]=" + fmt_hex(rd(slot12_result + 0x10)));
  }
  const u32 tidx = static_cast<u32>(rd(img + 0x75D5B50)) & 0xFFF;
  const u64 tobj = rd(img + 0x75D5B60 + static_cast<usize>(tidx) * 8);
  typed::trace_try("DRAIN table idx=" + fmt_hex(tidx) + " obj=" + fmt_hex(tobj) +
                   " owner=" + owner(tobj == 0 ? 0 : rd(static_cast<usize>(tobj))));
  typed::trace_try("DRAIN releases:[" + objwrap::release_ring_dump() + "]");
}

struct DevWrap;
i32 create_queue_x(void* this_, const u32* desc, const Guid* iid, void** out);
i32 create_list_x(void* this_, const u32* desc, void* allocator, void* pipeline, const Guid* iid,
                  void** out);

void dev_watch_start() {
  static std::atomic<u32> started{0};
  if (!gpu_ring::on() || started.exchange(1, std::memory_order_seq_cst) != 0) return;
  std::thread([] {
    i32 last = 0;
    while (true) {
      std::this_thread::sleep_for(std::chrono::milliseconds(200));
      void* dev = real_device_for_diag();
      if (dev != nullptr) drain_infoq_errors(dev);
      const i32 r = device_reason_public();
      if (r != 0 && last == 0) {
        typed::trace_try("DEVLOST t_ms=" + std::to_string(typed::tick_ms()) +
                         " reason=" + fmt_hex(static_cast<u32>(r)) + " recent_gpu:[" + gpu_ring::dump() +
                         "] execs:[" + exec_ring::dump() + "]");
        if (pc_ring_enabled()) {
          typed::trace_try("PCRING DEVLOST reason=" + fmt_hex(static_cast<u32>(r)) + " last:[" +
                           pc_ring_dump(64) + "] create:[" + pc_create_ring_dump() + "]");
        }
        if (reswrap::enabled()) {
          typed::trace_try("RESFR DEVLOST reason=" + fmt_hex(static_cast<u32>(r)) + " " +
                           reswrap::fr_dump());
        }
      }
      last = r;
      if (r != 0) {
        if (dev != nullptr) drain_infoq_errors(dev);
        break;
      }
    }
  }).detach();
}

std::mutex g_page_pools_mutex;
u64 g_page_pool_next = 0;
std::map<usize, std::pair<u64, u32>> g_page_pools;

i32 register_page_pool_x(void*, u64 address, u32 pages, usize* out) {
  if (out == nullptr || pages == 0 || address % 0x10000ull != 0) {
    subst_log("page_pool register address=" + fmt_hex(address) + " pages=" + std::to_string(pages) +
              " -> E_INVALIDARG (align 0x10000, non-zero count)");
    return kEInvalidArg;
  }
  std::lock_guard<std::mutex> lock(g_page_pools_mutex);
  const u64 handle = g_page_pool_next + 1;
  g_page_pool_next = handle;
  g_page_pools[static_cast<usize>(handle)] = {address, pages};
  *out = static_cast<usize>(handle);
  subst_log("page_pool register address=" + fmt_hex(address) + " pages=" + std::to_string(pages) +
            " -> handle=" + fmt_hex(handle) + " (recorded, not pinned)");
  return kSOK;
}

i32 unregister_page_pool_x(void*, usize handle) {
  std::lock_guard<std::mutex> lock(g_page_pools_mutex);
  const bool removed = g_page_pools.erase(handle) > 0;
  subst_log("page_pool unregister handle=" + fmt_hex(handle) + " -> " +
            (removed ? "S_OK" : "E_INVALIDARG (unknown handle)"));
  return removed ? kSOK : kEInvalidArg;
}

void hex_u32_pairs_impl(const u8* args, usize len, std::string& out) {
  for (usize i = 0; i + 8 <= len; i += 8) {
    u32 t = 0;
    u32 u = 0;
    std::memcpy(&t, args + i, 4);
    std::memcpy(&u, args + i + 4, 4);
    if (!out.empty()) out += ",";
    out += std::to_string(t) + ":" + fmt_hex(u);
  }
}

i32 create_command_signature_x(void* this_, const u8* desc, void* root, const Guid* iid, void** out) {
  static std::atomic<u32> calls{0};
  const u32 n = calls.fetch_add(1, std::memory_order_relaxed) + 1;
  const bool dump = cmdsig_dump_enabled();
  const bool xlat = cmdsig_xlat_enabled();
  std::vector<u8> owned;
  const u8* desc_ptr = desc;
  if ((dump || xlat) && desc != nullptr && devwrap::readable(reinterpret_cast<usize>(desc), 0x18)) {
    u32 byte_stride = 0;
    u32 num = 0;
    u64 arr = 0;
    u32 node = 0;
    std::memcpy(&byte_stride, desc, 4);
    std::memcpy(&num, desc + 4, 4);
    std::memcpy(&arr, desc + 8, 8);
    std::memcpy(&node, desc + 16, 4);
    if (num > 0 && num <= 16 && arr != 0 &&
        devwrap::readable(static_cast<usize>(arr), 8 * static_cast<usize>(num))) {
      const u8* args = reinterpret_cast<const u8*>(static_cast<usize>(arr));
      const usize args_len = 8 * static_cast<usize>(num);
      if (dump) {
        if (const auto dir = trace_dir()) {
          std::error_code ec;
          std::filesystem::create_directories(*dir, ec);
          std::vector<u8> blob(desc, desc + 0x18);
          blob.insert(blob.end(), args, args + args_len);
          const std::string path = *dir + "\\cmdsig-" + std::to_string(n) + ".bin";
          FILE* f = std::fopen(path.c_str(), "wb");
          if (f != nullptr) {
            std::fwrite(blob.data(), 1, blob.size(), f);
            std::fclose(f);
          }
          std::string pairs;
          hex_u32_pairs_impl(args, args_len, pairs);
          subst_log("cmdsig #" + std::to_string(n) + " byte_stride=" + std::to_string(byte_stride) +
                    " num=" + std::to_string(num) + " node=" + std::to_string(node) +
                    " root=" + fmt_ptr(root) + " args=" + pairs + " -> " + path);
        }
      }
      if (xlat) {
        std::vector<u8> new_args(args, args + args_len);
        u32 changed = 0;
        std::optional<std::pair<u32, u32>> refused;
        for (u32 i = 0; i < num; ++i) {
          u32 t = 0;
          u32 u = 0;
          std::memcpy(&t, new_args.data() + 8 * i, 4);
          std::memcpy(&u, new_args.data() + 8 * i + 4, 4);
          if (t == 105) {
            if (u == 0) {
              const u32 nt = 2;
              std::memcpy(new_args.data() + 8 * i, &nt, 4);
              ++changed;
            } else {
              refused = {t, u};
            }
          } else if (t >= 100) {
            refused = {t, u};
          }
        }
        if (refused) {
          subst_log("cmdsig #" + std::to_string(n) + " byte_stride=" + std::to_string(byte_stride) +
                    " num=" + std::to_string(num) + ": console type " + std::to_string(refused->first) +
                    " flags=" + fmt_hex(refused->second) + " has no PC form -> E_NOTIMPL (not guessed)");
          return kENotImpl;
        }
        if (changed > 0) {
          owned.assign(desc, desc + 0x18);
          owned.insert(owned.end(), new_args.begin(), new_args.end());
          const u64 new_arr = reinterpret_cast<u64>(owned.data()) + 0x18;
          std::memcpy(owned.data() + 8, &new_arr, 8);
          desc_ptr = owned.data();
          std::string pairs;
          hex_u32_pairs_impl(new_args.data(), new_args.size(), pairs);
          subst_log("cmdsig #" + std::to_string(n) + " byte_stride=" + std::to_string(byte_stride) +
                    " num=" + std::to_string(num) + ": translated " + std::to_string(changed) +
                    " DISPATCH_L2(flags=0) -> DISPATCH; args=" + pairs);
        }
      }
    }
  }
  auto* w = reinterpret_cast<DevWrap*>(this_);
  const usize* vt = *reinterpret_cast<const usize* const*>(w->real);
  const auto f = reinterpret_cast<i32 (*)(void*, const u8*, void*, const Guid*, void**)>(vt[41]);
  const i32 hr = f(w->real, desc_ptr, root, iid, out);
  if (dump || xlat) {
    subst_log("cmdsig #" + std::to_string(n) + " -> hr=" + fmt_hex(static_cast<u32>(hr)) +
              " out=" + fmt_hex(out == nullptr ? 0 : reinterpret_cast<usize>(*out)));
  }
  return hr;
}

i32 create_queue_base_x(void* this_, void* desc, const Guid* iid, void** out) {
  if (out == nullptr) return kEPointer;
  *out = nullptr;
  auto* w = reinterpret_cast<DevWrap*>(this_);
  const usize* vt = *reinterpret_cast<const usize* const*>(w->real);
  const auto f = reinterpret_cast<CreateQueueFn>(vt[8]);
  const i32 hr = f(w->real, reinterpret_cast<const QueueDescPc*>(desc), iid, out);
  void* raw = *out;
  dlog("DEV CreateCommandQueue(base) hr=" + fmt_hex(static_cast<u32>(hr)) + " raw=" + fmt_ptr(raw));
  if (hr >= 0 && raw != nullptr) {
    objwrap::bind_from_header(objwrap::Kind::Queue, raw);
    *out = objwrap::wrap(objwrap::Kind::Queue, raw);
  }
  return hr;
}

i32 create_allocator_base_x(void* this_, u32 ty, const Guid* iid, void** out) {
  if (out == nullptr) return kEPointer;
  *out = nullptr;
  auto* w = reinterpret_cast<DevWrap*>(this_);
  const usize* vt = *reinterpret_cast<const usize* const*>(w->real);
  const auto f = reinterpret_cast<CreateAllocatorFn>(vt[9]);
  const i32 hr = f(w->real, ty, iid, out);
  void* raw = *out;
  dlog("DEV CreateCommandAllocator type=" + std::to_string(ty) + " hr=" +
       fmt_hex(static_cast<u32>(hr)) + " raw=" + fmt_ptr(raw));
  if (hr >= 0 && raw != nullptr) {
    objwrap::bind_from_header(objwrap::Kind::Allocator, raw);
    void* wrapped = objwrap::wrap(objwrap::Kind::Allocator, raw);
    objwrap::set_aux(wrapped, static_cast<u64>(ty) + 1);
    *out = wrapped;
  }
  return hr;
}

i32 create_fence_x(void* this_, u64 initial, u32 flags, const Guid* iid, void** out) {
  if (out == nullptr) return kEPointer;
  *out = nullptr;
  auto* w = reinterpret_cast<DevWrap*>(this_);
  const usize* vt = *reinterpret_cast<const usize* const*>(w->real);
  const auto f = reinterpret_cast<CreateFenceFn>(vt[36]);
  const i32 hr = f(w->real, initial, flags, iid, out);
  void* raw = *out;
  dlog("DEV CreateFence initial=" + std::to_string(initial) + " flags=" + fmt_hex(flags) +
       " hr=" + fmt_hex(static_cast<u32>(hr)) + " raw=" + fmt_ptr(raw));
  if (hr >= 0 && raw != nullptr) {
    objwrap::bind_from_header(objwrap::Kind::Fence, raw);
    void* wrapped = objwrap::wrap(objwrap::Kind::Fence, raw);
    subst_log(std::string("fence wrap=") + fmt_ptr(wrapped) + " real=" + fmt_ptr(raw));
    *out = wrapped;
  }
  null_ring::note(36, hr, out != nullptr ? reinterpret_cast<usize>(*out) : 0);
  return hr;
}

i32 create_descriptor_heap_x(void* this_, const u32* desc, const Guid* iid, void** out) {
  devwrap::pc_ring_note(14, reinterpret_cast<usize>(this_), reinterpret_cast<usize>(desc),
                        reinterpret_cast<usize>(iid), reinterpret_cast<usize>(out));
  if (out == nullptr) return kEPointer;
  *out = nullptr;
  const std::string asked = iid == nullptr ? "null" : fmt_guid(*iid);
  std::optional<std::array<u32, 8>> words;
  if (desc != nullptr && devwrap::readable(reinterpret_cast<usize>(desc), 32)) {
    std::array<u32, 8> d{};
    std::memcpy(d.data(), desc, 32);
    words = d;
  }
  auto* w = reinterpret_cast<DevWrap*>(this_);
  const usize* vt = *reinterpret_cast<const usize* const*>(w->real);
  const auto f = reinterpret_cast<CreateDescriptorHeapFn>(vt[14]);
  std::array<u32, 8> pc{};
  const u32* use_desc = desc;
  if (words) {
    pc = *words;
    if (pc[0] == 0 && pc[1] > 1000000) {
      pc[1] = 1000000;
      use_desc = pc.data();
      dlog("DEV CreateDescriptorHeap clamp type=0 count " + std::to_string(words->at(1)) +
           " -> 1000000 (PC limit)");
    }
    if (pc[0] == 4) {
      subst_log("heap type=4 (console unbounded sampler) count=" + std::to_string(pc[1]) +
                " flags=" + fmt_hex(pc[2]) + " node=" + std::to_string(pc[3]));
      if (sampler_unbounded_enabled()) {
        pc[0] = 1;
        if (pc[1] == 0) pc[1] = 2048;
        use_desc = pc.data();
        subst_log("heap type=4 -> SAMPLER count=" + std::to_string(pc[1]) + " (translated)");
      }
    }
  }
  const i32 hr = f(w->real, use_desc, iid, out);
  void* raw = *out;
  if (words) {
    const std::array<u32, 8>& d = *words;
    const u64 addr = static_cast<u64>(d[4]) | (static_cast<u64>(d[5]) << 32);
    const u64 size = static_cast<u64>(d[6]) | (static_cast<u64>(d[7]) << 32);
    const u64 step = d[0] == 0 ? 32 : d[0] == 1 ? 16 : (d[0] == 2 || d[0] == 3) ? 128 : 0;
    const u64 expect = step * (d[1] > 0 ? d[1] : 1);
    dlog("DESCHEAP create type=" + std::to_string(d[0]) + " count=" + std::to_string(d[1]) +
         " flags=" + fmt_hex(d[2]) + " node=" + std::to_string(d[3]) +
         " placement_addr=" + fmt_hex(addr) + " placement_size=" + fmt_hex(size) +
         " expect=" + fmt_hex(expect) + " placed=" + (addr != 0 && size == expect ? "true" : "false") +
         " hr=" + fmt_hex(static_cast<u32>(hr)));
  }
  if (hr >= 0 && raw != nullptr) {
    const usize* hvt = *reinterpret_cast<const usize* const*>(raw);
    static const wchar_t kCore[] = L"D3D12Core.dll";
    const usize core = reinterpret_cast<usize>(GetModuleHandleW(kCore));
    dlog("DEV heap vt=" + fmt_ptr(hvt) + " core_base=" + fmt_hex(core) +
         " [8]=" + fmt_hex(hvt[8] - core) + " [9]=" + fmt_hex(hvt[9] - core) +
         " [10]=" + fmt_hex(hvt[10] - core));
    const usize console_start = 0;
    std::array<u32, 4> desc4{0, 0, 0, 0};
    if (words) desc4 = {words->at(0), words->at(1), words->at(2), words->at(3)};
    *out = heapwrap::wrap_console(raw, console_start, desc4);
    if (words) {
      const std::array<u32, 8>& d = *words;
      const u64 addr = static_cast<u64>(d[4]) | (static_cast<u64>(d[5]) << 32);
      const u64 size = static_cast<u64>(d[6]) | (static_cast<u64>(d[7]) << 32);
      const u64 step = console_increment(d[0]).value_or(0);
      const bool placed = step != 0 && addr != 0 && size == step * (d[1] > 0 ? d[1] : 1);
      if (placed) {
        void* h = *out;
        const usize cpu = heapwrap::heap_get_cpu_handle(h);
        const usize gpu = heapwrap::heap_get_gpu_handle(h);
        dlog("DESCHEAP sanity placement_addr=" + fmt_hex(addr) + " placement_size=" + fmt_hex(size) +
             " start=" + fmt_hex(console_start) + " getcpu=" + fmt_hex(cpu) +
             " getgpu=" + fmt_hex(gpu) + " cpu_eq_placement=" + (cpu == addr ? "true" : "false") +
             " gpu_eq_placement=" + (gpu == addr ? "true" : "false") +
             " cpu_eq_gpu=" + (cpu == gpu ? "true" : "false"));
      }
    }
  }
  if (words) {
    const std::array<u32, 8>& d = *words;
    dlog("DEV CreateDescriptorHeap desc=[" + fmt_hex(d[0]) + "," + fmt_hex(d[1]) + "," + fmt_hex(d[2]) +
         "," + fmt_hex(d[3]) + "," + fmt_hex(d[4]) + "," + fmt_hex(d[5]) + "," + fmt_hex(d[6]) + "," +
         fmt_hex(d[7]) + "] asked=" + asked + " hr=" + fmt_hex(static_cast<u32>(hr)) +
         " raw=" + fmt_ptr(raw));
  } else {
    dlog(std::string("DEV CreateDescriptorHeap desc=null asked=") + asked +
         " hr=" + fmt_hex(static_cast<u32>(hr)) + " raw=" + fmt_ptr(raw));
  }
  null_ring::note(14, hr, reinterpret_cast<usize>(*out));
  return hr;
}

u32 get_descriptor_increment_x(void* this_, u32 ty) {
  auto* w = reinterpret_cast<DevWrap*>(this_);
  const usize* vt = *reinterpret_cast<const usize* const*>(w->real);
  const auto f = reinterpret_cast<u32 (*)(void*, u32)>(vt[15]);
  u32 ask = ty;
  const char* note = "";
  if (ty == 4 && sampler_unbounded_enabled()) {
    ask = 1;
    note = " (console unbounded sampler -> SAMPLER)";
  }
  const u32 v = f(w->real, ask);
  subst_log("descriptor increment type=" + std::to_string(ty) + note + " -> " + std::to_string(v));
  return v;
}

i32 get_device_removed_reason_x(void* this_) {
  auto* w = reinterpret_cast<DevWrap*>(this_);
  const usize* vt = *reinterpret_cast<const usize* const*>(w->real);
  const auto f = reinterpret_cast<i32 (*)(void*)>(vt[37]);
  const i32 hr = f(w->real);
  if (hr != 0) subst_log("GetDeviceRemovedReason -> " + fmt_hex(static_cast<u32>(hr)));
  return hr;
}

i32 create_root_signature_x(void* this_, u32 node_mask, const void* blob, usize len, const Guid* iid,
                            void** out) {
  static std::atomic<u32> calls{0};
  const u32 n = calls.fetch_add(1, std::memory_order_relaxed) + 1;
  auto* w = reinterpret_cast<DevWrap*>(this_);
  const i32 reason = device_reason(w->real);
  u64 digest = 0;
  const char* note = "";
  if (blob != nullptr && len > 0 && len <= 0x10000 &&
      devwrap::readable(reinterpret_cast<usize>(blob), len)) {
    digest = fnv1a64(reinterpret_cast<const u8*>(blob), len);
  } else {
    note = " (blob unreadable)";
  }
  {
    char hexbuf[32];
    std::snprintf(hexbuf, sizeof(hexbuf), "0x%018llx", static_cast<unsigned long long>(digest));
    subst_log("root_sig #" + std::to_string(n) + " node_mask=" + fmt_hex(node_mask) +
              " len=" + fmt_hex(len) + " fnv=" + hexbuf +
              " device_reason=" + fmt_hex(static_cast<u32>(reason)) + note);
  }
  if (reason != 0) {
    if (debug_layer_enabled()) log_info_queue(w->real, ("root_sig #" + std::to_string(n)).c_str());
    if (out != nullptr) *out = nullptr;
    subst_log("root_sig #" + std::to_string(n) + " -> " + fmt_hex(static_cast<u32>(reason)) +
              " returned, not forwarded (no C++ throw)");
    return reason;
  }
  const usize* vt = *reinterpret_cast<const usize* const*>(w->real);
  const auto f = reinterpret_cast<i32 (*)(void*, u32, const void*, usize, const Guid*, void**)>(vt[16]);
  return f(w->real, node_mask, blob, len, iid, out);
}

struct CbvDesc {
  u64 location;
  u32 size;
  u32 pad;
};
struct CbvArena {
  usize res = 0;
  u64 gpu = 0;
  usize cap = 0;
  usize used = 0;
  usize map = 0;
};
inline constexpr usize kCbvArenaBytes = 16 * 1024 * 1024;

std::optional<CbvArena> cbv_arena_new(void* real, usize cap) {
  const usize* vt = *reinterpret_cast<const usize* const*>(real);
  const auto create = reinterpret_cast<CommitFn>(vt[27]);
  const HeapProps props{2, 0, 0, 1, 1};
  u8 desc[56]{};
  const u32 dim_buffer = 1;
  std::memcpy(desc + 0, &dim_buffer, 4);
  const u64 cap64 = cap;
  std::memcpy(desc + 16, &cap64, 8);
  const u32 one32 = 1;
  std::memcpy(desc + 24, &one32, 4);
  const u16 one16 = 1;
  std::memcpy(desc + 28, &one16, 2);
  std::memcpy(desc + 30, &one16, 2);
  std::memcpy(desc + 36, &one32, 4);
  const u32 layout_row = 1;
  std::memcpy(desc + 44, &layout_row, 4);
  static const Guid kIidResource{0x696442BEu, 0xA72E, 0x4059, {0xBC, 0x79, 0x5B, 0x5C, 0x98, 0x04, 0x0F, 0xAD}};
  void* res = nullptr;
  const i32 hr = create(real, reinterpret_cast<const u8*>(&props), 0, desc,
                        0xAC3u, nullptr, &kIidResource, &res);
  if (hr < 0 || res == nullptr) {
    subst_log("cbv arena create " + fmt_hex(cap) + " -> hr=" + fmt_hex(static_cast<u32>(hr)));
    return std::nullopt;
  }
  const usize* rvt = *reinterpret_cast<const usize* const*>(res);
  const auto map = reinterpret_cast<i32 (*)(void*, u32, const void*, void**)>(rvt[8]);
  const auto get_va = reinterpret_cast<u64 (*)(void*)>(rvt[11]);
  void* p = nullptr;
  const i32 mhr = map(res, 0, nullptr, &p);
  if (mhr < 0 || p == nullptr) {
    subst_log("cbv arena map -> hr=" + fmt_hex(static_cast<u32>(mhr)));
    release_com(res);
    return std::nullopt;
  }
  subst_log("cbv arena " + fmt_hex(cap) + " res=" + fmt_ptr(res) + " gpu=" + fmt_hex(get_va(res)));
  return CbvArena{reinterpret_cast<usize>(res), get_va(res), cap, 0, reinterpret_cast<usize>(p)};
}

void create_constant_buffer_view_x(void* this_, const CbvDesc* desc, usize handle) {
  static std::atomic<u32> calls{0};
  static std::mutex arenas_mutex;
  static std::vector<CbvArena> arenas;
  const u32 n = calls.fetch_add(1, std::memory_order_relaxed) + 1;
  auto* w = reinterpret_cast<DevWrap*>(this_);
  std::optional<CbvDesc> rewritten;
  if (desc != nullptr && devwrap::readable(reinterpret_cast<usize>(desc), sizeof(CbvDesc))) {
    CbvDesc d;
    std::memcpy(&d, desc, sizeof(d));
    const usize bytes = (static_cast<usize>(d.size) + 0xFF) & ~static_cast<usize>(0xFF);
    if (d.location != 0 && bytes > 0 && bytes <= 0x10000 &&
        devwrap::readable(static_cast<usize>(d.location), d.size > 0 ? d.size : 1)) {
      std::lock_guard<std::mutex> lock(arenas_mutex);
      if (arenas.empty() || arenas.back().used + bytes > arenas.back().cap) {
        if (const auto a = cbv_arena_new(w->real, kCbvArenaBytes > bytes ? kCbvArenaBytes : bytes)) {
          arenas.push_back(*a);
        }
      }
      if (!arenas.empty()) {
        CbvArena& a = arenas.back();
        const usize off = a.used;
        const usize src = d.size;
        std::memcpy(reinterpret_cast<void*>(a.map + off),
                    reinterpret_cast<const void*>(static_cast<usize>(d.location)), src);
        if (bytes > src) std::memset(reinterpret_cast<void*>(a.map + off + src), 0, bytes - src);
        a.used += bytes;
        CbvDesc nd = d;
        nd.location = a.gpu + off;
        nd.size = static_cast<u32>(bytes);
        rewritten = nd;
        subst_log("cbv #" + std::to_string(n) + " loc=" + fmt_hex(d.location) +
                  " size=" + fmt_hex(d.size) + " -> gpu=" + fmt_hex(nd.location) +
                  " size=" + fmt_hex(nd.size));
      } else {
        subst_log("cbv #" + std::to_string(n) + " loc=" + fmt_hex(d.location) +
                  " size=" + fmt_hex(d.size) + " arena unavailable -> forwarded unchanged");
      }
    } else {
      subst_log("cbv #" + std::to_string(n) + " loc=" + fmt_hex(d.location) +
                " size=" + fmt_hex(d.size) + " cpu_readable=" +
                (devwrap::readable(static_cast<usize>(d.location), 1) ? "true" : "false") +
                " -> forwarded");
    }
  }
  const usize* vt = *reinterpret_cast<const usize* const*>(w->real);
  const auto f = reinterpret_cast<void (*)(void*, const CbvDesc*, usize)>(vt[17]);
  const i32 before = device_reason(w->real);
  if (rewritten) {
    f(w->real, &*rewritten, handle);
  } else {
    f(w->real, desc, handle);
  }
  const i32 after = device_reason(w->real);
  if (before != after || after != 0) {
    subst_log("cbv #" + std::to_string(n) + " handle=" + fmt_hex(handle) + " device_reason " +
              fmt_hex(static_cast<u32>(before)) + " -> " + fmt_hex(static_cast<u32>(after)));
    if (after != 0 && debug_layer_enabled()) {
      log_info_queue(w->real, ("cbv #" + std::to_string(n)).c_str());
    }
  }
}

using CreateComputePsoFn = i32 (*)(void*, const ComputePsoPc*, const Guid*, void**);

i32 create_compute_pso_x(void* this_, const ComputeHead* desc, u32 ext_count, const u8* ext,
                         const Guid* iid, void** out) {
  devwrap::pc_ring_note(0x3E, reinterpret_cast<usize>(this_), reinterpret_cast<usize>(desc), ext_count,
                        reinterpret_cast<usize>(ext));
  static std::atomic<u32> calls{0};
  const u32 n = calls.fetch_add(1, std::memory_order_relaxed) + 1;
  if (out == nullptr) return kEPointer;
  *out = nullptr;
  if (desc == nullptr || !devwrap::readable(reinterpret_cast<usize>(desc), sizeof(ComputeHead))) {
    dlog("DEV slot=0x1f0 (#" + std::to_string(n) + ") desc=" + fmt_ptr(desc) +
         " unreadable -> E_INVALIDARG");
    return kEInvalidArg;
  }
  ComputeHead head;
  std::memcpy(&head, desc, sizeof(head));
  {
    std::string iid_txt;
    if (iid != nullptr && read_guid_text(reinterpret_cast<usize>(iid), iid_txt)) {
    } else {
      iid_txt = "<unreadable>";
    }
    dlog("DEV slot=0x1f0 CreateComputePipelineStateX (#" + std::to_string(n) + ") this=" + fmt_ptr(this_) +
         " desc=" + fmt_ptr(desc) + " root=" + fmt_ptr(head.root) + " code=" + fmt_ptr(head.code) +
         " size=" + fmt_hex(head.size) + " ext_count=" + std::to_string(ext_count) +
         " ext=" + fmt_ptr(ext) + " iid=" + iid_txt);
  }
  const auto pc_opt = compute_pso_desc(head);
  if (!pc_opt) {
    dlog("DEV slot=0x1f0 (#" + std::to_string(n) + ") null/short head root=" + fmt_ptr(head.root) +
         " code=" + fmt_ptr(head.code) + " size=" + fmt_hex(head.size) + " -> E_INVALIDARG");
    return kEInvalidArg;
  }
  ComputePsoPc pc = *pc_opt;
  if (ext_count != 0) {
    dlog("DEV slot=0x1f0 (#" + std::to_string(n) + ") ext_count=" + std::to_string(ext_count) +
         " -> E_NOTIMPL (console extension blob has no PC form)");
    return kENotImpl;
  }
  dump_compute_container(n, head);
  const std::vector<usize>& subs = compute_pso_substitute_sizes();
  const bool wanted = std::find(subs.begin(), subs.end(), head.size) != subs.end();
  if (wanted) {
    std::optional<std::pair<usize, std::vector<u8>>> cached;
    {
      std::lock_guard<std::mutex> lock(g_last_compiled_mutex);
      cached = g_last_compiled;
    }
    auto* w = reinterpret_cast<DevWrap*>(this_);
    const usize* vt = *reinterpret_cast<const usize* const*>(w->real);
    const auto f = reinterpret_cast<CreateComputePsoFn>(vt[11]);
    if (cached && cached->first == reinterpret_cast<usize>(head.root)) {
      ComputePsoPc sub{head.root, cached->second.data(), cached->second.size(), 1, nullptr, 0, 0};
      const i32 hr = f(w->real, &sub, iid, out);
      subst_log("n=" + std::to_string(n) + " size=" + fmt_hex(head.size) +
                " root=" + fmt_hex(reinterpret_cast<usize>(head.root)) +
                " cached_root=" + fmt_hex(cached->first) +
                " cached_size=" + fmt_hex(cached->second.size()) +
                " -> hr=" + fmt_hex(static_cast<u32>(hr)) + " out=" + fmt_ptr(*out));
      dlog("DEV slot=0x1f0 (#" + std::to_string(n) + ") SUBSTITUTE requested size=" + fmt_hex(head.size) +
           ": the requested pipeline is NOT created; returned a PSO built from a " +
           fmt_hex(cached->second.size()) +
           "-byte container that compiled with the same root (DIAG ONLY: a dispatch of this pipeline "
           "computes garbage) hr=" +
           fmt_hex(static_cast<u32>(hr)) + " out=" + fmt_ptr(*out));
      return hr;
    }
    if (cached) {
      subst_log("n=" + std::to_string(n) + " size=" + fmt_hex(head.size) +
                " root=" + fmt_hex(reinterpret_cast<usize>(head.root)) +
                " cached_root=" + fmt_hex(cached->first) + " -> E_NOTIMPL (root mismatch)");
      dlog("DEV slot=0x1f0 (#" + std::to_string(n) + ") SUBSTITUTE requested size=" + fmt_hex(head.size) +
           ": the last compiled container used root=" + fmt_hex(cached->first) + ", this call uses root=" +
           fmt_hex(reinterpret_cast<usize>(head.root)) + " -> E_NOTIMPL (no honest substitute)");
      return kENotImpl;
    }
    subst_log("n=" + std::to_string(n) + " size=" + fmt_hex(head.size) +
              " -> E_NOTIMPL (nothing cached)");
    dlog("DEV slot=0x1f0 (#" + std::to_string(n) + ") SUBSTITUTE requested size=" + fmt_hex(head.size) +
         ": nothing compiled yet -> E_NOTIMPL (no honest substitute)");
    return kENotImpl;
  }

  const bool mem_on = env_flag({"RTC_DEV_COMPUTE_PSO_MEM"});
  if (mem_on) {
    dlog("DEV slot=0x1f0 (#" + std::to_string(n) + ") BEFORE compile size=" + fmt_hex(head.size) + " " +
         memory_line());
  }
  auto* w = reinterpret_cast<DevWrap*>(this_);
  const usize* vt = *reinterpret_cast<const usize* const*>(w->real);
  const auto f = reinterpret_cast<CreateComputePsoFn>(vt[11]);
  const i32 hr = f(w->real, &pc, iid, out);
  if (hr >= 0 && *out != nullptr && !subs.empty() && head.size <= 0x10000) {
    std::vector<u8> bytes(head.code, head.code + head.size);
    std::lock_guard<std::mutex> lock(g_last_compiled_mutex);
    g_last_compiled = std::pair<usize, std::vector<u8>>{reinterpret_cast<usize>(head.root),
                                                        std::move(bytes)};
    gpu_ring::note_subst(reinterpret_cast<usize>(*out), head.size);
  }
  if (mem_on) {
    dlog("DEV slot=0x1f0 (#" + std::to_string(n) + ") AFTER compile hr=" +
         fmt_hex(static_cast<u32>(hr)) + " " + memory_line());
  }
  dlog("DEV slot=0x1f0 (#" + std::to_string(n) + ") -> PC CreateComputePipelineState psdesc={root=" +
       fmt_ptr(pc.root) + ", code=" + fmt_ptr(pc.code) + ", size=" + fmt_hex(pc.code_size) +
       ", node=1} hr=" + fmt_hex(static_cast<u32>(hr)) + " out=" + fmt_ptr(*out));
  return hr;
}

u64* get_resource_allocation_info_x(u64* out, void*, u32, u32 count, const u8* descs, const u8*) {
  if (out == nullptr) return out;
  ResourceDesc parsed[MAX_DESCS]{};
  const usize n = count < MAX_DESCS ? count : MAX_DESCS;
  bool ok = count > 0 && count <= MAX_DESCS;
  for (usize i = 0; i < n; ++i) {
    if (const auto d = alloc_info::resource_desc_read(descs + i * 56)) {
      parsed[i] = *d;
    } else {
      ok = false;
      break;
    }
  }
  const alloc_info::AllocInfo answer = ok ? alloc_info::for_descs(parsed, n) : alloc_info::FAILED;
  out[0] = answer.size;
  out[1] = answer.alignment;
  trace25("slot25 count=" + std::to_string(count) +
          " desc0=ResourceDesc { dimension: " + std::to_string(parsed[0].dimension) +
          ", alignment: " + std::to_string(parsed[0].alignment) +
          ", width: " + std::to_string(parsed[0].width) + ", height: " + std::to_string(parsed[0].height) +
          ", depth_or_array_size: " + std::to_string(parsed[0].depth_or_array_size) +
          ", mip_levels: " + std::to_string(parsed[0].mip_levels) +
          ", format: " + std::to_string(parsed[0].format) +
          ", sample_count: " + std::to_string(parsed[0].sample_count) +
          ", sample_quality: " + std::to_string(parsed[0].sample_quality) +
          ", layout: " + std::to_string(parsed[0].layout) + ", flags: " + std::to_string(parsed[0].flags) +
          " } -> size=" + fmt_hex(answer.size) + " align=" + fmt_hex(answer.alignment));
  return out;
}

void trace_alloc2_impl(const std::string& line) { trace_alloc2(line); }

i32 create_committed_resource_x(void* this_, const u8* heap, u32 heap_flags, const u8* desc, u32 state,
                                const void* clear, const Guid* iid, void** out) {
  devwrap::pc_ring_note(27, reinterpret_cast<usize>(this_), reinterpret_cast<usize>(heap), heap_flags,
                        reinterpret_cast<usize>(desc));
  auto* w = reinterpret_cast<DevWrap*>(this_);
  const usize* vt = *reinterpret_cast<const usize* const*>(w->real);
  const auto f = reinterpret_cast<CommitFn>(vt[27]);
  const i32 hr = f(w->real, heap, heap_flags, desc, state, clear, iid, out);
  u64 size = 0;
  u32 dim = 0;
  if (desc != nullptr && devwrap::readable(reinterpret_cast<usize>(desc), 32)) {
    std::memcpy(&dim, desc, 4);
    std::memcpy(&size, desc + 16, 8);
  }
  subst_log("CreateCommittedResource flags=" + fmt_hex(heap_flags) + " dim=" + std::to_string(dim) +
            " width=" + fmt_hex(size) + " state=" + fmt_hex(state) +
            " -> hr=" + fmt_hex(static_cast<u32>(hr)) +
            " out=" + fmt_hex(out == nullptr ? 0 : reinterpret_cast<usize>(*out)));
  if (hr >= 0 && out != nullptr && *out != nullptr) {
    subst_log("res_va committed res=" + fmt_ptr(*out) + " gpu=" + fmt_hex(resource_gpu_va(*out)));
    reswrap::wrap_out(out, reswrap::KIND_RESOURCE);
  }
  return hr;
}

i32 create_heap_x(void* this_, const u8* desc, const Guid* iid, void** out) {
  devwrap::pc_ring_note(28, reinterpret_cast<usize>(this_), reinterpret_cast<usize>(desc),
                        reinterpret_cast<usize>(iid), reinterpret_cast<usize>(out));
  auto* w = reinterpret_cast<DevWrap*>(this_);
  const usize* vt = *reinterpret_cast<const usize* const*>(w->real);
  const auto f = reinterpret_cast<i32 (*)(void*, const u8*, const Guid*, void**)>(vt[28]);
  const i32 hr = f(w->real, desc, iid, out);
  if (desc != nullptr && devwrap::readable(reinterpret_cast<usize>(desc), 48)) {
    u64 size = 0;
    u32 ty = 0;
    u32 cpu = 0;
    u32 pool = 0;
    u64 align = 0;
    u32 flags = 0;
    std::memcpy(&size, desc + 0, 8);
    std::memcpy(&ty, desc + 8, 4);
    std::memcpy(&cpu, desc + 12, 4);
    std::memcpy(&pool, desc + 16, 4);
    std::memcpy(&align, desc + 32, 8);
    std::memcpy(&flags, desc + 40, 4);
    subst_log("CreateHeap size=" + fmt_hex(size) + " type=" + std::to_string(ty) +
              " cpu=" + std::to_string(cpu) + " pool=" + std::to_string(pool) +
              " align=" + fmt_hex(align) + " flags=" + fmt_hex(flags) +
              " -> hr=" + fmt_hex(static_cast<u32>(hr)));
  } else {
    subst_log("CreateHeap desc unreadable -> hr=" + fmt_hex(static_cast<u32>(hr)));
  }
  if (hr >= 0 && out != nullptr && *out != nullptr) {
    reswrap::wrap_out(out, reswrap::KIND_HEAP);
  }
  return hr;
}

i32 create_committed3_x(void* this_, const u32* heap, u32 heap_flags, const u8* desc, u32 layout,
                        const void* clear, void* protected_, u32 castable_count, const u32*,
                        const Guid* iid, void** out) {
  devwrap::pc_ring_note(0x7F, reinterpret_cast<usize>(this_), reinterpret_cast<usize>(heap), heap_flags,
                        reinterpret_cast<usize>(desc));
  subst_log("0x3f8 enter (CreateCommittedResource3)");
  if (out == nullptr) return kEPointer;
  *out = nullptr;
  if (protected_ != nullptr || castable_count != 0) {
    dlog("DEV slot=0x3f8 protected=" + fmt_ptr(protected_) +
         " castable=" + std::to_string(castable_count) + " -> E_NOTIMPL (mapping UNKNOWN)");
    return kENotImpl;
  }
  if (!devwrap::readable(reinterpret_cast<usize>(heap), 20) ||
      !devwrap::readable(reinterpret_cast<usize>(desc), 56)) {
    dlog("DEV slot=0x3f8 unreadable heap=" + fmt_ptr(heap) + " desc=" + fmt_ptr(desc) +
         " -> E_INVALIDARG");
    return kEInvalidArg;
  }
  const u32 state = state_for_layout(layout);
  u8 pc_desc[56]{};
  std::memcpy(pc_desc, desc, 56);
  u32 console_flags = 0;
  std::memcpy(&console_flags, pc_desc + 48, 4);
  const u32 pc_flags = console_flags & PC_RESOURCE_FLAGS_MASK;
  std::memcpy(pc_desc + 48, &pc_flags, 4);
  u32 pc_heap_flags = heap_flags;
  if ((heap_flags & 0x8u) != 0) {
    pc_heap_flags &= ~0x8u;
    dlog("DEV slot=0x3f8 heap flag 0x8 (console allow-display) dropped: " + fmt_hex(heap_flags) +
         " -> " + fmt_hex(pc_heap_flags));
  }
  auto* w = reinterpret_cast<DevWrap*>(this_);
  const usize* vt = *reinterpret_cast<const usize* const*>(w->real);
  const auto f = reinterpret_cast<CommitFn>(vt[27]);
  const i32 hr = f(w->real, reinterpret_cast<const u8*>(heap), pc_heap_flags, pc_desc, state, clear, iid,
                   out);
  const u32 hw[5] = {heap[0], heap[1], heap[2], heap[3], heap[4]};
  const u32 dw[14] = {reinterpret_cast<const u32*>(desc)[0], reinterpret_cast<const u32*>(desc)[1],
                      reinterpret_cast<const u32*>(desc)[2], reinterpret_cast<const u32*>(desc)[3],
                      reinterpret_cast<const u32*>(desc)[4], reinterpret_cast<const u32*>(desc)[5],
                      reinterpret_cast<const u32*>(desc)[6], reinterpret_cast<const u32*>(desc)[7],
                      reinterpret_cast<const u32*>(desc)[8], reinterpret_cast<const u32*>(desc)[9],
                      reinterpret_cast<const u32*>(desc)[10], reinterpret_cast<const u32*>(desc)[11],
                      reinterpret_cast<const u32*>(desc)[12], reinterpret_cast<const u32*>(desc)[13]};
  dlog("DEV slot=0x3f8 layout=" + std::to_string(layout) + " -> state=" + fmt_hex(state) +
       " flags=" + fmt_hex(pc_heap_flags) + " hr=" + fmt_hex(static_cast<u32>(hr)) +
       " out=" + fmt_ptr(*out) + " | heap=[" + std::to_string(hw[0]) + ", " + std::to_string(hw[1]) +
       ", " + std::to_string(hw[2]) + ", " + std::to_string(hw[3]) + ", " + std::to_string(hw[4]) +
       "] desc14=[" + [&] {
         std::string s;
         for (int i = 0; i < 14; ++i) {
           if (i) s += ", ";
           s += fmt_hex(dw[i]);
         }
         return s;
       }() +
       "]");
  if (hr >= 0 && *out != nullptr) {
    subst_log("res_va committed3 res=" + fmt_ptr(*out) + " gpu=" + fmt_hex(resource_gpu_va(*out)));
    reswrap::wrap_out(out, reswrap::KIND_RESOURCE);
  }
  null_ring::note(0x7F, hr, reinterpret_cast<usize>(*out));
  return hr;
}

} // namespace

extern "C" u64* bridge_get_resource_allocation_info2_x(u64* out, void* this_, u32 visible_mask, u32 count,
                                                      const u8* descs, u8* info1) {
  using namespace proxy::devwrap;
  if (out == nullptr) return out;
  trace_alloc2("enter ret=" + fmt_hex(bridge_alloc2_ret) + " out=" + fmt_ptr(out) +
               " this=" + fmt_ptr(this_) + " visible=" + fmt_hex(visible_mask) +
               " count=" + std::to_string(count) + " descs=" + fmt_ptr(descs) +
               " info1=" + fmt_ptr(info1));
  const bool array_ok = count > 0 && count <= MAX_DESCS &&
                        devwrap::readable(reinterpret_cast<usize>(descs),
                                          static_cast<usize>(count) * 64);
  if (!array_ok) {
    out[0] = ~0ULL;
    out[1] = 0;
    dlog("DEV slot=0x6c alloc2 count=" + std::to_string(count) + " descs=" + fmt_ptr(descs) +
         " -> documented failure (array)");
    trace_alloc2("answer u64::MAX (description array refused)");
    devwrap::pso_thread::note(108, kEInvalidArg, static_cast<u64>(~0ULL));
    return out;
  }
  const std::string raw = typed::hex(descs, 64);
  std::array<std::array<u8, 64>, MAX_DESCS> pc_descs{};
  for (u32 i = 0; i < count; ++i) {
    pc_descs[i] = xbox_desc_to_pc(descs + static_cast<usize>(i) * 64);
  }
  const u8* pc_descs_ptr = pc_descs[0].data();
  bool pc_poisoned_flag = false;
  if (alloc2_mode() == Alloc2Mode::Pc && this_ != nullptr) {
    auto* w = reinterpret_cast<DevWrap*>(this_);
    if (w->real != nullptr) {
      const usize* vt = *reinterpret_cast<const usize* const*>(w->real);
      const auto f = reinterpret_cast<Alloc2Fn>(vt[68]);
      u64* r = f(w->real, out, visible_mask, count, pc_descs_ptr, info1);
      const u64 answer0 = out[0];
      const u64 answer1 = out[1];
      dlog("DEV slot=0x6c alloc2 pc visible=" + fmt_hex(visible_mask) +
           " count=" + std::to_string(count) + " raw=" + raw + " -> size=" + fmt_hex(answer0) +
           " align=" + fmt_hex(answer1) + " info1=" + fmt_ptr(info1));
      trace_alloc2("answer pc size=" + fmt_hex(answer0) + " align=" + fmt_hex(answer1) + " raw=" + raw);
      devwrap::pso_thread::note(108, 0x7FFFFFFF, answer0);
      if (alloc2_no_poison() && alloc2_poisoned(answer0)) {
        dlog("DEV slot=0x6c alloc2 pc POISON size=" + fmt_hex(answer0) +
             " align=" + fmt_hex(answer1) + " -> model fallback (RTC_ALLOC2_NO_POISON=1)");
        pc_poisoned_flag = true;
      } else {
        return r;
      }
    }
  }
  const usize n = count;
  std::array<alloc_info::ResourceDesc1, MAX_DESCS> parsed{};
  for (usize i = 0; i < n; ++i) {
    const auto d = alloc_info::resource_desc1_read(pc_descs_ptr + i * 64);
    if (!d) {
      out[0] = ~0ULL;
      out[1] = 0;
      trace_alloc2("answer u64::MAX (unreadable description)");
      return out;
    }
    parsed[i] = *d;
  }
  if (info1 != nullptr && !devwrap::writable(reinterpret_cast<usize>(info1), n * 24)) {
    out[0] = ~0ULL;
    out[1] = 0;
    dlog("DEV slot=0x6c alloc2 count=" + std::to_string(count) + " info1=" + fmt_ptr(info1) +
         " -> documented failure (info1)");
    trace_alloc2("answer u64::MAX (info1 not writable)");
    return out;
  }
  std::array<alloc_info::ResourceDesc, MAX_DESCS> bases{};
  for (usize i = 0; i < n; ++i) bases[i] = parsed[i].base();
  std::array<alloc_info::Placement, MAX_DESCS> places{};
  if (const auto total = alloc_info::place_descs(bases.data(), n, places.data(), n)) {
    out[0] = total->size;
    out[1] = total->alignment;
    if (info1 != nullptr) {
      for (usize i = 0; i < n; ++i) {
        const auto& p = places[i];
        auto* at = reinterpret_cast<u64*>(info1 + i * 24);
        at[0] = p.offset;
        at[1] = p.alignment;
        at[2] = p.size;
      }
    }
    dlog("DEV slot=0x6c alloc2 model visible=" + fmt_hex(visible_mask) +
         " count=" + std::to_string(count) + " raw=" + raw + " -> size=" + fmt_hex(total->size) +
         " align=" + fmt_hex(total->alignment) + " info1=" + fmt_ptr(info1) +
         " pc_poisoned=" + (pc_poisoned_flag ? "true" : "false"));
    trace_alloc2("answer model size=" + fmt_hex(total->size) + " align=" + fmt_hex(total->alignment) +
                 " raw=" + raw);
    devwrap::pso_thread::note(108, kSOK, total->size);
  } else {
    out[0] = ~0ULL;
    out[1] = 0;
    dlog("DEV slot=0x6c alloc2 model visible=" + fmt_hex(visible_mask) +
         " count=" + std::to_string(count) + " raw=" + raw +
         " -> documented failure {u64::MAX, 0}");
    trace_alloc2("answer u64::MAX (documented failure)");
    devwrap::pso_thread::note(108, kEFail, static_cast<u64>(~0ULL));
  }
  return out;
}

namespace proxy::devwrap {

extern "C" i32 bridge_high_slot_hit(u32 slot, const u64* regs, const u64* frame) {
  const usize i = slot;
  const usize n = g_nimpl_calls.fetch_add(1, std::memory_order_relaxed) + 1;
  stop_ring::RingNote ring_note;
  {
    std::lock_guard<std::mutex> lock(g_slot_ring_mutex);
    ring_note = g_slot_ring.note(static_cast<u16>(i), kENotImpl);
  }
  const char* ring_name = ring_note == stop_ring::RingNote::FirstSeen
                              ? "FirstSeen"
                              : ring_note == stop_ring::RingNote::FirstFailure
                                    ? "FirstFailure"
                                    : ring_note == stop_ring::RingNote::Routine ? "Routine" : "OutOfRange";
  dlog("DEV slot=" + fmt_hex(i) + " off=" + fmt_hex(i * 8) + " (#" + std::to_string(n) + ") rcx=" +
       fmt_hex(regs[0]) + " rdx=" + fmt_hex(regs[1]) + " r8=" + fmt_hex(regs[2]) +
       " r9=" + fmt_hex(regs[3]) + " stk0=" + fmt_hex(frame[5]) + " stk1=" + fmt_hex(frame[6]) +
       " stk2=" + fmt_hex(frame[7]) + " stk3=" + fmt_hex(frame[8]) + " ret=" + fmt_hex(frame[0]) +
       " ring=" + ring_name + " -> E_NOTIMPL (honest failure)");
  if (diag_pso_create() && (i == 10 || i == 57 || i == 62 || i == 67 || i == 86)) {
    const u64 out_arg = regs[3];
    const u64 out_val =
        (out_arg != 0 && devwrap::readable(static_cast<usize>(out_arg), 8))
            ? *reinterpret_cast<const u64*>(static_cast<usize>(out_arg))
            : ~0ULL;
    pso_diag_note(i, static_cast<u32>(kENotImpl), out_arg, out_val);
  }
  if (i == 0x3E) {
    compute_pso_probe(n, regs[0], regs[1], regs[2], regs[3], frame[5], frame[6]);
  }
  if (i == 0x56 && regs[2] != 0 && devwrap::readable(static_cast<usize>(regs[2]), 8)) {
    const usize stale = *reinterpret_cast<const usize*>(static_cast<usize>(regs[2]));
    dlog("DEV slot=0x2b0 out_stale=" + fmt_hex(stale));
  }
  if (i == 0x39) {
    if (regs[3] != 0 && devwrap::readable(static_cast<usize>(regs[3]), 8)) {
      *reinterpret_cast<usize*>(static_cast<usize>(regs[3])) = 0;
    }
    pso_deserialize_probe(regs[0], regs[1], regs[2], regs[3]);
  }
  if (pso_thread_tracked(i)) {
    devwrap::pso_thread::note(i, kENotImpl, 0);
  }
  null_ring::note(static_cast<u32>(i), kENotImpl, 0);
  return kENotImpl;
}

void dump_drain_ctx(usize img, u32 tid, usize slot12_result) { dump_drain_ctx_impl(img, tid, slot12_result); }

i32 device_reason_public() noexcept {
  const usize w = g_wrapper.load(std::memory_order_relaxed);
  if (w == 0 || typed::readable_len(w, sizeof(DevWrap)) < sizeof(DevWrap)) return 0;
  const auto* wrap = reinterpret_cast<const DevWrap*>(w);
  if (wrap->freed.load(std::memory_order_relaxed) != 0 || wrap->real == nullptr) return 0;
  return device_reason(wrap->real);
}

void* real_device_for_diag() noexcept {
  const usize w = g_wrapper.load(std::memory_order_relaxed);
  if (w == 0 || typed::readable_len(w, sizeof(DevWrap)) < sizeof(DevWrap)) return nullptr;
  const auto* wrap = reinterpret_cast<const DevWrap*>(w);
  if (wrap->freed.load(std::memory_order_relaxed) != 0) return nullptr;
  return wrap->real;
}

void install_overrides() {
  dump_effective_flags_impl();
  if (env_flag({"RTC_VT_AUDIT"})) vt_audit::enable();
  set_override(8, reinterpret_cast<usize>(&create_queue_base_x));
  set_override(9, reinterpret_cast<usize>(&create_allocator_base_x));
  if (desc_heap_abi()) {
    set_override(14, reinterpret_cast<usize>(&create_descriptor_heap_x));
    if (slot25_args()) {
      set_override(25, reinterpret_cast<usize>(&get_resource_allocation_info_x));
    }
  }
  set_override(36, reinterpret_cast<usize>(&create_fence_x));
  set_override(41, reinterpret_cast<usize>(&create_command_signature_x));
  set_override(37, reinterpret_cast<usize>(&get_device_removed_reason_x));
  if (cbv_raw_enabled()) {
    set_override(17, reinterpret_cast<usize>(&create_constant_buffer_view_x));
  }
  if (root_sig_diag_enabled()) {
    set_override(16, reinterpret_cast<usize>(&create_root_signature_x));
  }
  set_override(15, reinterpret_cast<usize>(&get_descriptor_increment_x));
  set_override(28, reinterpret_cast<usize>(&create_heap_x));
  set_override(27, reinterpret_cast<usize>(&create_committed_resource_x));
  if (page_pool_enabled()) {
    set_override(0x250 / 8, reinterpret_cast<usize>(&register_page_pool_x));
    set_override(0x258 / 8, reinterpret_cast<usize>(&unregister_page_pool_x));
  }
  set_override(48, reinterpret_cast<usize>(&create_queue_x));
  set_override(73, reinterpret_cast<usize>(&create_list_x));
  if (slot85_impl_enabled()) {
    set_override(SLOT_85, reinterpret_cast<usize>(&create_placed_resource_x));
  }
  if (committed3_enabled()) {
    set_override(0x7F, reinterpret_cast<usize>(&create_committed3_x));
  }
  if (alloc2_enabled()) {
    set_override(0x6C, reinterpret_cast<usize>(&alloc2_entry));
  }
  if (compute_pso_enabled()) {
    set_override(SLOT_COMPUTE_PSO, reinterpret_cast<usize>(&create_compute_pso_x));
  }
  framepace::install([](usize slot, usize fn) { set_override(slot, fn); });
}

i32 d3d12_xbox_create_device(void* adapter, const void* params, const Guid* iid, void** out) {
  ensure_vtbl();
  install_overrides();
  dlog("D3D12XboxCreateDevice adapter=" + fmt_ptr(adapter) + " params=" + fmt_ptr(params) +
       " iid=" + (iid != nullptr ? fmt_guid(*iid) : std::string("null")) + " out=" + fmt_ptr(out));
  if (out == nullptr || iid == nullptr) return kEPointer;
  *out = nullptr;
  const Guid g = *iid;
  if (!(g == kIidXboxDev || g == kIidPcDev || g == kIidUnknown)) {
    dlog("create: unexpected iid -> E_NOINTERFACE");
    return kENoInterface;
  }
  const auto create = real_create();
  if (!create) return kEFail;
  if (debug_layer_enabled()) enable_debug_layer();
  void* real = nullptr;
  const i32 hr = (*create)(nullptr, FEATURE_LEVEL_12_0, &kIidPcDev, &real);
  dlog("REAL D3D12CreateDevice level=" + fmt_hex(FEATURE_LEVEL_12_0) + " dev=" + fmt_ptr(real) +
       " -> " + fmt_hex(static_cast<u32>(hr)));
  if (hr < 0 || real == nullptr) return hr < 0 ? hr : kEFail;
  if (debug_breaks_cleared()) {
    clear_debug_breaks(real);
    subst_log("debug layer on; CORRUPTION/ERROR breaks cleared");
  }
  auto* w = new DevWrap();
  w->vtbl = g_vtbl.data();
  w->real = real;
  w->refs.store(1, std::memory_order_relaxed);
  w->freed.store(0, std::memory_order_relaxed);
  g_wrapper.store(reinterpret_cast<usize>(w), std::memory_order_relaxed);
  dev_watch_start();
  dlog("wrapper=" + fmt_ptr(w) + " real=" + fmt_ptr(real) + " vtbl=" + fmt_ptr(g_vtbl.data()) +
       " (160 slots)");
  vt_audit::register_kind(reinterpret_cast<usize>(w), reinterpret_cast<usize>(real), "DEV");
  vt_audit::audit("DEV", reinterpret_cast<usize>(w), g_vtbl.data(), SLOT_COUNT);
  self_test(w);
  *out = w;
  return kSOK;
}

} // namespace proxy::devwrap

