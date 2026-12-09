// R2: C++ port of proxy/crates/rtc-proxy/src/typed_common.rs (the shared
// typed-log sink, env policies, ledger and memory predicates).
#include "proxy/typed_common.h"

#include "proxy/diag_veh.h"

#include <windows.h>

#include <array>
#include <atomic>
#include <cstdio>
#include <cstring>
#include <mutex>

namespace proxy::typed {
namespace {

std::atomic<u32> g_last_call{CALL_NONE};

// The SDK MEMORY_BASIC_INFORMATION is 48 bytes on x64 and layout-identical
// to the Rust Mbi mirror.
static_assert(sizeof(MEMORY_BASIC_INFORMATION) == 48);

bool protect_readable(u32 protect) noexcept {
  return (protect & 0x101u) == 0 && (protect & 0xEEu) != 0;
}

usize walk_regions(usize addr, usize want, bool writable) noexcept {
  if (addr == 0 || want == 0) return 0;
  usize got = 0;
  usize cur = addr;
  while (got < want) {
    MEMORY_BASIC_INFORMATION m{};
    const usize r = VirtualQuery(reinterpret_cast<const void*>(cur), &m, sizeof(m));
    if (r == 0) break;
    const bool ok = writable ? (m.State == 0x1000u && writable_protect(m.Protect))
                             : (m.State == 0x1000u && protect_readable(m.Protect));
    if (!ok) break;
    const usize end = reinterpret_cast<usize>(m.BaseAddress) + m.RegionSize;
    if (end <= cur) break;
    const usize take = (want - got) < (end - cur) ? (want - got) : (end - cur);
    got += take;
    cur += take;
  }
  return got;
}

std::mutex g_sink_mutex;
FILE* g_sink = nullptr;
bool g_sink_tried = false;

void open_sink_locked() {
  if (g_sink_tried) return;
  g_sink_tried = true;
  char path[MAX_PATH];
  if (const char* env = std::getenv("RTC_TYPED_TRACE"); env != nullptr && env[0] != '\0') {
    std::snprintf(path, sizeof(path), "%s", env);
  } else {
    char tmp[MAX_PATH];
    const u32 n = GetTempPathA(MAX_PATH, tmp);
    if (n == 0 || n >= MAX_PATH) return;
    std::snprintf(path, sizeof(path), "%src-typed-%lu.log", tmp, GetCurrentProcessId());
  }
  g_sink = std::fopen(path, "ab");
}

void emit_locked(std::string_view line) {
  open_sink_locked();
  if (g_sink != nullptr) {
    std::fwrite(line.data(), 1, line.size(), g_sink);
    std::fwrite("\n", 1, 1, g_sink);
    std::fflush(g_sink);
  }
}

std::mutex g_ledger_mutex;
Ledger g_ledger;

std::string policy_debug(const Policy& p) {
  const char* page = p.page64k == Page64k::Strip ? "Strip" : "Reject";
  const char* flags = p.xmem_flags == XmemFlagsMode::Log ? "Log" : "Precedent";
  const char* vm = p.gfx_vm == GfxVm::Fail ? "Fail" : (p.gfx_vm == GfxVm::Precedent ? "Precedent" : "AllocRange");
  char buf[160];
  std::snprintf(buf, sizeof(buf), "Policy { page64k: %s, xmem_flags: %s, gfx_vm: %s, veh: %s }", page,
                flags, vm, p.veh ? "true" : "false");
  return buf;
}

const char* device_mode_name(DeviceMode m) noexcept {
  switch (m) {
    case DeviceMode::Fail: return "Fail";
    case DeviceMode::FailNull: return "FailNull";
    case DeviceMode::Tripwire: return "Tripwire";
    case DeviceMode::TripwireLog: return "TripwireLog";
    case DeviceMode::Real: return "Real";
  }
  return "Fail";
}

std::string rq5_debug(const Rq5Policy& p) {
  char buf[256];
  std::snprintf(buf, sizeof(buf),
                "Rq5Policy { gfx_device: %s, veh_bytes: %s, veh_uef: %s, cpp_throw: %s, oneshot: %s, "
                "fault_ctx: %s, break_ctx: %s }",
                device_mode_name(p.gfx_device), p.veh_bytes ? "true" : "false",
                p.veh_uef ? "true" : "false", p.cpp_throw ? "true" : "false",
                p.oneshot ? "true" : "false", p.fault_ctx ? "true" : "false",
                p.break_ctx ? "true" : "false");
  return buf;
}

} // namespace

const char* call_name(u32 id) noexcept {
  switch (id) {
    case CALL_XMEM_VIRTUAL_ALLOC: return "XMemVirtualAlloc";
    case CALL_GFX_CONFIGURE_VM: return "D3D12ConfigureVirtualMemoryX";
    case CALL_GFX_CREATE_DEVICE: return "D3D12XboxCreateDevice";
    case CALL_XMEM_MAP_PHYSICAL_PAGES: return "XMemMapPhysicalPages";
    case CALL_XMEM_MAP_PHYSICAL_PAGES_SCATTER: return "XMemMapPhysicalPagesScatter";
    case CALL_XMEM_ALLOCATE_PHYSICAL_PAGES: return "XMemAllocatePhysicalPages";
    case CALL_XMEM_TRANSFER_MEMORY: return "XMemTransferMemory";
    case CALL_TRIPWIRE: return "TRIPWIRE(vtable)";
    case CALL_GFX_ROOT_SIG: return "D3D12SerializeVersionedRootSignature";
    case CALL_XG_TEX_COMPUTER: return "XGCreateTextureComputer";
    default: return "none";
  }
}

const char* last_call_name() noexcept { return call_name(g_last_call.load(std::memory_order_seq_cst)); }

u64 set_last_call(u32 id) noexcept {
  g_last_call.store(id, std::memory_order_seq_cst);
  return ledger_enter(id);
}

u64 now_qpc() noexcept {
  LARGE_INTEGER v{};
  QueryPerformanceCounter(&v);
  return static_cast<u64>(v.QuadPart);
}

u32 current_tid() noexcept { return GetCurrentThreadId(); }
u64 tick_ms() noexcept { return GetTickCount64(); }

usize readable_len(usize addr, usize want) noexcept { return walk_regions(addr, want, false); }
usize writable_len(usize addr, usize want) noexcept { return walk_regions(addr, want, true); }

bool writable_protect(u32 protect) noexcept {
  constexpr u32 kExcluded = 0x101;
  constexpr u32 kWriteBits = 0xCC;
  return (protect & kExcluded) == 0 && (protect & kWriteBits) != 0;
}

std::vector<u8> read_bytes_guarded(usize addr, usize n) {
  const usize k = readable_len(addr, n);
  if (k == 0) return {};
  const auto* p = reinterpret_cast<const u8*>(addr);
  return std::vector<u8>(p, p + k);
}

u64 Ledger::enter(u32 id, u32 tid, u64 qpc) noexcept {
  ++count_;
  const u64 seq = count_;
  buf_[static_cast<usize>((seq - 1) % LEDGER_LEN)] = LedgerEntry{seq, id, tid, qpc, RET_PENDING};
  return seq;
}

void Ledger::set_ret(u64 seq, i64 ret) noexcept {
  if (seq == 0) return;
  LedgerEntry& e = buf_[static_cast<usize>((seq - 1) % LEDGER_LEN)];
  if (e.seq == seq) e.ret = ret;
}

std::vector<LedgerEntry> Ledger::snapshot() const {
  std::vector<LedgerEntry> out;
  const u64 first = count_ > LEDGER_LEN ? count_ - LEDGER_LEN + 1 : 1;
  for (u64 s = first; s <= count_; ++s) out.push_back(buf_[static_cast<usize>((s - 1) % LEDGER_LEN)]);
  return out;
}

u64 ledger_enter(u32 id) noexcept {
  std::lock_guard<std::mutex> lock(g_ledger_mutex);
  return g_ledger.enter(id, current_tid(), now_qpc());
}

void ledger_ret(u64 seq, i64 ret) noexcept {
  std::lock_guard<std::mutex> lock(g_ledger_mutex);
  g_ledger.set_ret(seq, ret);
}

std::string ledger_format(const std::vector<LedgerEntry>& entries, usize max) {
  if (entries.empty()) return "(empty)";
  const usize skip = entries.size() > max ? entries.size() - max : 0;
  std::string out;
  for (usize i = skip; i < entries.size(); ++i) {
    if (i > skip) out += " | ";
    const LedgerEntry& e = entries[i];
    char head[64];
    std::snprintf(head, sizeof(head), "#%llu %s tid=%u t=%llu ret=", static_cast<unsigned long long>(e.seq),
                  call_name(e.id), e.tid, static_cast<unsigned long long>(e.qpc));
    out += head;
    if (e.ret == RET_PENDING) {
      out += "?";
    } else {
      char hexbuf[32];
      std::snprintf(hexbuf, sizeof(hexbuf), "0x%llx", static_cast<unsigned long long>(static_cast<u64>(e.ret)));
      out += hexbuf;
    }
  }
  return out;
}

std::string ledger_dump_try(usize max) {
  std::unique_lock<std::mutex> lock(g_ledger_mutex, std::try_to_lock);
  if (!lock.owns_lock()) return std::string("dll=") + BRIDGE_PROXY_ALIAS + " ledger-busy";
  return std::string("dll=") + BRIDGE_PROXY_ALIAS + " " + ledger_format(g_ledger.snapshot(), max);
}

void trace(std::string_view line) {
  std::lock_guard<std::mutex> lock(g_sink_mutex);
  emit_locked(line);
}

void trace_try(std::string_view line) noexcept {
  std::unique_lock<std::mutex> lock(g_sink_mutex, std::try_to_lock);
  if (lock.owns_lock()) emit_locked(line);
}

std::string hex(const u8* bytes, usize n) {
  static constexpr char kHex[] = "0123456789abcdef";
  std::string out;
  out.reserve(n * 2);
  for (usize i = 0; i < n; ++i) {
    out.push_back(kHex[(bytes[i] >> 4) & 0xF]);
    out.push_back(kHex[bytes[i] & 0xF]);
  }
  return out;
}

std::optional<std::string> env_get(const char* name) {
  const char* v = std::getenv(name);
  if (v == nullptr) return std::nullopt;
  return std::string(v);
}

std::pair<Policy, std::vector<std::string>> parse_policy(const EnvGet& get) {
  Policy p;
  std::vector<std::string> warn;
  if (const auto v = get("RTC_XMEM_64K")) {
    if (*v == "strip") {
      p.page64k = Page64k::Strip;
    } else if (*v == "reject") {
      p.page64k = Page64k::Reject;
    } else {
      warn.push_back("RTC_XMEM_64K=\"" + *v + "\" unknown (strip|reject); default kept");
    }
  }
  if (const auto v = get("RTC_XMEM_FLAGS")) {
    if (*v == "log") {
      p.xmem_flags = XmemFlagsMode::Log;
    } else if (*v == "precedent") {
      p.xmem_flags = XmemFlagsMode::Precedent;
    } else {
      warn.push_back("RTC_XMEM_FLAGS=\"" + *v + "\" unknown (log|precedent); default kept");
    }
  }
  if (const auto v = get("RTC_GFX_VM")) {
    if (*v == "fail") {
      p.gfx_vm = GfxVm::Fail;
    } else if (*v == "precedent") {
      p.gfx_vm = GfxVm::Precedent;
    } else if (*v == "alloc_range") {
      p.gfx_vm = GfxVm::AllocRange;
    } else {
      warn.push_back("RTC_GFX_VM=\"" + *v + "\" unknown (fail|precedent|alloc_range); default kept");
    }
  }
  if (const auto v = get("RTC_DIAG_VEH")) {
    if (*v == "0") {
      p.veh = false;
    } else if (*v == "1") {
      p.veh = true;
    } else {
      warn.push_back("RTC_DIAG_VEH=\"" + *v + "\" unknown (0|1); default kept");
    }
  }
  return {p, std::move(warn)};
}

const Policy& policy() noexcept {
  static const Policy p = parse_policy(&env_get).first;
  return p;
}

std::pair<Rq5Policy, std::vector<std::string>> parse_rq5_policy(const EnvGet& get) {
  Rq5Policy p;
  std::vector<std::string> warn;
  const auto flag = [&](const char* name, bool& field) {
    if (const auto v = get(name)) {
      if (*v == "0") {
        field = false;
      } else if (*v == "1") {
        field = true;
      } else {
        warn.push_back(std::string(name) + "=\"" + *v + "\" unknown (0|1); default kept");
      }
    }
  };
  if (const auto v = get("RTC_GFX_DEVICE")) {
    if (*v == "fail") {
      p.gfx_device = DeviceMode::Fail;
    } else if (*v == "fail_null") {
      p.gfx_device = DeviceMode::FailNull;
    } else if (*v == "tripwire") {
      p.gfx_device = DeviceMode::Tripwire;
    } else if (*v == "real") {
      p.gfx_device = DeviceMode::Real;
    } else if (*v == "tripwire_log") {
      p.gfx_device = DeviceMode::TripwireLog;
    } else {
      warn.push_back("RTC_GFX_DEVICE=\"" + *v +
                     "\" unknown (fail|fail_null|tripwire|tripwire_log); default kept");
    }
  }
  flag("RTC_DIAG_VEH_BYTES", p.veh_bytes);
  flag("RTC_DIAG_UEF", p.veh_uef);
  flag("RTC_DIAG_CPP_THROW", p.cpp_throw);
  flag("RTC_DIAG_FAULT_CTX", p.fault_ctx);
  flag("RTC_DIAG_BREAKCTX", p.break_ctx);
  flag("RTC_DIAG_APU_ONESHOT", p.oneshot);
  return {p, std::move(warn)};
}

const Rq5Policy& rq5_policy() noexcept {
  static const Rq5Policy p = parse_rq5_policy(&env_get).first;
  return p;
}

ApuMode parse_apu_mode(std::optional<std::string_view> value) noexcept {
  if (!value) return ApuMode::Off;
  std::string_view s = *value;
  while (!s.empty() && (s.front() == ' ' || s.front() == '\t')) s.remove_prefix(1);
  while (!s.empty() && (s.back() == ' ' || s.back() == '\t')) s.remove_suffix(1);
  if (s == "1" || s == "heap") return ApuMode::Heap;
  if (s == "2" || s == "nullcodec" || s == "silent") return ApuMode::NullCodec;
  return ApuMode::Off;
}

ApuMode apu_mode() noexcept {
  static const ApuMode m = [] {
    const auto v = env_get("RTC_APU");
    return parse_apu_mode(v ? std::optional<std::string_view>(*v) : std::nullopt);
  }();
  return m;
}

bool apu_bridge_enabled() noexcept { return apu_mode() != ApuMode::Off; }
bool apu_nullcodec() noexcept { return apu_mode() == ApuMode::NullCodec; }

const Policy& ensure_init() noexcept {
  static const Policy* done = [] {
    const auto parsed = parse_policy(&env_get);
    {
      char buf[128];
      std::snprintf(buf, sizeof(buf), "TYPED init alias=%s tid=%u qpc=%llu", BRIDGE_PROXY_ALIAS,
                    current_tid(), static_cast<unsigned long long>(now_qpc()));
      trace(buf);
    }
    trace("TYPED init policy=" + policy_debug(parsed.first));
    for (const std::string& w : parsed.second) trace("TYPED policy-warning " + w);
    const auto parsed5 = parse_rq5_policy(&env_get);
    trace("TYPED init rq5=" + rq5_debug(parsed5.first));
    for (const std::string& w : parsed5.second) trace("TYPED rq5 policy-warning " + w);
    if (parsed.first.veh) diagveh::install();
    static const Policy stored = parsed.first;
    return &stored;
  }();
  (void)done;
  return policy();
}
} // namespace proxy::typed
