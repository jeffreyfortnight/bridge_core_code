// R2: C++ port of proxy/crates/rtc-proxy/src/runtime.rs (dispatch core,
// per-module trace log, env ret overrides, opt-in System32 forwarding).
#include "proxy/runtime.h"

#include "proxy/typed_common.h"

#include <windows.h>

#include <atomic>
#include <cstdlib>
#include <cstring>
#include <mutex>

namespace proxy::runtime {
namespace {

std::string module_name() { return BRIDGE_PROXY_MODULE; }

std::string trim_copy(std::string_view s) {
  while (!s.empty() && (s.front() == ' ' || s.front() == '\t' || s.front() == '\r' || s.front() == '\n'))
    s.remove_prefix(1);
  while (!s.empty() && (s.back() == ' ' || s.back() == '\t' || s.back() == '\r' || s.back() == '\n'))
    s.remove_suffix(1);
  return std::string(s);
}

std::string clean_path(std::string_view s) {
  std::string out = trim_copy(s);
  while (!out.empty() && out.front() == '"') out.erase(out.begin());
  while (!out.empty() && out.back() == '"') out.pop_back();
  while (!out.empty() && (out.back() == '\\' || out.back() == '/')) out.pop_back();
  return out;
}

// Rust Buf16: builds an env var name byte-wise, capped at 191 chars.
struct Buf16 {
  char a[192]{};
  usize n = 0;
  void push(char c) {
    if (n < 191) a[n++] = c;
  }
};

std::string slot_env_name(const char* prefix, const Slot& slot) {
  Buf16 name;
  for (const char* p = prefix; *p != '\0'; ++p) name.push(*p);
  for (char c : module_name()) name.push(sanitize_byte(static_cast<unsigned char>(c)));
  name.push('_');
  for (const char* p = slot.name; p != nullptr && *p != '\0'; ++p)
    name.push(sanitize_byte(static_cast<unsigned char>(*p)));
  name.a[name.n] = '\0';
  return std::string(name.a, name.n);
}

std::optional<std::string> slot_env(const char* prefix, const Slot& slot) {
  const std::string name = slot_env_name(prefix, slot);
  char val[48];
  const u32 len = GetEnvironmentVariableA(name.c_str(), val, 48);
  if (len == 0 || len >= 48) return std::nullopt;
  std::string s(val, len);
  for (char& c : s)
    if (static_cast<unsigned char>(c) >= 128) c = '?';
  return trim_copy(s);
}

// ---- trace file (proxy-<module>.log next to the layer logs) ----
std::atomic<HANDLE> g_trace_file{nullptr};
std::atomic<u32> g_trace_state{0}; // 0=uninit 1=opening 2=failed
std::mutex g_trace_mutex;

HANDLE open_trace_locked() {
  const auto override_dir = typed::env_get("RTC_PROXY_TRACE_DIR");
  const auto local = typed::env_get("LOCALAPPDATA");
  const auto dir = trace_dir(override_dir, local);
  if (!dir) {
    g_trace_state.store(2, std::memory_order_release);
    return nullptr;
  }
  std::wstring wdir(dir->begin(), dir->end());
  if (CreateDirectoryW(wdir.c_str(), nullptr) == 0 && GetLastError() != ERROR_ALREADY_EXISTS) {
    // Rust create_dir_all also creates parents; SHCreateDirectory covers that.
    // Fall through to CreateFileW: it fails cleanly if the dir is unusable.
  }
  const std::string path = trace_path(*dir, module_name());
  std::wstring wpath(path.begin(), path.end());
  HANDLE file = CreateFileW(wpath.c_str(), 0x00100004u, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr,
                            OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
  if (file == INVALID_HANDLE_VALUE) {
    g_trace_state.store(2, std::memory_order_release);
    return nullptr;
  }
  g_trace_file.store(file, std::memory_order_release);
  return file;
}

HANDLE trace_handle() {
  HANDLE h = g_trace_file.load(std::memory_order_acquire);
  if (h != nullptr) return h;
  std::lock_guard<std::mutex> lock(g_trace_mutex);
  h = g_trace_file.load(std::memory_order_acquire);
  if (h != nullptr) return h;
  if (g_trace_state.load(std::memory_order_acquire) == 2) return nullptr;
  return open_trace_locked();
}

void push_str(char* buf, usize cap, usize& n, std::string_view s) {
  for (char c : s) {
    if (n < cap - 1) buf[n++] = c;
  }
}

void push_hex(char* buf, usize cap, usize& n, u64 v) {
  static constexpr char kHex[] = "0123456789abcdef";
  bool started = false;
  for (int shift = 60; shift >= 0; shift -= 4) {
    const u64 d = (v >> shift) & 0xF;
    if (d != 0 || started || shift == 0) {
      started = true;
      if (n < cap - 1) buf[n++] = kHex[d];
    }
  }
}

void write_trace(const Slot* slot, std::string_view tail) {
  HANDLE h = trace_handle();
  if (h == nullptr) return;
  char buf[512];
  usize n = 0;
  push_str(buf, sizeof(buf), n, "CALL ");
  push_str(buf, sizeof(buf), n, module_name());
  push_str(buf, sizeof(buf), n, " ");
  push_str(buf, sizeof(buf), n, slot != nullptr && slot->name != nullptr ? slot->name : "?");
  push_str(buf, sizeof(buf), n, tail);
  push_str(buf, sizeof(buf), n, "\n");
  DWORD wrote = 0;
  WriteFile(h, buf, static_cast<DWORD>(n), &wrote, nullptr);
}

void emit_trace(const Slot& slot, const std::array<u64, 4>& args, u64 ret) {
  char tail[256];
  usize n = 0;
  for (int i = 0; i < 4; ++i) {
    push_str(tail, sizeof(tail), n, " a");
    tail[n++] = static_cast<char>('0' + i);
    push_str(tail, sizeof(tail), n, "=0x");
    push_hex(tail, sizeof(tail), n, args[static_cast<usize>(i)]);
  }
  push_str(tail, sizeof(tail), n, " ret=0x");
  push_hex(tail, sizeof(tail), n, ret);
  write_trace(&slot, std::string_view(tail, n));
}

// Mirror of Rust emit_arg0_dump (RTC_PROXY_FWD_DUMP=1).
void emit_arg0_dump(const Slot& slot, const std::array<u64, 4>& args) {
  const usize p = static_cast<usize>(args[0]);
  const usize n = typed::readable_len(p, 0x40);
  if (n == 0) {
    write_trace(&slot, " arg0_dump=<unreadable>");
    return;
  }
  char tail[160];
  usize m = 0;
  push_str(tail, sizeof(tail), m, " arg0_dump=");
  static constexpr char kHex[] = "0123456789abcdef";
  for (usize i = 0; i < n; ++i) {
    const u8 b = reinterpret_cast<const u8*>(p)[i];
    if (m + 2 < sizeof(tail) - 1) {
      tail[m++] = kHex[(b >> 4) & 0xF];
      tail[m++] = kHex[b & 0xF];
    }
  }
  write_trace(&slot, std::string_view(tail, m));
}

bool dump_arg0_enabled() {
  const auto v = typed::env_get("RTC_PROXY_FWD_DUMP");
  return forward_flag_accepts(v ? std::optional<std::string_view>(*v) : std::nullopt);
}

// ---- effective return / env override ----
u64 effective_ret(Slot& slot, const std::array<u64, 4>& args) {
  if (slot.ret_ready.load(std::memory_order_acquire) == 0) {
    u32 k = slot.default_ret_kind;
    u64 v = slot.default_ret_val;
    if (const auto s = slot_env("RTC_PROXY_RET_", slot)) {
      if (const auto parsed = parse_ret_value(*s)) {
        k = parsed->first;
        v = parsed->second;
      }
    }
    slot.ret_kind.store(k, std::memory_order_relaxed);
    slot.ret_val.store(v, std::memory_order_relaxed);
    slot.ret_ready.store(1, std::memory_order_release);
  }
  return slot.ret_kind.load(std::memory_order_relaxed) == RET_ARG0
             ? args[0]
             : slot.ret_val.load(std::memory_order_relaxed);
}

bool fwd_enabled(const Slot& slot) {
  const auto v = slot_env("RTC_PROXY_FWD_", slot);
  return forward_flag_accepts(v ? std::optional<std::string_view>(*v) : std::nullopt);
}

usize resolve_fwd(const Slot& slot) {
  if (slot.fwd == nullptr) return 0;
  const std::string spec(slot.fwd);
  const usize pos = spec.find('!');
  if (pos == std::string::npos) return 0;
  return resolve_system32_export(std::string_view(spec).substr(0, pos),
                                 std::string_view(spec).substr(pos + 1));
}

std::optional<u64> forward_call(Slot& slot, const std::array<u64, 4>& args) {
  if (dump_arg0_enabled()) emit_arg0_dump(slot, args);
  usize p = slot.fwd_fn.load(std::memory_order_relaxed);
  if (p == static_cast<usize>(-1)) return std::nullopt;
  if (p == 0) {
    p = resolve_fwd(slot);
    slot.fwd_fn.store(p == 0 ? static_cast<usize>(-1) : p, std::memory_order_relaxed);
    if (p == 0) return std::nullopt;
  }
  const auto f = reinterpret_cast<u64 (*)(u64, u64, u64, u64)>(p);
  return f(args[0], args[1], args[2], args[3]);
}

u64 run_slot(Slot& slot, const std::array<u64, 4>& args) {
  if (slot.kind == KIND_FORWARD && fwd_enabled(slot)) {
    if (const auto v = forward_call(slot, args)) {
      slot.fwd_hits.fetch_add(1, std::memory_order_relaxed);
      return *v;
    }
  }
  return effective_ret(slot, args);
}

// ---- sampling (first SAMPLES calls per slot) ----
std::atomic<usize> g_img_base{0};
std::atomic<usize> g_img_size{0};

std::pair<usize, usize> image_range() noexcept {
  usize b = g_img_base.load(std::memory_order_acquire);
  if (b != 0) return {b, g_img_size.load(std::memory_order_relaxed)};
  const usize base = reinterpret_cast<usize>(GetModuleHandleW(nullptr));
  if (base == 0) return {0, 0};
  const usize lfanew = *reinterpret_cast<const u32*>(base + 0x3C);
  const usize size = *reinterpret_cast<const usize*>(base + lfanew + 24 + 56);
  g_img_size.store(size, std::memory_order_relaxed);
  g_img_base.store(base, std::memory_order_release);
  return {base, size};
}

__declspec(noinline) u64 caller_rva() {
  const auto [base, size] = image_range();
  if (base == 0) return 0;
  void* frames[12];
  const u16 n = RtlCaptureStackBackTrace(1, 12, frames, nullptr);
  for (u16 i = 0; i < n && i < 12; ++i) {
    const usize a = reinterpret_cast<usize>(frames[i]);
    if (a >= base && a < base + size) return static_cast<u64>(a - base);
  }
  return 0;
}

void sample(Slot& slot, u64 n, const std::array<u64, 4>& args, u64 ret) {
  const usize i = static_cast<usize>(n);
  if (i >= SAMPLES) return;
  Sample& s = slot.samples[i];
  for (int k = 0; k < 4; ++k) s.args[k].store(args[static_cast<usize>(k)], std::memory_order_relaxed);
  s.ret.store(ret, std::memory_order_relaxed);
  s.caller_rva.store(caller_rva(), std::memory_order_relaxed);
}

// ---- rtc_layer poke (mirrors Rust poke_layer) ----
std::atomic<u32> g_layer_poked{0};
std::atomic<u32> g_layer_tries{0};

void poke_layer() {
  if (g_layer_poked.load(std::memory_order_relaxed) != 0) return;
  const u32 tries = g_layer_tries.fetch_add(1, std::memory_order_relaxed);
  if (tries >= 64 && tries % 4096 != 0) return;
  static constexpr wchar_t kLayer[] = L"rtc_layer.dll";
  HMODULE h = GetModuleHandleW(kLayer);
  if (h == nullptr) return;
  u32 expected = 0;
  if (!g_layer_poked.compare_exchange_strong(expected, 1, std::memory_order_acq_rel,
                                             std::memory_order_relaxed))
    return;
  if (FARPROC p = GetProcAddress(h, "rtc_layer_poke")) {
    reinterpret_cast<void (*)()>(p)();
  }
}

} // namespace

std::optional<std::string> trace_dir(std::optional<std::string> override_dir,
                                     std::optional<std::string> local_appdata) {
  if (override_dir) {
    std::string d = clean_path(*override_dir);
    if (!d.empty()) return d;
  }
  if (!local_appdata) return std::nullopt;
  std::string base = clean_path(*local_appdata);
  if (base.empty()) return std::nullopt;
  return base + "\\rtc\\logs";
}

std::string trace_path(const std::string& dir, const std::string& module) {
  std::string d = dir;
  while (!d.empty() && (d.back() == '\\' || d.back() == '/')) d.pop_back();
  return d + "\\proxy-" + module + ".log";
}

bool forward_enabled_for(std::string_view symbol) noexcept {
  std::string name = "RTC_PROXY_FWD_";
  for (char c : std::string(BRIDGE_PROXY_MODULE)) name.push_back(sanitize_byte(static_cast<unsigned char>(c)));
  name.push_back('_');
  for (char c : symbol) name.push_back(sanitize_byte(static_cast<unsigned char>(c)));
  const auto v = typed::env_get(name.c_str());
  return forward_flag_accepts(v ? std::optional<std::string_view>(*v) : std::nullopt);
}

bool forward_flag_accepts(std::optional<std::string_view> v) noexcept {
  if (!v) return false;
  std::string_view s = *v;
  while (!s.empty() && (s.front() == ' ' || s.front() == '\t')) s.remove_prefix(1);
  while (!s.empty() && (s.back() == ' ' || s.back() == '\t')) s.remove_suffix(1);
  return s == "1";
}

char sanitize_byte(unsigned char c) noexcept {
  if ((c >= '0' && c <= '9') || (c >= 'A' && c <= 'Z')) return static_cast<char>(c);
  if (c >= 'a' && c <= 'z') return static_cast<char>(c - 'a' + 'A');
  return '_';
}

std::optional<std::pair<u32, u64>> parse_ret_value(std::string_view s) {
  std::string t = trim_copy(s);
  for (char& c : t)
    if (c >= 'a' && c <= 'z') c = static_cast<char>(c - 'a' + 'A');
  if (t == "ARG0") return std::pair<u32, u64>{RET_ARG0, 0};
  if (t == "ZERO" || t == "FALSE" || t == "NULL") return std::pair<u32, u64>{RET_CONST, 0};
  if (t == "TRUE") return std::pair<u32, u64>{RET_CONST, 1};
  const std::string orig(t);
  char* end = nullptr;
  unsigned long long v = 0;
  if (orig.rfind("0X", 0) == 0) {
    v = std::strtoull(orig.c_str() + 2, &end, 16);
  } else if (!orig.empty() && orig[0] == '-') {
    v = static_cast<unsigned long long>(std::strtoll(orig.c_str(), &end, 10));
  } else {
    v = std::strtoull(orig.c_str(), &end, 10);
  }
  if (end == orig.c_str() || *end != '\0') return std::nullopt;
  return std::pair<u32, u64>{RET_CONST, static_cast<u64>(v)};
}

usize resolve_system32_export(std::string_view dll, std::string_view export_name) noexcept {
  if (dll.empty() || dll.size() > 100 || export_name.empty() || export_name.size() > 120) return 0;
  wchar_t wide[128]{};
  for (usize i = 0; i < dll.size(); ++i) wide[i] = static_cast<unsigned char>(dll[i]);
  char fname[128]{};
  std::memcpy(fname, export_name.data(), export_name.size());
  HMODULE h = LoadLibraryExW(wide, nullptr, 0x800u); // LOAD_LIBRARY_SEARCH_SYSTEM32
  if (h == nullptr) return 0;
  return reinterpret_cast<usize>(GetProcAddress(h, fname));
}

u64 dispatch(usize idx, std::array<u64, 4> args) {
  Slot& slot = slot_mut_at(idx);
  const u64 n = slot.calls.fetch_add(1, std::memory_order_relaxed);
  poke_layer();
  const u64 ret = run_slot(slot, args);
  sample(slot, n, args, ret);
  emit_trace(slot, args, ret);
  return ret;
}

void note(usize idx, std::array<u64, 4> args, u64 ret) {
  if (idx >= slot_count()) return;
  Slot& slot = slot_mut_at(idx);
  const u64 n = slot.calls.fetch_add(1, std::memory_order_relaxed);
  poke_layer();
  sample(slot, n, args, ret);
  emit_trace(slot, args, ret);
}

u64 typed_ret(usize idx, std::array<u64, 4> args) {
  if (idx >= slot_count()) return 0;
  return effective_ret(slot_mut_at(idx), args);
}
} // namespace proxy::runtime
