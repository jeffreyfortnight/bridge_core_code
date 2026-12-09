#include "loader/proxy_bridge.h"

#include <windows.h>

#include <algorithm>
#include <cstdarg>
#include <cstdio>
#include <cwchar>

namespace loader {
using core::u64;
using core::usize;

namespace {
void appendf(std::string& out, const char* fmt, ...) {
  char buffer[512] = {};
  va_list args;
  va_start(args, fmt);
  const int n = std::vsnprintf(buffer, sizeof buffer, fmt, args);
  va_end(args);
  if (n > 0) out.append(buffer, static_cast<core::usize>(std::min<int>(n, static_cast<int>(sizeof buffer) - 1)));
}

std::string cstr(const char* text) {
  if (text == nullptr) return {};
  usize n = 0;
  while (text[n] != '\0') ++n;
  return std::string(text, n);
}

const char* kind_name(core::u32 kind) {
  switch (kind) {
    case proxy::KIND_TYPED: return "typed";
    case proxy::KIND_STUB: return "stub";
    case proxy::KIND_FORWARD: return "forward";
    default: return "?";
  }
}

template <class Fn>
Fn function_cast(FARPROC proc) noexcept {
#pragma warning(push)
#pragma warning(disable : 4191) // FARPROC -> typed pointer: GetProcAddress returns an untyped address.
  return reinterpret_cast<Fn>(proc);
#pragma warning(pop)
}
} // namespace

std::optional<ProxyBridge> ProxyBridge::from_config(const core::Config& config) {
  std::vector<Mod> mods;
  std::string list = config.get("proxy", "modules").value_or("");
  usize pos = 0;
  while (pos <= list.size()) {
    const auto comma = list.find(',', pos);
    std::string alias = list.substr(pos, comma == std::string::npos ? std::string::npos : comma - pos);
    const auto first = alias.find_first_not_of(" \t");
    const auto last = alias.find_last_not_of(" \t");
    alias = first == std::string::npos ? "" : alias.substr(first, last - first + 1);
    if (!alias.empty()) {
      Mod mod;
      mod.alias = alias;
      mod.dll = config.get("proxy", alias).value_or(alias + ".dll");
      mod.wide.assign(mod.dll.begin(), mod.dll.end());
      mods.push_back(std::move(mod));
    }
    if (comma == std::string::npos) break;
    pos = comma + 1;
  }
  if (mods.empty()) return std::nullopt;
  ProxyBridge bridge;
  bridge.mods_ = std::move(mods);
  return bridge;
}

const proxy::Info* ProxyBridge::resolve(Mod& mod) noexcept {
  if (mod.info == nullptr) {
    const HMODULE module = GetModuleHandleW(mod.wide.c_str());
    if (module == nullptr) return nullptr;
    const FARPROC proc = GetProcAddress(module, "rtc_proxy_info");
    if (proc == nullptr) return nullptr;
    const auto info_fn = function_cast<const proxy::Info* (*)()>(proc);
    mod.info = info_fn();
  }
  return mod.info;
}

void ProxyBridge::tick(double seconds, std::string& out) {
  for (auto& mod : mods_) {
    const proxy::Info* info = resolve(mod);
    if (info == nullptr) {
      if (!mod.missing && seconds > 2.0) {
        mod.missing = true;
        appendf(out, "PMISS module=%s dll=%s\n", mod.alias.c_str(), mod.dll.c_str());
      }
      continue;
    }
    if (info->abi != proxy::ABI_VERSION) {
      if (!mod.bad_abi) {
        mod.bad_abi = true;
        appendf(out, "PERR module=%s abi=%u expected=%u\n", mod.alias.c_str(), info->abi, proxy::ABI_VERSION);
      }
      continue;
    }
    const usize n = info->n;
    if (!mod.announced) {
      mod.announced = true;
      mod.seen.assign(n, false);
      mod.prev.assign(n, 0);
      appendf(out, "PROXY module=%s dll=%s abi=%u n=%u\n", mod.alias.c_str(), mod.dll.c_str(), info->abi, info->n);
    }
    std::string calls;
    for (usize i = 0; i < n && i < mod.seen.size(); ++i) {
      const proxy::Slot& slot = info->slots[i];
      const u64 count = slot.calls.load(std::memory_order_relaxed);
      if (count > mod.prev[i]) {
        appendf(calls, "%s:%llu,", cstr(slot.name).c_str(), static_cast<unsigned long long>(count - mod.prev[i]));
        mod.prev[i] = count;
      }
      if (count > 0 && !mod.seen[i]) {
        mod.seen[i] = true;
        const proxy::Sample& sample = slot.samples[0];
        appendf(out, "PFIRST module=%s symbol=%s kind=%s fwd_hits=%llu caller_rva=0x%llx ret=0x%llx a=0x%llx,0x%llx,0x%llx,0x%llx\n",
                mod.alias.c_str(), cstr(slot.name).c_str(), kind_name(slot.kind),
                static_cast<unsigned long long>(slot.fwd_hits.load(std::memory_order_relaxed)),
                static_cast<unsigned long long>(sample.caller_rva.load(std::memory_order_relaxed)),
                static_cast<unsigned long long>(sample.ret.load(std::memory_order_relaxed)),
                static_cast<unsigned long long>(sample.args[0].load(std::memory_order_relaxed)),
                static_cast<unsigned long long>(sample.args[1].load(std::memory_order_relaxed)),
                static_cast<unsigned long long>(sample.args[2].load(std::memory_order_relaxed)),
                static_cast<unsigned long long>(sample.args[3].load(std::memory_order_relaxed)));
      }
    }
    if (!calls.empty()) {
      appendf(out, "PT t=%.3f module=%s calls=%s\n", seconds, mod.alias.c_str(), calls.c_str());
    }
  }
}
void ProxyBridge::dump_args(const char* alias, const proxy::Info& info, std::string& out) {
  for (usize i = 0; i < info.n; ++i) {
    const proxy::Slot& slot = info.slots[i];
    const u64 calls = slot.calls.load(std::memory_order_relaxed);
    const usize k = static_cast<usize>(std::min<u64>(calls, proxy::SAMPLES));
    for (usize j = 0; j < k; ++j) {
      const proxy::Sample& sample = slot.samples[j];
      appendf(out,
              "PARGS module=%s symbol=%s calls=%llu n=%zu a=0x%llx,0x%llx,0x%llx,0x%llx caller_rva=0x%llx ret=0x%llx\n",
              alias, cstr(slot.name).c_str(), static_cast<unsigned long long>(calls), j,
              static_cast<unsigned long long>(sample.args[0].load(std::memory_order_relaxed)),
              static_cast<unsigned long long>(sample.args[1].load(std::memory_order_relaxed)),
              static_cast<unsigned long long>(sample.args[2].load(std::memory_order_relaxed)),
              static_cast<unsigned long long>(sample.args[3].load(std::memory_order_relaxed)),
              static_cast<unsigned long long>(sample.caller_rva.load(std::memory_order_relaxed)),
              static_cast<unsigned long long>(sample.ret.load(std::memory_order_relaxed)));
    }
  }
}

void ProxyBridge::dump_args(std::string& out) {
  for (auto& mod : mods_) {
    const proxy::Info* info = resolve(mod);
    if (info == nullptr || info->abi != proxy::ABI_VERSION) continue;
    dump_args(mod.alias.c_str(), *info, out);
  }
}
} // namespace loader
