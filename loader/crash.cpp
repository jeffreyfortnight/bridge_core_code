#include "loader/crash.h"

#include "core/log.h"

#include <windows.h>

#include <atomic>
#include <cstdio>
#include <iterator>

namespace loader {
using core::u32;
using core::u64;
using core::usize;

namespace {

constexpr usize kMaxModuleName = 260;
constexpr u32 kMaxVehLines = 32;

u64 image_base() { return reinterpret_cast<u64>(GetModuleHandleW(nullptr)); }

char* module_offset(u64 address, char* out, usize size) noexcept {
  HMODULE module = nullptr;
  const u32 flags = GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT;
  if (GetModuleHandleExW(flags, reinterpret_cast<LPCWSTR>(address), &module) == 0 || module == nullptr) {
    std::snprintf(out, size, "0x%llx", static_cast<unsigned long long>(address));
    return out;
  }
  wchar_t path[kMaxModuleName] = {};
  const DWORD n = GetModuleFileNameW(module, path, static_cast<DWORD>(std::size(path)));
  const wchar_t* name = path;
  if (n > 0 && n < std::size(path)) {
    for (const wchar_t* p = path; *p != L'\0'; ++p) {
      if (*p == L'\\' || *p == L'/') name = p + 1;
    }
  } else {
    name = L"?";
  }
  std::snprintf(out, size, "%ls+0x%llx", name,
                static_cast<unsigned long long>(address - reinterpret_cast<u64>(module)));
  return out;
}

void report(const char* tag, EXCEPTION_POINTERS* info) noexcept {
  if (info == nullptr || info->ExceptionRecord == nullptr) return;
  const u32 code = info->ExceptionRecord->ExceptionCode;
  char at[320] = {};
  describe_address(reinterpret_cast<u64>(info->ExceptionRecord->ExceptionAddress), image_base(), at, sizeof at);
  if (info->ContextRecord == nullptr) {
    core::log::line(core::log::Level::Error, "%s code=%08x at=%s", tag, code, at);
    return;
  }
  const CONTEXT* ctx = info->ContextRecord;
  char rip[320] = {};
  describe_address(ctx->Rip, image_base(), rip, sizeof rip);
  core::log::line(core::log::Level::Error,
                  "%s code=%08x at=%s rip=%s rsp=%llx rax=%llx rcx=%llx rdx=%llx r8=%llx r9=%llx", tag, code, at, rip,
                  static_cast<unsigned long long>(ctx->Rsp), static_cast<unsigned long long>(ctx->Rax),
                  static_cast<unsigned long long>(ctx->Rcx), static_cast<unsigned long long>(ctx->Rdx),
                  static_cast<unsigned long long>(ctx->R8), static_cast<unsigned long long>(ctx->R9));
  if (code == 0xC0000005 && info->ExceptionRecord->NumberParameters >= 2) {
    const auto kind = info->ExceptionRecord->ExceptionInformation[0];
    const auto target = info->ExceptionRecord->ExceptionInformation[1];
    core::log::line(core::log::Level::Error, "%s av=%s target=%llx", tag,
                    kind == 0 ? "read" : kind == 1 ? "write" : "other",
                    static_cast<unsigned long long>(target));
  }
}

LONG WINAPI unhandled(EXCEPTION_POINTERS* info) noexcept {
  report("EXC", info);
  return EXCEPTION_CONTINUE_SEARCH;
}

LONG WINAPI first_chance(EXCEPTION_POINTERS* info) noexcept {
  static std::atomic<u32> seen{0};
  if (info == nullptr || info->ExceptionRecord == nullptr) return EXCEPTION_CONTINUE_SEARCH;
  const u32 code = info->ExceptionRecord->ExceptionCode;
  const bool interesting = (code & 0xC0000000) == 0xC0000000 && code != 0xE0000001;
  if (interesting && seen.fetch_add(1, std::memory_order_relaxed) < kMaxVehLines) report("VEH", info);
  return EXCEPTION_CONTINUE_SEARCH;
}
} // namespace

char* describe_address(u64 address, u64 base, char* out, usize size) noexcept {
  if (base != 0 && address >= base && address - base < 0x8000'0000) {
    std::snprintf(out, size, "IMG+0x%llx", static_cast<unsigned long long>(address - base));
    return out;
  }
  return module_offset(address, out, size);
}

void install_crash() noexcept {
  SetUnhandledExceptionFilter(unhandled);
  AddVectoredExceptionHandler(1, first_chance);
}
} // namespace loader
