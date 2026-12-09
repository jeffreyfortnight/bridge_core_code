// R2: C++ port of proxy/crates/rtc-proxy/src/diag_veh.rs (VEH/UEF observer +
// C++ throw decoder). Format strings mirror the Rust oracle (typed log).
#include "proxy/diag_veh.h"

#include "proxy/diag_hooks.h"
#include "proxy/typed_common.h"

#include <windows.h>
#include <intrin.h>

#include <atomic>
#include <cstdio>
#include <cstring>
#include <mutex>
#include <string>
#include <utility>
#include <vector>

namespace proxy::diagveh {

std::string exception_flag_names(u32 f) {
  static constexpr std::pair<u32, const char*> kTable[8] = {
      {0x01, "NONCONTINUABLE"}, {0x02, "UNWINDING"},    {0x04, "EXIT_UNWIND"},
      {0x08, "STACK_INVALID"},  {0x10, "NESTED_CALL"},  {0x20, "TARGET_UNWIND"},
      {0x40, "COLLIDED_UNWIND"}, {0x80, "SOFTWARE_ORIGINATE"},
  };
  std::string out;
  for (const auto& [bit, name] : kTable) {
    if (f & bit) {
      if (!out.empty()) out += "|";
      out += name;
    }
  }
  const u32 rest = f & ~0xFFu;
  if (rest != 0) {
    if (!out.empty()) out += "|";
    char buf[32];
    std::snprintf(buf, sizeof(buf), "UNKNOWN_BITS=0x%x", rest);
    out += buf;
  }
  return out.empty() ? std::string("-") : out;
}

const char* exception_class(u32 code) noexcept {
  switch (code) {
    case 0x80000003u: return "BREAKPOINT(int3; ExceptionAddress = адрес int3, PRECEDENT)";
    case 0x80000004u: return "SINGLE_STEP";
    case 0xC0000005u: return "ACCESS_VIOLATION";
    case 0xC000001Du: return "ILLEGAL_INSTRUCTION";
    case 0xC0000094u: return "INT_DIVIDE_BY_ZERO";
    case 0xC00000FDu: return "STACK_OVERFLOW";
    case 0xC0000409u: return "FAIL_FAST(__fastfail)";
    case 0xE06D7363u: return "MSVC_CPP_THROW";
    default:
      return (code & 0x20000000u) != 0 ? "APP-DEFINED(customer bit 29 set; смысл UNKNOWN)" : "UNCLASSIFIED";
  }
}

bool is_fatalish(u32 code) noexcept {
  return code == 0x80000003u || code == 0x80000004u || (code >> 28) == 0xC;
}

std::array<u8, 3> alloc_class(u8 byte) noexcept {
  const u8 cl = static_cast<u8>((byte >> 3) & 3);
  const u8 dl = static_cast<u8>(byte & 3);
  return {cl, dl, static_cast<u8>(dl > 1 ? 1 : 3)};
}

namespace {
bool is_power_of_ten(u32 n) noexcept {
  if (n == 0) return false;
  while (n % 10 == 0) n /= 10;
  return n == 1;
}
} // namespace

Level level_for(u32 code, u32 count) noexcept {
  const u32 limit = is_fatalish(code) ? 8 : 2;
  if (count <= limit) return Level::Full;
  if (is_power_of_ten(count)) return Level::Repeat;
  return Level::Skip;
}

Level throw_level(u32 count) noexcept {
  if (count <= 8) return Level::Full;
  if (is_power_of_ten(count)) return Level::Repeat;
  return Level::Skip;
}

std::optional<u32> KeyTable::hit(u32 code, u32 hash, usize addr) {
  for (KeyEntry& e : entries_) {
    if (e.code == code && e.hash == hash) {
      e.count += 1;
      return e.count;
    }
  }
  if (entries_.size() >= kMaxKeys) {
    dropped_ += 1;
    return std::nullopt;
  }
  entries_.push_back(KeyEntry{code, hash, addr, 1});
  return 1;
}

std::string KeyTable::summary(usize max) const {
  std::string out = "distinct=" + std::to_string(entries_.size()) +
                    " dropped=" + std::to_string(dropped_) + " [";
  const usize n = entries_.size() < max ? entries_.size() : max;
  for (usize i = 0; i < n; ++i) {
    if (i != 0) out += " ";
    const KeyEntry& e = entries_[i];
    char buf[96];
    std::snprintf(buf, sizeof(buf), "0x%08x/0x%08x@0x%llx=x%u", e.code, e.hash,
                  static_cast<unsigned long long>(e.addr), e.count);
    out += buf;
  }
  return out + "]";
}

namespace {

std::atomic<usize> g_own_base{0};
std::atomic<usize> g_ntdll_base{0};
std::atomic<usize> g_kernelbase_base{0};
std::atomic<usize> g_kernel32_base{0};
std::atomic<usize> g_prev_uef{0};
std::atomic<u32> g_full_table_logged{0};
std::atomic<u32> g_devreason_logged{0};
std::mutex g_keys_mutex;
KeyTable g_keys;
std::atomic<u64> g_last_throw_plus8{0};
std::atomic<u32> g_last_throw_in_init{0};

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

std::optional<u64> read_u64p(usize p) noexcept {
  if (p == 0 || proxy::typed::readable_len(p, 8) < 8) return std::nullopt;
  u64 v;
  std::memcpy(&v, reinterpret_cast<const void*>(p), 8);
  return v;
}
std::optional<u32> read_u32p(usize p) noexcept {
  if (p == 0 || proxy::typed::readable_len(p, 4) < 4) return std::nullopt;
  u32 v;
  std::memcpy(&v, reinterpret_cast<const void*>(p), 4);
  return v;
}
std::optional<std::string> read_ascii2(usize p, usize max) noexcept {
  const usize n = proxy::typed::readable_len(p, max);
  if (p == 0 || n == 0) return std::nullopt;
  const auto* b = reinterpret_cast<const u8*>(p);
  usize end = n;
  for (usize i = 0; i < n; ++i) {
    if (b[i] == 0) {
      end = i;
      break;
    }
  }
  if (end == n) return std::nullopt; // Rust: position of 0 required
  if (end == 0) return std::nullopt;
  for (usize i = 0; i < end; ++i)
    if (b[i] < 0x20 || b[i] > 0x7F) return std::nullopt;
  return std::string(reinterpret_cast<const char*>(b), end);
}
std::string dump_hex2(usize p, usize n) {
  const usize k = proxy::typed::readable_len(p, n);
  if (k == 0) return describe_addr(p) + " unreadable";
  return proxy::typed::hex(reinterpret_cast<const u8*>(p), k);
}

std::vector<u16> widen(const char* s) {
  std::vector<u16> out;
  while (*s != '\0') out.push_back(static_cast<u16>(static_cast<unsigned char>(*s++)));
  out.push_back(0);
  return out;
}

std::optional<std::pair<u8, u64>> guard_state_win() noexcept {
  const usize teb = static_cast<usize>(__readgsqword(0x58));
  if (teb == 0) return std::nullopt;
  const auto base_opt = read_u64p(teb);
  if (!base_opt) return std::nullopt;
  const usize base = static_cast<usize>(*base_opt);
  if (base == 0 || proxy::typed::readable_len(base + 0x1438, 9) < 9) return std::nullopt;
  const u64 owner = *read_u64p(base + 0x1438);
  const u8 byte = reinterpret_cast<const u8*>(base + 0x1440)[0];
  return std::pair<u8, u64>{byte, owner};
}

bool is_oneshot_init_frame(usize frame) noexcept {
  if (frame < 32) return false;
  const usize at = frame - 5;
  if (proxy::typed::readable_len(at, 15) < 15) return false;
  const auto* b = reinterpret_cast<const u8*>(at);
  static constexpr u8 kTail[10] = {0x84, 0xC0, 0x75, 0x2F, 0x65, 0x48, 0x8B, 0x04, 0x25, 0x58};
  return b[0] == 0xE8 && std::memcmp(b + 5, kTail, 10) == 0;
}

std::vector<std::pair<usize, std::string>> cpp_names_near(usize lo, usize hi) {
  std::vector<std::pair<usize, std::string>> out;
  usize p = lo;
  while (p + 3 <= hi) {
    if (proxy::typed::readable_len(p, 3) < 3) {
      ++p;
      continue;
    }
    const auto* b = reinterpret_cast<const u8*>(p);
    if (b[0] == '.' && b[1] == '?' && b[2] == 'A') {
      if (const auto s = read_ascii2(p, 256)) {
        bool dup = false;
        for (const auto& [_, x] : out)
          if (x == *s) dup = true;
        if (s->starts_with(".?A") && !dup) out.emplace_back(p, *s);
      }
      p += 3;
    } else {
      ++p;
    }
  }
  return out;
}

struct CatchableInfo {
  u32 td_rva = 0;
  std::optional<std::string> direct;
  std::vector<std::pair<u32, std::string>> cluster;
};

std::optional<CatchableInfo> catchable_type_decode(usize ct, usize base) {
  const auto td_rva = read_u32p(ct + 4);
  if (!td_rva || *td_rva == 0 || base == 0) return std::nullopt;
  const usize td = base + *td_rva;
  CatchableInfo info;
  info.td_rva = *td_rva;
  const auto direct = read_ascii2(td + 0x10, 256);
  if (direct && direct->starts_with(".?A")) info.direct = direct;
  for (const auto& [addr, s] : cpp_names_near(td - 0x10, td + 0x60)) {
    info.cluster.emplace_back(static_cast<u32>(addr - base), s);
  }
  return info;
}

std::optional<std::pair<u32, std::vector<std::optional<CatchableInfo>>>> cta_decode(usize cta, usize base) {
  const auto n = read_u32p(cta);
  if (!n || *n == 0 || *n > 64) return std::nullopt;
  std::vector<std::optional<CatchableInfo>> types;
  const u32 count = *n < 4 ? *n : 4;
  for (u32 i = 0; i < count; ++i) {
    const auto ct_rva = read_u32p(cta + 4 + static_cast<usize>(i) * 4);
    if (!ct_rva) return std::nullopt;
    if (*ct_rva == 0) return std::nullopt;
    auto dec = catchable_type_decode(base + *ct_rva, base);
    if (!dec && i == 0) return std::nullopt;
    types.push_back(std::move(dec));
  }
  return std::pair<u32, std::vector<std::optional<CatchableInfo>>>{*n, std::move(types)};
}

std::string throw_info_line(usize throw_info, usize base) {
  u32 words[4]{};
  usize readable = 0;
  for (usize i = 0; i < 4; ++i) {
    const auto v = read_u32p(throw_info + i * 4);
    if (!v) break;
    words[i] = *v;
    ++readable;
  }
  std::string out = "CPPTHROW info=[";
  for (usize i = 0; i < readable; ++i) {
    if (i != 0) out += ",";
    char buf[32];
    std::snprintf(buf, sizeof(buf), "0x%x", words[i]);
    out += buf;
  }
  out += "]";
  if (readable < 4) {
    out += " cta=UNKNOWN(ThrowInfo unreadable)";
    return out;
  }
  const usize cta_rva = words[3];
  if (cta_rva == 0 || base == 0) {
    out += " cta=UNKNOWN(pCatchableTypeArray is 0 or base unknown)";
    return out;
  }
  const usize cta = base + cta_rva;
  if (const auto dec = cta_decode(cta, base)) {
    char buf[128];
    std::snprintf(buf, sizeof(buf), " cta=+0x%llx n=%u base=0x%llx", static_cast<unsigned long long>(cta_rva),
                  dec->first, static_cast<unsigned long long>(base));
    out += buf;
    for (usize i = 0; i < dec->second.size(); ++i) {
      const auto& t = dec->second[i];
      if (!t) {
        out += " pType" + std::to_string(i) + "=+0x0 type" + std::to_string(i) + "=UNKNOWN(no .?A at +0x10)";
        continue;
      }
      out += " pType" + std::to_string(i) + "=+0x" + [&] {
        char b[32];
        std::snprintf(b, sizeof(b), "%x", t->td_rva);
        return std::string(b);
      }();
      out += " type" + std::to_string(i) + "=";
      out += t->direct ? ("\"" + *t->direct + "\"") : "UNKNOWN(no .?A at +0x10)";
      for (const auto& [rva, nm] : t->cluster) {
        char b[32];
        std::snprintf(b, sizeof(b), " cluster@+0x%x=\"%s\"", rva, nm.c_str());
        out += b;
      }
    }
    return out;
  }
  out += " cta=UNKNOWN(+0x" + fmt_hex(cta_rva).substr(2) + " did not decode as a CatchableTypeArray)";
  out += " cta_bytes=" + dump_hex2(cta, 32);
  return out;
}

void cpp_throw_trace(const EXCEPTION_RECORD* rec, usize address) {
  const u32 np = rec->NumberParameters < 15 ? rec->NumberParameters : 15;
  const auto param = [&](usize i) -> usize { return i < np ? static_cast<usize>(rec->ExceptionInformation[i]) : 0; };
  const usize magic = param(0);
  const usize object = param(1);
  const usize throw_info = param(2);
  const usize image_base = param(3);

  void* frames[32]{};
  DWORD hash = 0;
  const usize n = RtlCaptureStackBackTrace(0, 32, frames, &hash);
  bool in_init = false;
  for (usize i = 0; i < n; ++i) {
    if (is_oneshot_init_frame(reinterpret_cast<usize>(frames[i]))) {
      in_init = true;
      break;
    }
  }
  const auto plus8 = read_u64p(object + 8).value_or(0);
  g_last_throw_plus8.store(plus8, std::memory_order_seq_cst);
  g_last_throw_in_init.store(in_init ? 1 : 0, std::memory_order_seq_cst);
  u32 count = 1;
  {
    std::unique_lock<std::mutex> lock(g_keys_mutex, std::try_to_lock);
    if (lock.owns_lock()) count = g_keys.hit(0xE06D7363u, hash, address).value_or(1);
  }
  switch (throw_level(count)) {
    case Level::Skip:
      return;
    case Level::Repeat:
      proxy::typed::trace_try("CPPTHROW repeat key=" + fmt_hex10(hash) + " count=" + std::to_string(count));
      return;
    case Level::Full:
      break;
  }
  {
    char buf[1024];
    std::snprintf(buf, sizeof(buf),
                  "CPPTHROW code=0xe06d7363 magic=%s nparam=%u object=%s throw_info=%s "
                  "image_base=%s veh_owner=%s tid=%u n=%u IN_INIT=%s obj_plus8=%s",
                  fmt_hex(magic).c_str(), np, fmt_hex(object).c_str(), describe_addr(throw_info).c_str(),
                  image_base == 0 ? "0" : describe_addr(image_base).c_str(), BRIDGE_PROXY_ALIAS,
                  proxy::typed::current_tid(), count, in_init ? "yes" : "no", fmt_hex(plus8).c_str());
    proxy::typed::trace_try(buf);
  }
  if (const auto vtbl_opt = (object != 0 ? read_u64p(object) : std::nullopt)) {
    const usize vtbl = static_cast<usize>(*vtbl_opt);
    if (vtbl != 0 && proxy::typed::readable_len(vtbl, 8) >= 8) {
      proxy::typed::trace_try("CPPTHROW object_vtbl=" + describe_addr(vtbl));
    }
  }
  proxy::typed::trace_try("CPPTHROW object_bytes=" +
                          (object == 0 ? std::string("0") : dump_hex2(object, 0x20)));
  proxy::typed::trace_try("CPPTHROW throw_module=" + module_basename(throw_info));
  proxy::typed::trace_try(throw_info_line(throw_info, image_base));
  std::vector<std::string> mods;
  const usize take = n < 10 ? n : 10;
  for (usize i = 0; i < take; ++i) {
    std::string m = module_basename(reinterpret_cast<usize>(frames[i]));
    bool seen = false;
    for (const std::string& x : mods)
      if (x == m) seen = true;
    if (!seen) mods.push_back(m);
  }
  std::string mods_line = "CPPTHROW bt_mods=";
  for (usize i = 0; i < mods.size(); ++i) {
    if (i != 0) mods_line += ",";
    mods_line += mods[i];
  }
  proxy::typed::trace_try(mods_line);
  std::string bt_line = "CPPTHROW bt[" + std::to_string(n) + "]: ";
  for (usize i = 0; i < n; ++i) {
    if (i != 0) bt_line += " <- ";
    bt_line += describe_addr(reinterpret_cast<usize>(frames[i]));
  }
  proxy::typed::trace_try(bt_line);
}

struct AssertSkip {
  const char* flag;
  std::vector<u8> tail;
};
const std::vector<AssertSkip>& assert_skips() {
  static const std::vector<AssertSkip> skips = {
      {"RTC_DESC_HEAP_SKIP_ASSERT", {0x48, 0x85, 0xdb, 0x74, 0x06, 0x49, 0x39, 0xde, 0x74, 0x01}},
      {"RTC_SPAN_SKIP_ASSERT", {0x48, 0x3d, 0xff, 0xff, 0x1f, 0x00, 0x76, 0x01}},
      {"RTC_APU_SKIP_ASSERT", {0x48, 0x8b, 0x80, 0x38, 0x14, 0x00, 0x00, 0x48, 0x83, 0xf8, 0xff, 0x74, 0x01}},
  };
  return skips;
}
std::optional<std::pair<usize, const char*>> skip_console_assert(EXCEPTION_POINTERS* info, usize address) {
  if (proxy::typed::readable_len(address, 1) < 1 || *reinterpret_cast<const u8*>(address) != 0xCC)
    return std::nullopt;
  auto* ctx = reinterpret_cast<u8*>(info->ContextRecord);
  if (ctx == nullptr) return std::nullopt;
  constexpr usize kRipOff = 0xF8;
  u64 rip = 0;
  std::memcpy(&rip, ctx + kRipOff, 8);
  if (static_cast<usize>(rip) != address) return std::nullopt;
  const auto& skips = assert_skips();
  for (usize i = 0; i < skips.size(); ++i) {
    static bool on_cache[3] = {false, false, false};
    static bool on_init[3] = {false, false, false};
    if (!on_init[i]) {
      const auto v = proxy::typed::env_get(skips[i].flag);
      on_cache[i] = v && *v == "1";
      on_init[i] = true;
    }
    if (!on_cache[i]) continue;
    const std::vector<u8>& tail = skips[i].tail;
    if (proxy::typed::readable_len(address - tail.size(), tail.size()) < tail.size()) continue;
    if (std::memcmp(reinterpret_cast<const void*>(address - tail.size()), tail.data(), tail.size()) != 0)
      continue;
    const u64 next = rip + 1;
    std::memcpy(ctx + kRipOff, &next, 8);
    return std::pair<usize, const char*>{static_cast<usize>(rip) + 1, skips[i].flag};
  }
  return std::nullopt;
}

std::optional<usize> image_rva(usize addr) noexcept {
  HMODULE m = nullptr;
  if (GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                         reinterpret_cast<LPCWSTR>(reinterpret_cast<LPCVOID>(addr)), &m) == 0 ||
      m == nullptr)
    return std::nullopt;
  const usize base = reinterpret_cast<usize>(m);
  const usize img = reinterpret_cast<usize>(GetModuleHandleW(nullptr));
  if (base == img && addr >= base) return addr - base;
  return std::nullopt;
}

std::optional<std::string> alloc_table_line(usize rsi, usize rip) {
  constexpr usize kWall = 0x16F71FB;
  constexpr usize kTableRva = 0xAAD45B0;
  const usize img = reinterpret_cast<usize>(GetModuleHandleW(nullptr));
  if (img == 0 || rip - img != kWall) return std::nullopt;
  const usize table = img + kTableRva;
  if (proxy::typed::readable_len(table, 9 * 8) < 9 * 8) return std::nullopt;
  std::string line;
  for (usize i = 0; i < 9; ++i) {
    usize p = 0;
    std::memcpy(&p, reinterpret_cast<const void*>(table + 8 * i), 8);
    char head[64];
    std::snprintf(head, sizeof(head), "[%zu]=", i);
    line += head;
    if (p == 0) {
      line += "0 ";
      continue;
    }
    usize vt = 0;
    if (proxy::typed::readable_len(p, 8) >= 8) std::memcpy(&vt, reinterpret_cast<const void*>(p), 8);
    usize slot0 = 0;
    if (vt != 0 && proxy::typed::readable_len(vt, 8) >= 8)
      std::memcpy(&slot0, reinterpret_cast<const void*>(vt), 8);
    line += fmt_hex(p) + " vt=" + describe_addr(vt) + " slot0=" + describe_addr(slot0) + " ";
  }
  u8 b = 0;
  if (proxy::typed::readable_len(rsi + 0x10, 1) >= 1) b = *reinterpret_cast<const u8*>(rsi + 0x10);
  const auto [cl, dl, idx] = alloc_class(b);
  char head[128];
  std::snprintf(head, sizeof(head), "VEH alloc_table rsi10=0x%02x cl=%u dl=%u idx=%u round=%u | ", b, cl, dl,
                idx, cl & 1u);
  return std::string(head) + line;
}

std::string code_bytes_line(usize address) {
  constexpr usize kBefore = 0x60;
  constexpr usize kAfter = 0x20;
  const usize start = address > kBefore ? address - kBefore : 0;
  const usize n = proxy::typed::readable_len(start, kBefore + kAfter);
  usize s = start;
  usize len = n;
  usize split = kBefore;
  if (n <= kBefore) {
    s = address;
    len = proxy::typed::readable_len(address, kAfter);
    split = 0;
  }
  if (len == 0 || s == 0) return "VEH code_bytes unreadable at " + describe_addr(address);
  const auto* bytes = reinterpret_cast<const u8*>(s);
  const usize sp = split < len ? split : len;
  return "VEH code_bytes start=" + describe_addr(s) + " len=" + std::to_string(len) +
         " split_at_exception_address=" + std::to_string(split) + ": " +
         proxy::typed::hex(bytes, sp) + " | " + proxy::typed::hex(bytes + sp, len - sp);
}

u64 ctx_u64(const u8* ctx, usize off) noexcept {
  u64 v = 0;
  std::memcpy(&v, ctx + off, 8);
  return v;
}
u32 ctx_u32(const u8* ctx, usize off) noexcept {
  u32 v = 0;
  std::memcpy(&v, ctx + off, 4);
  return v;
}

void oneshot_extras(EXCEPTION_POINTERS* info, usize address) {
  auto* ctx = reinterpret_cast<const u8*>(info->ContextRecord);
  if (ctx == nullptr) return;
  const usize rsp = static_cast<usize>(ctx_u64(ctx, 0x98));
  const usize rdi = static_cast<usize>(ctx_u64(ctx, 0xB0));
  if (const auto gs = guard_state_win()) {
    char buf[512];
    std::snprintf(buf, sizeof(buf),
                  "ONESHOT at=%s tid=%u guard_byte=%u guard_owner=%s owner_is_tid=%s "
                  "last_cpp_throw_plus8=%s last_cpp_throw_in_init=%u",
                  describe_addr(address).c_str(), proxy::typed::current_tid(), gs->first,
                  fmt_hex(gs->second).c_str(), gs->second == proxy::typed::current_tid() ? "true" : "false",
                  fmt_hex(g_last_throw_plus8.load(std::memory_order_seq_cst)).c_str(),
                  g_last_throw_in_init.load(std::memory_order_seq_cst));
    proxy::typed::trace_try(buf);
  } else {
    proxy::typed::trace_try("ONESHOT at=" + describe_addr(address) + " guard=unreadable (no TLS slot)");
  }
  std::string slots;
  for (usize i = 0; i < 3; ++i) {
    const usize p = rdi + 8 * i;
    const u64 v = proxy::typed::readable_len(p, 8) >= 8 ? *read_u64p(p) : 0;
    u64 vt = 0;
    if (v != 0 && proxy::typed::readable_len(static_cast<usize>(v), 8) >= 8)
      vt = *read_u64p(static_cast<usize>(v));
    char b[96];
    std::snprintf(b, sizeof(b), "[%zu]=%s vt=%s", i, fmt_hex(v).c_str(),
                  vt != 0 ? describe_addr(static_cast<usize>(vt)).c_str() : "0");
    if (i != 0) slots += " ";
    slots += b;
  }
  proxy::typed::trace_try("ONESHOT arg1 rdi=" + fmt_hex(rdi) + " " + slots);
  if (proxy::typed::readable_len(rsp + 0x60, 7 * 8) < 7 * 8) return;
  std::string bag;
  u64 bag_vals[7]{};
  for (usize i = 0; i < 7; ++i) {
    u64 v = 0;
    std::memcpy(&v, reinterpret_cast<const void*>(rsp + 0x60 + 8 * i), 8);
    bag_vals[i] = v;
    if (i != 0) bag += ",";
    bag += fmt_hex(v);
  }
  proxy::typed::trace_try("ONESHOT wrapper_args [rsp+0x60..0x98]=[" + bag + "]");
  for (usize i = 0; i < 7; ++i) {
    const usize p = static_cast<usize>(bag_vals[i]);
    if (p < 0x10000 || proxy::typed::readable_len(p, 0x48) < 0x48) continue;
    u16 tag = 0;
    std::memcpy(&tag, reinterpret_cast<const void*>(p + 0xE), 2);
    proxy::typed::trace_try("ONESHOT bag[" + std::to_string(i) + "]=" + fmt_hex(p) +
                            " word+0xe=" + fmt_hex(tag) + " bytes=" + dump_hex2(p, 0x48));
  }
}

void fault_ctx(EXCEPTION_POINTERS* info, const EXCEPTION_RECORD* rec, usize /*address*/) {
  static std::atomic<u32> done{0};
  if (done.exchange(1, std::memory_order_seq_cst) != 0) return;
  if (rec->ExceptionCode != EXCEPTION_ACCESS_VIOLATION) return;
  if (rec->NumberParameters < 2) return;
  const usize kind = static_cast<usize>(rec->ExceptionInformation[0]);
  const usize target = static_cast<usize>(rec->ExceptionInformation[1]);
  auto* ctx = reinterpret_cast<const u8*>(info->ContextRecord);
  if (ctx == nullptr) {
    proxy::typed::trace_try("FAULTCTX no context record");
    return;
  }
  const usize rip = static_cast<usize>(ctx_u64(ctx, 0xF8));
  const usize rsp = static_cast<usize>(ctx_u64(ctx, 0x98));
  {
    char buf[512];
    std::snprintf(buf, sizeof(buf), "FAULTCTX code=0x%08X access=%s target=%s rip=%s rsp=%s tid=%u",
                  rec->ExceptionCode, kind == 0 ? "read" : "write", fmt_hex(target).c_str(),
                  describe_addr(rip).c_str(), fmt_hex(rsp).c_str(), proxy::typed::current_tid());
    proxy::typed::trace_try(buf);
  }
  usize hits = 0;
  for (usize i = 0; i < 0x400 / 8; ++i) {
    const usize a = rsp + i * 8;
    if (proxy::typed::readable_len(a, 8) < 8) break;
    usize v = 0;
    std::memcpy(&v, reinterpret_cast<const void*>(a), 8);
    if (v == target) {
      proxy::typed::trace_try("FAULTCTX HIT where=stack off=+" + fmt_hex(i * 8) + " at=" + fmt_hex(a));
      if (++hits >= 16) break;
    }
  }
  static constexpr std::pair<const char*, usize> kRegs[] = {
      {"rax", 0x78}, {"rcx", 0x80}, {"rdx", 0x88}, {"rbx", 0x90}, {"rbp", 0xA0},
      {"rsi", 0xA8}, {"rdi", 0xB0}, {"r8", 0xB8},  {"r9", 0xC0},  {"r10", 0xC8},
      {"r11", 0xD0}, {"r12", 0xD8}, {"r13", 0xE0}, {"r14", 0xE8}, {"r15", 0xF0},
  };
  for (const auto& [name, off] : kRegs) {
    const usize v = static_cast<usize>(ctx_u64(ctx, off));
    const usize base = v & ~static_cast<usize>(7);
    if (base < 0x10000 || proxy::typed::readable_len(base, 0x100) < 0x100) continue;
    usize found = 0;
    for (usize i = 0; i < 0x100 / 8; ++i) {
      usize w = 0;
      std::memcpy(&w, reinterpret_cast<const void*>(base + i * 8), 8);
      if (w == target) {
        proxy::typed::trace_try(std::string("FAULTCTX HIT where=") + name + " off=+" + fmt_hex(i * 8) +
                                " base=" + fmt_hex(base));
        ++found;
      }
    }
    if (found == 0) {
      proxy::typed::trace_try(std::string("FAULTCTX MEM reg=") + name + " base=" + fmt_hex(base) +
                              " bytes=" + dump_hex2(base, 0x100));
    }
  }
  proxy::typed::trace_try("FAULTCTX INSN base=" + describe_addr(rip & ~static_cast<usize>(7)) +
                          " bytes=" + dump_hex2(rip & ~static_cast<usize>(7), 0x40));
  proxy::typed::trace_try("FAULTCTX STACK base=" + fmt_hex(rsp) + " bytes=" + dump_hex2(rsp, 0x400));
  proxy::typed::trace_try("FAULTCTX hits=" + std::to_string(hits));
  diaghooks::page_ledger_dump_covering(target, 0);
}

void break_ctx(EXCEPTION_POINTERS* info, usize address) {
  static std::atomic<u32> seen{0};
  if (seen.fetch_add(1, std::memory_order_seq_cst) >= 48) return;
  if (!describe_addr(address).starts_with("IMG+")) return;
  auto* ctx = reinterpret_cast<const u8*>(info->ContextRecord);
  if (ctx == nullptr) return;
  const usize rip = static_cast<usize>(ctx_u64(ctx, 0xF8));
  const usize rsp = static_cast<usize>(ctx_u64(ctx, 0x98));
  {
    char buf[1024];
    std::snprintf(buf, sizeof(buf),
                  "BREAKCTX at=%s rip=%s tid=%u rsp=%s rax=%s rcx=%s rdx=%s rbx=%s rbp=%s rsi=%s rdi=%s "
                  "r8=%s r9=%s r10=%s r11=%s r12=%s r13=%s r14=%s r15=%s eflags=%s",
                  describe_addr(address).c_str(), fmt_hex(rip).c_str(), proxy::typed::current_tid(),
                  fmt_hex(rsp).c_str(), fmt_hex(ctx_u64(ctx, 0x78)).c_str(), fmt_hex(ctx_u64(ctx, 0x80)).c_str(),
                  fmt_hex(ctx_u64(ctx, 0x88)).c_str(), fmt_hex(ctx_u64(ctx, 0x90)).c_str(),
                  fmt_hex(ctx_u64(ctx, 0xA0)).c_str(), fmt_hex(ctx_u64(ctx, 0xA8)).c_str(),
                  fmt_hex(ctx_u64(ctx, 0xB0)).c_str(), fmt_hex(ctx_u64(ctx, 0xB8)).c_str(),
                  fmt_hex(ctx_u64(ctx, 0xC0)).c_str(), fmt_hex(ctx_u64(ctx, 0xC8)).c_str(),
                  fmt_hex(ctx_u64(ctx, 0xD0)).c_str(), fmt_hex(ctx_u64(ctx, 0xD8)).c_str(),
                  fmt_hex(ctx_u64(ctx, 0xE0)).c_str(), fmt_hex(ctx_u64(ctx, 0xE8)).c_str(),
                  fmt_hex(ctx_u64(ctx, 0xF0)).c_str(), fmt_hex(ctx_u32(ctx, 0x44)).c_str());
    proxy::typed::trace_try(buf);
  }
  proxy::typed::trace_try("BREAKCTX INSN base=" + describe_addr(rip - 32) + " bytes=" + dump_hex2(rip - 32, 64));
  if (diaghooks::diag_pso_create() && describe_addr(address) == "IMG+0x5707b8c") {
    proxy::typed::trace_try("PSO DIAG assert rsi=" + fmt_hex(ctx_u64(ctx, 0xA8)) +
                            " rcx=" + fmt_hex(ctx_u64(ctx, 0x80)) + " rax=" + fmt_hex(ctx_u64(ctx, 0x78)));
    proxy::typed::trace_try(diaghooks::diag_dump_pso_ring());
  }
  std::string chain;
  for (usize i = 0; i < 128; ++i) {
    const usize a = rsp + i * 8;
    if (proxy::typed::readable_len(a, 8) < 8) break;
    usize v = 0;
    std::memcpy(&v, reinterpret_cast<const void*>(a), 8);
    const std::string d = describe_addr(v);
    if (d.starts_with("IMG+")) {
      if (!chain.empty()) chain += " ";
      chain += "+" + fmt_hex(i * 8) + "=" + d;
      // count entries: spaces+1 when nonempty
      usize count = 1;
      for (char c : chain)
        if (c == ' ') ++count;
      if (count >= 16) break;
    }
  }
  proxy::typed::trace_try("BREAKCTX CHAIN [" + chain + "]");
  for (const auto& [name, off] : std::array<std::pair<const char*, usize>, 4>{
           {{"rcx", 0x80}, {"rdx", 0x88}, {"r8", 0xB8}, {"r9", 0xC0}}}) {
    const usize p = static_cast<usize>(ctx_u64(ctx, off));
    if (p >= 0x10000 && proxy::typed::readable_len(p, 64) >= 64) {
      proxy::typed::trace_try(std::string("BREAKCTX MEM reg=") + name + " base=" + fmt_hex(p) +
                              " bytes=" + dump_hex2(p, 64));
    }
  }
}

void fatal_extras(EXCEPTION_POINTERS* info, const EXCEPTION_RECORD* rec, u32 code, usize address) {
  const auto& rq5 = proxy::typed::rq5_policy();
  if (rq5.oneshot) oneshot_extras(info, address);
  if (rq5.fault_ctx) fault_ctx(info, rec, address);
  auto* ctx = reinterpret_cast<const u8*>(info->ContextRecord);
  if (ctx != nullptr) {
    const u32 eflags = ctx_u32(ctx, 0x44);
    const usize rsp = static_cast<usize>(ctx_u64(ctx, 0x98));
    usize top0 = 0;
    usize top1 = 0;
    if (proxy::typed::readable_len(rsp, 16) >= 16) {
      std::memcpy(&top0, reinterpret_cast<const void*>(rsp), 8);
      std::memcpy(&top1, reinterpret_cast<const void*>(rsp + 8), 8);
    }
    const auto stack_at = [&](usize off) -> u64 {
      const usize at = rsp + off;
      if (proxy::typed::readable_len(at, 8) < 8) return 0;
      u64 v = 0;
      std::memcpy(&v, reinterpret_cast<const void*>(at), 8);
      return v;
    };
    const usize rip = static_cast<usize>(ctx_u64(ctx, 0xF8));
    if (code == 0xC0000005u && rec->NumberParameters >= 2 && rec->ExceptionInformation[0] == 8 &&
        rec->ExceptionInformation[1] == 0) {
      std::string words;
      for (usize i = 0; i < 8; ++i) {
        if (i != 0) words += ",";
        words += fmt_hex(stack_at(i * 8));
      }
      proxy::typed::trace_try("VEH RIP0 caller=" + describe_addr(rip) + " rsp=" + fmt_hex(rsp) +
                              " stack=[" + words + "] — NULL function pointer; see NULLSLOT/VTAUDIT above");
    }
    {
      char buf[1024];
      std::snprintf(buf, sizeof(buf),
                    "VEH regs rip=%s rsp=%s rax=%s rcx=%s rdx=%s r8=%s r9=%s rbx=%s rbp=%s "
                    "rsi=%s rdi=%s eflags=%s [rsp]=%s [rsp+8]=%s [rsp+0x70]=%s [rsp+0x78]=%s",
                    describe_addr(rip).c_str(), fmt_hex(rsp).c_str(), fmt_hex(ctx_u64(ctx, 0x78)).c_str(),
                    fmt_hex(ctx_u64(ctx, 0x80)).c_str(), fmt_hex(ctx_u64(ctx, 0x88)).c_str(),
                    fmt_hex(ctx_u64(ctx, 0xB8)).c_str(), fmt_hex(ctx_u64(ctx, 0xC0)).c_str(),
                    fmt_hex(ctx_u64(ctx, 0x90)).c_str(), fmt_hex(ctx_u64(ctx, 0xA0)).c_str(),
                    fmt_hex(ctx_u64(ctx, 0xA8)).c_str(), fmt_hex(ctx_u64(ctx, 0xB0)).c_str(),
                    fmt_hex(eflags).c_str(),
                    top0 != 0 ? describe_addr(top0).c_str() : "unreadable",
                    top1 != 0 ? describe_addr(top1).c_str() : "unreadable",
                    fmt_hex(stack_at(0x70)).c_str(), fmt_hex(stack_at(0x78)).c_str());
      proxy::typed::trace_try(buf);
    }
    const auto alloc_table = proxy::typed::env_get("RTC_DIAG_ALLOC_TABLE");
    if (alloc_table && *alloc_table == "1") {
      if (const auto line = alloc_table_line(static_cast<usize>(ctx_u64(ctx, 0xA8)), rip))
        proxy::typed::trace_try(*line);
    }
  }
  if (code == 0xC0000005u && rec->NumberParameters >= 2) {
    const usize kind = static_cast<usize>(rec->ExceptionInformation[0]);
    const usize va = static_cast<usize>(rec->ExceptionInformation[1]);
    const char* k = kind == 0 ? "read" : (kind == 1 ? "write" : (kind == 8 ? "execute(DEP)" : "unknown"));
    proxy::typed::trace_try(std::string("VEH av kind=") + k + " target=" + fmt_hex(va));
    if (kind == 1 && va <= 0x1000) {
      proxy::typed::trace_try("VEH WRITE_SMALL rip=" + describe_addr(address) + " addr=" + fmt_hex(va) +
                              " — last layer null/fail returns:");
      diaghooks::null_ring_dump_last("WRITE_SMALL");
    }
  }
  if (rq5.veh_bytes) proxy::typed::trace_try(code_bytes_line(address));
  proxy::typed::trace_try("VEH ledger[last 12]: " + proxy::typed::ledger_dump_try(12));
  {
    std::unique_lock<std::mutex> lock(g_keys_mutex, std::try_to_lock);
    if (lock.owns_lock()) proxy::typed::trace_try("VEH summary: " + g_keys.summary(24));
  }
}

LONG WINAPI veh_handler(EXCEPTION_POINTERS* info) {
  if (info == nullptr) return EXCEPTION_CONTINUE_SEARCH;
  EXCEPTION_RECORD* rec = info->ExceptionRecord;
  if (rec == nullptr) return EXCEPTION_CONTINUE_SEARCH;
  const u32 code = rec->ExceptionCode;
  const u32 flags = rec->ExceptionFlags;
  const usize address = reinterpret_cast<usize>(rec->ExceptionAddress);

  if (code == EXCEPTION_SINGLE_STEP) {
    auto* ctx = reinterpret_cast<u8*>(info->ContextRecord);
    if (diaghooks::on_single_step_dr0(ctx)) return EXCEPTION_CONTINUE_EXECUTION;
  }
  if (code == EXCEPTION_BREAKPOINT) {
    if (const auto rva = image_rva(address)) {
      if (*rva == 0x5707b8c || *rva == 0xabfe1b || *rva == 0x34c0bd || *rva == 0x193e00f ||
          *rva == 0x14a6390 || *rva == 0x2474606) {
        proxy::typed::trace_try("PSO THREAD WALL at=" + describe_addr(address) +
                                " rva=" + fmt_hex(*rva) + " tid=" +
                                std::to_string(proxy::typed::current_tid()) + " ring:[" +
                                diaghooks::pso_thread_dump() + "]");
        if (*rva == 0x2474606 &&
            g_devreason_logged.fetch_add(1, std::memory_order_seq_cst) == 0) {
          if (const auto reason = diaghooks::device_removed_reason()) {
            proxy::typed::trace_try("DEVREMOVED at=IMG+" + fmt_hex(*rva).substr(2) +
                                    " reason=" + fmt_hex(*reason) + " t_ms=" +
                                    std::to_string(proxy::typed::tick_ms()) + " tid=" +
                                    std::to_string(proxy::typed::current_tid()));
            if (diaghooks::pc_ring_enabled()) {
              proxy::typed::trace_try("PCRING WALL rva=" + fmt_hex(*rva) + " reason=" + fmt_hex(*reason) +
                                      " last:[" + diaghooks::pc_ring_dump(64) + "] create:[" +
                                      diaghooks::pc_create_ring_dump() + "]");
            }
            if (diaghooks::reswrap_enabled()) {
              proxy::typed::trace_try("RESFR WALL rva=" + fmt_hex(*rva) + " reason=" + fmt_hex(*reason) +
                                      " " + diaghooks::resfr_dump());
            }
          }
        }
        if (*rva == 0x2474606 && diaghooks::drain_ctx_enabled()) {
          auto* ctx = reinterpret_cast<const u8*>(info->ContextRecord);
          const usize rdi =
              ctx == nullptr ? 0 : static_cast<usize>(ctx_u64(ctx, 0xB0));
          diaghooks::dump_drain_ctx(address - *rva, proxy::typed::current_tid(), rdi);
        }
      }
    }
    if (proxy::typed::rq5_policy().break_ctx) break_ctx(info, address);
    if (const auto skipped = skip_console_assert(info, address)) {
      proxy::typed::trace_try("VEH skip console assert t_ms=" + std::to_string(proxy::typed::tick_ms()) +
                              " at=" + describe_addr(address) + " -> rip=" +
                              describe_addr(skipped->first) + " (flags: " + skipped->second + "=1)");
      return EXCEPTION_CONTINUE_EXECUTION;
    }
  }

  if (code == 0xE06D7363u) {
    if (proxy::typed::rq5_policy().cpp_throw) cpp_throw_trace(rec, address);
    return EXCEPTION_CONTINUE_SEARCH;
  }

  if (code == 0x406D1388u || code == 0x40010006u || code == 0x4001000Au) {
    return EXCEPTION_CONTINUE_SEARCH;
  }

  void* frames[32]{};
  DWORD hash = 0;
  const usize n = RtlCaptureStackBackTrace(0, 32, frames, &hash);
  std::optional<u32> hit;
  {
    std::unique_lock<std::mutex> lock(g_keys_mutex, std::try_to_lock);
    if (lock.owns_lock()) {
      hit = g_keys.hit(code, hash, address);
    } else {
      hit = 1;
    }
  }
  u32 count = 0;
  if (hit) {
    count = *hit;
  } else {
    if (g_full_table_logged.fetch_add(1, std::memory_order_relaxed) >= 16)
      return EXCEPTION_CONTINUE_SEARCH;
    count = 1;
  }
  switch (level_for(code, count)) {
    case Level::Skip:
      return EXCEPTION_CONTINUE_SEARCH;
    case Level::Repeat:
      proxy::typed::trace_try("VEH repeat code=" + fmt_hex10(code) + " key=" + fmt_hex10(hash) +
                              " count=" + std::to_string(count));
      return EXCEPTION_CONTINUE_SEARCH;
    case Level::Full:
      break;
  }
  {
    char buf[1024];
    std::snprintf(buf, sizeof(buf),
                  "VEH t_ms=%llu code=%s flags=%s at=%s last_typed_call=%s veh_owner=%s tid=%u "
                  "class=%s flag_names=[%s] key=%s n=%u",
                  static_cast<unsigned long long>(proxy::typed::tick_ms()), fmt_hex10(code).c_str(),
                  fmt_hex(flags).c_str(), describe_addr(address).c_str(),
                  proxy::typed::last_call_name(), BRIDGE_PROXY_ALIAS, proxy::typed::current_tid(),
                  exception_class(code), exception_flag_names(flags).c_str(), fmt_hex10(hash).c_str(), count);
    proxy::typed::trace_try(buf);
  }
  {
    std::string bt_line = "VEH bt[" + std::to_string(n) + "]: ";
    for (usize i = 0; i < n; ++i) {
      if (i != 0) bt_line += " <- ";
      bt_line += describe_addr(reinterpret_cast<usize>(frames[i]));
    }
    proxy::typed::trace_try(bt_line);
  }
  if (is_fatalish(code)) fatal_extras(info, rec, code, address);
  return EXCEPTION_CONTINUE_SEARCH;
}

LONG WINAPI uef_handler(EXCEPTION_POINTERS* info) {
  if (info != nullptr) {
    EXCEPTION_RECORD* rec = info->ExceptionRecord;
    if (rec != nullptr) {
      const u32 code = rec->ExceptionCode;
      const u32 flags = rec->ExceptionFlags;
      const usize address = reinterpret_cast<usize>(rec->ExceptionAddress);
      char buf[640];
      std::snprintf(buf, sizeof(buf),
                    "UEF reached t_ms=%llu (no frame handler handled it) code=%s flags=%s at=%s "
                    "last_typed_call=%s veh_owner=%s tid=%u",
                    static_cast<unsigned long long>(proxy::typed::tick_ms()), fmt_hex10(code).c_str(),
                    fmt_hex(flags).c_str(), describe_addr(address).c_str(),
                    proxy::typed::last_call_name(), BRIDGE_PROXY_ALIAS, proxy::typed::current_tid());
      proxy::typed::trace_try(buf);
    }
  }
  const usize p = g_prev_uef.load(std::memory_order_seq_cst);
  if (p != 0) {
    return reinterpret_cast<LONG (*)(EXCEPTION_POINTERS*)>(p)(info);
  }
  return 0;
}

} // namespace

std::string describe_addr(usize addr) {
  HMODULE m = nullptr;
  if (GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                         reinterpret_cast<LPCWSTR>(reinterpret_cast<LPCVOID>(addr)), &m) == 0 ||
      m == nullptr) {
    return fmt_hex(addr) + "(no-module)";
  }
  const usize base = reinterpret_cast<usize>(m);
  const usize img = reinterpret_cast<usize>(GetModuleHandleW(nullptr));
  std::string tag;
  if (base == img) {
    tag = "IMG";
  } else if (base == g_own_base.load(std::memory_order_relaxed) && base != 0) {
    tag = "PROXY";
  } else if (base == g_ntdll_base.load(std::memory_order_relaxed) && base != 0) {
    tag = "NTDLL";
  } else if (base == g_kernelbase_base.load(std::memory_order_relaxed) && base != 0) {
    tag = "KERNELBASE";
  } else if (base == g_kernel32_base.load(std::memory_order_relaxed) && base != 0) {
    tag = "KERNEL32";
  } else {
    tag = "MOD@" + fmt_hex(base);
  }
  return tag + "+" + fmt_hex(addr - base);
}

std::string module_basename(usize addr) {
  HMODULE m = nullptr;
  if (GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                         reinterpret_cast<LPCWSTR>(reinterpret_cast<LPCVOID>(addr)), &m) == 0 ||
      m == nullptr)
    return "?";
  wchar_t buf[260];
  const u32 n = GetModuleFileNameW(m, buf, 260);
  if (n == 0) return "?";
  std::wstring full(buf, buf + (n < 260 ? n : 260));
  const usize pos = full.find_last_of(L"\\/");
  std::wstring base = pos == std::wstring::npos ? full : full.substr(pos + 1);
  std::string out;
  for (wchar_t c : base) out.push_back(static_cast<char>(c < 128 ? c : '?'));
  return out.empty() ? "?" : out;
}

std::string backtrace_string(u32 skip, u32 n_in) {
  const u32 n = n_in < 1 ? 1 : (n_in > 32 ? 32 : n_in);
  void* frames[32]{};
  const usize got = RtlCaptureStackBackTrace(skip, n, frames, nullptr);
  std::string out;
  for (usize i = 0; i < got; ++i) {
    if (i != 0) out += " <- ";
    out += describe_addr(reinterpret_cast<usize>(frames[i]));
  }
  return out;
}

std::optional<std::pair<u8, u64>> guard_state() noexcept { return guard_state_win(); }

void install() {
  HMODULE m = nullptr;
  if (GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                         reinterpret_cast<LPCWSTR>(reinterpret_cast<LPCVOID>(&install)), &m) != 0) {
    g_own_base.store(reinterpret_cast<usize>(m), std::memory_order_relaxed);
  }
  const auto ntdll = widen("ntdll.dll");
  const auto kbase = widen("kernelbase.dll");
  const auto k32 = widen("kernel32.dll");
  g_ntdll_base.store(reinterpret_cast<usize>(GetModuleHandleW(reinterpret_cast<LPCWSTR>(ntdll.data()))), std::memory_order_relaxed);
  g_kernelbase_base.store(reinterpret_cast<usize>(GetModuleHandleW(reinterpret_cast<LPCWSTR>(kbase.data()))), std::memory_order_relaxed);
  g_kernel32_base.store(reinterpret_cast<usize>(GetModuleHandleW(reinterpret_cast<LPCWSTR>(k32.data()))), std::memory_order_relaxed);

  void* h = AddVectoredExceptionHandler(1, veh_handler);
  proxy::typed::trace(std::string("VEH installed ok=") + (h != nullptr ? "true" : "false") +
                      " owner=" + BRIDGE_PROXY_ALIAS);

  if (proxy::typed::rq5_policy().veh_uef) {
    auto prev = SetUnhandledExceptionFilter(uef_handler);
    g_prev_uef.store(reinterpret_cast<usize>(prev), std::memory_order_seq_cst);
    proxy::typed::trace(std::string("UEF observer installed prev_present=") + (prev != nullptr ? "true" : "false"));
  }
}
} // namespace proxy::diagveh

namespace proxy::diaghooks {
bool on_single_step_dr0(void*) noexcept { return false; }
std::string pso_thread_dump() noexcept { return ""; }
std::optional<u32> device_removed_reason() noexcept { return std::nullopt; }
bool pc_ring_enabled() noexcept { return false; }
std::string pc_ring_dump(usize) { return ""; }
std::string pc_create_ring_dump() { return ""; }
bool drain_ctx_enabled() noexcept { return false; }
void dump_drain_ctx(usize, u32, usize) noexcept {}
bool diag_pso_create() noexcept { return false; }
std::string diag_dump_pso_ring() { return ""; }
void null_ring_dump_last(const char*) {}
bool reswrap_enabled() noexcept { return false; }
std::string resfr_dump() { return ""; }
// page_ledger_dump_covering is provided per-module (proxy/diag_hooks.cpp
// default, handlers/diag_hooks_alloc.cpp override for alloc_shim).
} // namespace proxy::diaghooks
