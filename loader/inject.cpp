#include "loader/inject.h"

#include "core/sha256.h"

#include <windows.h>
#include <dbghelp.h>
#include <tlhelp32.h>
#include <winternl.h>

#include <algorithm>
#include <array>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cwchar>
#include <cwctype>
#include <filesystem>
#include <iterator>
#include <string>
#include <vector>
namespace loader {
using core::u8;
using core::u16;
using core::u32;
using core::u64;
using core::usize;

namespace {

constexpr usize kMaxPath = 2048;
constexpr usize kReadChunk = 65536;

// ________________________________ helpers

void out(const char* fmt, ...) {
  va_list args;
  va_start(args, fmt);
  std::vprintf(fmt, args);
  va_end(args);
  std::fflush(stdout);
}

void out_error(const std::string& text) { std::fprintf(stderr, "bridge_launcher: %s\n", text.c_str()); }

template <class... Args>
bool fail(std::string& error, const char* fmt, Args... args) {
  char buffer[768] = {};
  std::snprintf(buffer, sizeof buffer, fmt, args...);
  error = buffer;
  return false;
}

std::wstring widen(const std::string& text) {
  if (text.empty()) return {};
  const int n = MultiByteToWideChar(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), nullptr, 0);
  if (n <= 0) return {};
  std::wstring wide(static_cast<usize>(n), L'\0');
  MultiByteToWideChar(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), wide.data(), n);
  return wide;
}

std::string narrow(const std::wstring& text) {
  if (text.empty()) return {};
  const int n = WideCharToMultiByte(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), nullptr, 0, nullptr, nullptr);
  if (n <= 0) return {};
  std::string narrow(static_cast<usize>(n), '\0');
  WideCharToMultiByte(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), narrow.data(), n, nullptr, nullptr);
  return narrow;
}

std::wstring full_path(const std::wstring& path) {
  wchar_t buffer[kMaxPath] = {};
  const DWORD n = GetFullPathNameW(path.c_str(), static_cast<DWORD>(kMaxPath), buffer, nullptr);
  if (n == 0 || n >= kMaxPath) return path;
  std::wstring full(buffer, n);
  if (full.starts_with(L"\\\\?\\")) full.erase(0, 4);
  return full;
}

bool is_directory(const std::wstring& path) {
  const DWORD attributes = GetFileAttributesW(path.c_str());
  return attributes != INVALID_FILE_ATTRIBUTES && (attributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
}

std::wstring trim_trailing_separator(std::wstring path) {
  while (path.size() > 3 && (path.back() == L'\\' || path.back() == L'/')) path.pop_back();
  return path;
}

std::wstring upper(std::wstring text) {
  for (auto& c : text) c = static_cast<wchar_t>(std::towupper(c));
  return text;
}

std::wstring env_name(const std::wstring& entry) {
  const auto eq = entry.find(L'=', 1);
  return eq == std::wstring::npos ? entry : entry.substr(0, eq);
}

u64 environment_u64(const wchar_t* name) {
  wchar_t buffer[64] = {};
  const DWORD n = GetEnvironmentVariableW(name, buffer, static_cast<DWORD>(std::size(buffer)));
  if (n == 0 || n >= std::size(buffer)) return 0;
  wchar_t* end = nullptr;
  const unsigned long long value = wcstoull(buffer, &end, 10);
  return end != buffer ? value : 0;
}

} // namespace

// Rust std::env::var: an unset name expands to nothing.
std::string expand_env(const std::string& text) {
  std::string result;
  usize pos = 0;
  while (pos < text.size()) {
    const auto open = text.find('%', pos);
    if (open == std::string::npos) {
      result.append(text, pos, std::string::npos);
      break;
    }
    result.append(text, pos, open - pos);
    const auto close = text.find('%', open + 1);
    if (close == std::string::npos) {
      result.append(text, open, std::string::npos);
      break;
    }
    const std::string name = text.substr(open + 1, close - open - 1);
    wchar_t buffer[512] = {};
    const DWORD n = GetEnvironmentVariableW(widen(name).c_str(), buffer, static_cast<DWORD>(std::size(buffer)));
    if (n > 0 && n < std::size(buffer)) result += narrow(std::wstring(buffer, n));
    pos = close + 1;
  }
  return result;
}

const char* explain_exit(u32 code) noexcept {
  switch (code) {
    case 0xC0000135: return "STATUS_DLL_NOT_FOUND: a module is still not found. Some import is not covered by modules.toml (delay-load? dependency of a dependency?) or PATH was not applied. Run `rtc-proxy-build check --exe <image>`.";
    case 0xC0000139: return "STATUS_ENTRYPOINT_NOT_FOUND: a proxy is loaded but lacks an export the image imports. Fix exports/<alias>.txt, rebuild, run `check`.";
    case 0xC000007B: return "STATUS_INVALID_IMAGE_FORMAT: bitness mismatch (a non-x64 DLL in the proxy directory).";
    case 0xC0000142: return "STATUS_DLL_INIT_FAILED: a DLL's init routine failed (a proxy has none besides the static CRT).";
    case 0xC0000005: return "STATUS_ACCESS_VIOLATION: likely a stub returned a value the image dereferences; see the last PFIRST/PARGS lines and README section 2.";
    default: return nullptr;
  }
}

// ________________________________ proxy preflight (child_env::preflight)

bool is_x64_pe(core::span<const u8> image) noexcept {
  if (image.size() < 0x40) return false;
  if (image[0] != 'M' || image[1] != 'Z') return false;
  const u32 lfanew = static_cast<u32>(image[0x3C]) | (static_cast<u32>(image[0x3D]) << 8) |
                     (static_cast<u32>(image[0x3E]) << 16) | (static_cast<u32>(image[0x3F]) << 24);
  if (static_cast<u64>(lfanew) + 6 > image.size()) return false;
  if (std::memcmp(image.data() + lfanew, "PE\0\0", 4) != 0) return false;
  const u16 machine = static_cast<u16>(image[lfanew + 4] | (image[lfanew + 5] << 8));
  return machine == 0x8664;
}

std::vector<std::string> proxy_files(const core::Config& config) {
  std::vector<std::string> files;
  for (const auto& [key, value] : config.section("proxy")) {
    if (key != "modules") files.push_back(value);
  }
  if (files.empty()) {
    std::string list = config.get("proxy", "modules").value_or("");
    usize pos = 0;
    while (pos <= list.size()) {
      const auto comma = list.find(',', pos);
      std::string alias = list.substr(pos, comma == std::string::npos ? std::string::npos : comma - pos);
      const auto first = alias.find_first_not_of(" \t");
      const auto last = alias.find_last_not_of(" \t");
      alias = first == std::string::npos ? "" : alias.substr(first, last - first + 1);
      if (!alias.empty()) files.push_back(alias + ".dll");
      if (comma == std::string::npos) break;
      pos = comma + 1;
    }
  }
  std::sort(files.begin(), files.end());
  files.erase(std::unique(files.begin(), files.end()), files.end());
  return files;
}

namespace {

bool read_file(const std::wstring& path, std::vector<u8>& bytes, std::string& error) {
  HANDLE file = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING,
                            FILE_FLAG_SEQUENTIAL_SCAN, nullptr);
  if (file == INVALID_HANDLE_VALUE) return fail(error, "open failed (err %lu)", GetLastError());
  LARGE_INTEGER size{};
  if (!GetFileSizeEx(file, &size)) {
    const DWORD code = GetLastError();
    CloseHandle(file);
    return fail(error, "size failed (err %lu)", code);
  }
  bytes.resize(static_cast<usize>(size.QuadPart));
  usize done = 0;
  while (done < bytes.size()) {
    DWORD got = 0;
    const DWORD want = static_cast<DWORD>(std::min<usize>(bytes.size() - done, kReadChunk));
    if (!ReadFile(file, bytes.data() + done, want, &got, nullptr)) {
      const DWORD code = GetLastError();
      CloseHandle(file);
      return fail(error, "read failed (err %lu)", code);
    }
    if (got == 0) break;
    done += got;
  }
  CloseHandle(file);
  bytes.resize(done);
  return true;
}

bool preflight_proxy(const std::string& directory, const std::vector<std::string>& files, std::string& error) {
  std::vector<std::string> report;
  usize bad = 0;
  for (const auto& name : files) {
    const std::wstring path = widen(directory) + L"\\" + widen(name);
    std::vector<u8> bytes;
    std::string reason;
    if (!read_file(path, bytes, reason)) {
      report.push_back("proxy MISSING " + name + ": " + reason);
      ++bad;
    } else if (is_x64_pe(bytes)) {
      report.push_back("proxy ok " + name + " (" + std::to_string(bytes.size()) + " bytes)");
    } else {
      report.push_back("proxy BAD " + name + ": not an x64 PE");
      ++bad;
    }
  }
  if (bad > 0) {
    error.clear();
    for (const auto& line : report) {
      if (!error.empty()) error += '\n';
      error += line;
    }
    return false;
  }
  // The oracle prints the per-file report only when the preflight passes.
  for (const auto& line : report) out("%s\n", line.c_str());
  return true;
}

// ________________________________ child environment (child_env::proxy_env_block)

bool proxy_env_block(const std::string& proxy_dir, const std::string& payload_dir, std::vector<wchar_t>& block,
                     std::string& error) {
  const std::wstring dir = trim_trailing_separator(full_path(widen(proxy_dir)));
  if (!is_directory(dir)) return fail(error, "%s is not a directory", narrow(dir).c_str());
  if (dir.find(L';') != std::wstring::npos)
    return fail(error, "proxy_dir contains ';' which would split PATH");
  if (!payload_dir.empty()) {
    const std::wstring payload = trim_trailing_separator(full_path(widen(payload_dir)));
    const std::wstring d = upper(dir);
    const std::wstring p = upper(payload);
    if (d == p || d.starts_with(p + L"\\"))
      return fail(error, "proxy_dir %s is inside the image directory: not allowed", narrow(dir).c_str());
  }

  std::vector<std::wstring> entries;
  wchar_t* parent = GetEnvironmentStringsW();
  if (parent == nullptr) return fail(error, "GetEnvironmentStringsW returned NULL");
  for (const wchar_t* cur = parent; *cur != L'\0'; cur += std::wcslen(cur) + 1) entries.emplace_back(cur);
  FreeEnvironmentStringsW(parent);

  std::vector<std::wstring> rebuilt;
  rebuilt.reserve(entries.size() + 2);
  bool saw_path = false;
  for (auto& entry : entries) {
    const auto eq = entry.find(L'=', 1);
    if (eq == std::wstring::npos) {
      rebuilt.push_back(entry);
      continue;
    }
    const std::wstring name = entry.substr(0, eq);
    if (_wcsicmp(name.c_str(), L"PATH") == 0) {
      saw_path = true;
      std::wstring merged = entry.substr(0, eq + 1) + dir;
      if (entry.size() > eq + 1) merged += L";" + entry.substr(eq + 1);
      rebuilt.push_back(std::move(merged));
    } else if (_wcsicmp(name.c_str(), L"RTC_PROXY_DIR") == 0) {
      // replaced below
    } else {
      rebuilt.push_back(entry);
    }
  }
  if (!saw_path) rebuilt.push_back(L"PATH=" + dir);
  rebuilt.push_back(L"RTC_PROXY_DIR=" + dir);

  std::sort(rebuilt.begin(), rebuilt.end(), [](const std::wstring& a, const std::wstring& b) {
    return upper(env_name(a)) < upper(env_name(b));
  });

  block.clear();
  for (const auto& entry : rebuilt) {
    block.insert(block.end(), entry.begin(), entry.end());
    block.push_back(L'\0');
  }
  block.push_back(L'\0');
  return true;
}

// ________________________________ remote process primitives

template <class T>
bool read_remote(HANDLE process, usize address, T& value, std::string& error) {
  SIZE_T read = 0;
  if (!ReadProcessMemory(process, reinterpret_cast<LPCVOID>(address), &value, sizeof(T), &read) ||
      read != sizeof(T)) {
    return fail(error, "ReadProcessMemory @0x%llx failed (err %lu)", static_cast<unsigned long long>(address),
                GetLastError());
  }
  return true;
}

bool read_remote_bytes(HANDLE process, usize address, void* buffer, usize size, std::string& error) {
  SIZE_T read = 0;
  if (!ReadProcessMemory(process, reinterpret_cast<LPCVOID>(address), buffer, size, &read) || read != size) {
    return fail(error, "ReadProcessMemory @0x%llx failed (err %lu)", static_cast<unsigned long long>(address),
                GetLastError());
  }
  return true;
}

bool write_remote(HANDLE process, usize address, const void* data, usize size, std::string& error) {
  SIZE_T wrote = 0;
  if (!WriteProcessMemory(process, reinterpret_cast<LPVOID>(address), data, size, &wrote) || wrote != size) {
    return fail(error, "WriteProcessMemory @0x%llx failed (err %lu)", static_cast<unsigned long long>(address),
                GetLastError());
  }
  return true;
}

struct ListEntry64 {
  usize flink;
  usize blink;
};

struct UnicodeString64 {
  u16 length;
  u16 maximum;
  u32 padding;
  usize buffer;
};

constexpr usize kPebLdr = 0x18;
constexpr usize kLdrInMemoryOrder = 0x20;
constexpr usize kLdrEntryInMemoryOrder = 0x10;
constexpr usize kLdrEntryDllBase = 0x30;
constexpr usize kLdrEntryBaseName = 0x58;

bool remote_module_base(HANDLE process, usize peb, const std::wstring& wanted, usize& base, std::string& error) {
  usize ldr = 0;
  if (!read_remote(process, peb + kPebLdr, ldr, error)) return false;
  if (ldr == 0) return fail(error, "remote PEB has no loader data");
  const usize head = ldr + kLdrInMemoryOrder;
  ListEntry64 first{};
  if (!read_remote(process, head, first, error)) return false;
  usize link = first.flink;
  for (int i = 0; i < 256; ++i) {
    if (link == head) break;
    if (link == 0 || link < kLdrEntryInMemoryOrder) return fail(error, "invalid remote loader list link");
    const usize entry = link - kLdrEntryInMemoryOrder;
    usize dll_base = 0;
    if (!read_remote(process, entry + kLdrEntryDllBase, dll_base, error)) return false;
    UnicodeString64 name{};
    if (!read_remote(process, entry + kLdrEntryBaseName, name, error)) return false;
    if (name.length != 0 && name.length % 2 == 0 && name.length <= 1024 && name.buffer != 0) {
      std::wstring wname(name.length / 2, L'\0');
      if (!read_remote_bytes(process, name.buffer, wname.data(), name.length, error)) return false;
      if (_wcsicmp(wname.c_str(), wanted.c_str()) == 0) {
        base = dll_base;
        return true;
      }
    }
    ListEntry64 current{};
    if (!read_remote(process, link, current, error)) return false;
    link = current.flink;
  }
  return fail(error, "remote module %ls was not found", wanted.c_str());
}

template <class Fn>
Fn function_cast(FARPROC proc) noexcept {
#pragma warning(push)
#pragma warning(disable : 4191) // FARPROC -> typed pointer: GetProcAddress returns an untyped address.
  return reinterpret_cast<Fn>(proc);
#pragma warning(pop)
}

bool load_remote_layer(HANDLE process, usize peb, const std::string& dll_path, u32 timeout_ms,
                       std::string& error) {
  const std::wstring dll_wide = widen(dll_path);
  const usize dll_bytes = (dll_wide.size() + 1) * sizeof(wchar_t);
  void* remote_path = VirtualAllocEx(process, nullptr, dll_bytes, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
  if (remote_path == nullptr) return fail(error, "VirtualAllocEx failed (err %lu)", GetLastError());
  auto free_path = [&] { VirtualFreeEx(process, remote_path, 0, MEM_RELEASE); };
  if (!write_remote(process, reinterpret_cast<usize>(remote_path), dll_wide.c_str(), dll_bytes, error)) {
    free_path();
    return false;
  }

  const HMODULE kernel32 = GetModuleHandleW(L"kernel32.dll");
  const FARPROC load_library = GetProcAddress(kernel32, "LoadLibraryW");
  if (load_library == nullptr) {
    free_path();
    return fail(error, "GetProcAddress(LoadLibraryW) failed (err %lu)", GetLastError());
  }
  using ThreadStart = DWORD(WINAPI*)(LPVOID);
  HANDLE load_thread = CreateRemoteThread(process, nullptr, 0, function_cast<ThreadStart>(load_library), remote_path, 0,
                                          nullptr);
  if (load_thread == nullptr) {
    free_path();
    return fail(error, "CreateRemoteThread(LoadLibraryW) failed (err %lu)", GetLastError());
  }
  const auto waited = WaitForSingleObject(load_thread, timeout_ms);
  CloseHandle(load_thread);
  free_path();
  if (waited != WAIT_OBJECT_0) return fail(error, "remote LoadLibraryW timed out or failed");

  const auto slash = dll_path.find_last_of("\\/");
  const std::string module_name = slash == std::string::npos ? dll_path : dll_path.substr(slash + 1);
  usize remote_module = 0;
  if (!remote_module_base(process, peb, widen(module_name), remote_module, error)) return false;

  const HMODULE local_module = LoadLibraryW(dll_wide.c_str());
  if (local_module == nullptr) return fail(error, "LoadLibraryW in launcher failed (err %lu)", GetLastError());
  const FARPROC bootstrap = GetProcAddress(local_module, "rtc_layer_bootstrap");
  if (bootstrap == nullptr) {
    FreeLibrary(local_module);
    return fail(error, "rtc_layer_bootstrap export is missing");
  }
  const usize bootstrap_rva = reinterpret_cast<usize>(bootstrap) - reinterpret_cast<usize>(local_module);
  const usize remote_bootstrap = remote_module + bootstrap_rva;

  HANDLE init_thread = CreateRemoteThread(process, nullptr, 0, reinterpret_cast<ThreadStart>(remote_bootstrap),
                                          nullptr, 0, nullptr);
  // The Rust oracle passes NULL as the bootstrap argument; keep that contract.
  if (init_thread == nullptr) {
    FreeLibrary(local_module);
    return fail(error, "CreateRemoteThread(rtc_layer_bootstrap) failed (err %lu)", GetLastError());
  }
  const auto init_wait = WaitForSingleObject(init_thread, timeout_ms);
  if (init_wait != WAIT_OBJECT_0) {
    CloseHandle(init_thread);
    FreeLibrary(local_module);
    return fail(error, "layer bootstrap timed out");
  }
  DWORD init_status = 0;
  const BOOL got_status = GetExitCodeThread(init_thread, &init_status);
  CloseHandle(init_thread);
  FreeLibrary(local_module);
  if (!got_status || init_status == 0) return fail(error, "rtc_layer_bootstrap failed; target will not be resumed");
  return true;
}

bool process_exited(HANDLE process, u32& code) {
  if (WaitForSingleObject(process, 0) != WAIT_OBJECT_0) return false;
  DWORD native = 0;
  if (!GetExitCodeProcess(process, &native)) {
    code = 0xFFFF'FFFF;
    return true;
  }
  code = native;
  return true;
}

bool inject_at_entry(HANDLE process, HANDLE thread, const std::string& dll_path, u32 timeout_ms,
                     std::string& error) {
  PROCESS_BASIC_INFORMATION pbi{};
  const NTSTATUS status = NtQueryInformationProcess(process, ProcessBasicInformation, &pbi, sizeof(pbi), nullptr);
  if (status != 0) return fail(error, "NtQueryInformationProcess failed: 0x%lx", static_cast<unsigned long>(status));

  const usize peb = reinterpret_cast<usize>(pbi.PebBaseAddress);
  usize image_base = 0;
  if (!read_remote(process, peb + 0x10, image_base, error)) return false;
  if (image_base == 0) return fail(error, "remote PEB has a null image base");

  u32 lfanew = 0;
  if (!read_remote(process, image_base + 0x3C, lfanew, error)) return false;
  const usize nt = image_base + lfanew;
  u32 signature = 0;
  if (!read_remote(process, nt, signature, error)) return false;
  if (signature != 0x0000'4550) return fail(error, "bad remote PE signature");
  const usize optional = nt + 24;
  u16 magic = 0;
  if (!read_remote(process, optional, magic, error)) return false;
  if (magic != 0x020B) return fail(error, "target is not a PE32+ image");
  u32 entry_rva = 0;
  if (!read_remote(process, optional + 0x10, entry_rva, error)) return false;
  if (entry_rva == 0) return fail(error, "target has no entry point");
  const usize entry = image_base + entry_rva;

  out("image base 0x%llx, entry point 0x%llx\n", static_cast<unsigned long long>(image_base),
      static_cast<unsigned long long>(entry));

  u8 saved[2] = {};
  if (!read_remote_bytes(process, entry, saved, sizeof saved, error)) return false;
  DWORD old_protect = 0;
  if (!VirtualProtectEx(process, reinterpret_cast<LPVOID>(entry), sizeof saved, PAGE_EXECUTE_READWRITE, &old_protect))
    return fail(error, "VirtualProtectEx on entry point failed (err %lu): mitigation may block the entry spin",
                GetLastError());
  const u8 spin[2] = {0xEB, 0xFE}; // jmp $ : hold the primary thread at the entry point
  if (!write_remote(process, entry, spin, sizeof spin, error)) return false;
  if (!FlushInstructionCache(process, reinterpret_cast<LPCVOID>(entry), sizeof spin))
    return fail(error, "FlushInstructionCache failed (err %lu)", GetLastError());
  if (ResumeThread(thread) == static_cast<DWORD>(-1))
    return fail(error, "ResumeThread failed (err %lu)", GetLastError());

  const u64 started = GetTickCount64();
  for (;;) {
    Sleep(1);
    u32 exit_code = 0;
    if (process_exited(process, exit_code)) {
      const char* extra = explain_exit(exit_code);
      return fail(error, "process exited before entry point, code 0x%08X%s%s", exit_code, extra != nullptr ? ": " : "",
                  extra != nullptr ? extra : "");
    }
    if (SuspendThread(thread) == static_cast<DWORD>(-1))
      return fail(error, "SuspendThread failed (err %lu)", GetLastError());
    CONTEXT context{};
    context.ContextFlags = CONTEXT_CONTROL;
    if (GetThreadContext(thread, &context)) {
      if (context.Rip == entry) break;
    }
    if (ResumeThread(thread) == static_cast<DWORD>(-1))
      return fail(error, "ResumeThread failed while waiting (err %lu)", GetLastError());
    if (GetTickCount64() - started > timeout_ms) return fail(error, "timeout waiting for the entry point");
  }

  out("reached entry point after %llu ms\n", static_cast<unsigned long long>(GetTickCount64() - started));
  if (!load_remote_layer(process, peb, dll_path, timeout_ms, error)) return false;

  if (!write_remote(process, entry, saved, sizeof saved, error)) return false;
  DWORD ignored = 0;
  if (!VirtualProtectEx(process, reinterpret_cast<LPVOID>(entry), sizeof saved, old_protect, &ignored))
    return fail(error, "restoring entry point protection failed (err %lu)", GetLastError());
  if (!FlushInstructionCache(process, reinterpret_cast<LPCVOID>(entry), sizeof saved))
    return fail(error, "FlushInstructionCache after restore failed (err %lu)", GetLastError());
  if (ResumeThread(thread) == static_cast<DWORD>(-1))
    return fail(error, "final ResumeThread failed (err %lu)", GetLastError());
  return true;
}

// ________________________________ hang dump (B0)

struct TargetModule {
  usize base;
  usize size;
  std::wstring name;
};

std::vector<TargetModule> target_modules(u32 pid) {
  std::vector<TargetModule> modules;
  const HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32, pid);
  if (snapshot == INVALID_HANDLE_VALUE) return modules;
  MODULEENTRY32W entry{};
  entry.dwSize = sizeof entry;
  if (Module32FirstW(snapshot, &entry)) {
    do {
      if (entry.th32ProcessID == pid && entry.modBaseAddr != nullptr && entry.modBaseSize > 0) {
        modules.push_back({reinterpret_cast<usize>(entry.modBaseAddr), entry.modBaseSize, entry.szModule});
      }
    } while (Module32NextW(snapshot, &entry));
  }
  CloseHandle(snapshot);
  return modules;
}

// DIAG-cold: only called when the bounded runner has already declared a hang. No symbols are
// loaded from disk; frames are reported as module+RVA using the target's module snapshot.
struct ModuleHit {
  std::string name = "?";
  usize offset = 0;
};

ModuleHit module_for(usize pc, const std::vector<TargetModule>& modules) {
  for (const auto& module : modules) {
    if (pc >= module.base && pc - module.base < module.size) {
      char offset[32] = {};
      std::snprintf(offset, sizeof offset, "%llx", static_cast<unsigned long long>(pc - module.base));
      return {narrow(module.name), static_cast<usize>(std::strtoull(offset, nullptr, 16))};
    }
  }
  return {};
}

void append_stack_frames(HANDLE process, HANDLE thread, const std::vector<TargetModule>& modules,
                         std::string& lines) {
  if (SuspendThread(thread) == static_cast<DWORD>(-1)) {
    lines += "  STACK suspend-failed\n";
    return;
  }
  CONTEXT context{};
  context.ContextFlags = CONTEXT_FULL;
  if (!GetThreadContext(thread, &context)) {
    lines += "  STACK context-failed\n";
  } else {
    STACKFRAME64 frame{};
    frame.AddrPC.Offset = context.Rip;
    frame.AddrPC.Mode = AddrModeFlat;
    frame.AddrStack.Offset = context.Rsp;
    frame.AddrStack.Mode = AddrModeFlat;
    frame.AddrFrame.Offset = context.Rbp;
    frame.AddrFrame.Mode = AddrModeFlat;
    DWORD walked = 0;
    for (; walked < 24; ++walked) {
      if (!StackWalk64(IMAGE_FILE_MACHINE_AMD64, process, thread, &frame, &context, nullptr,
                       SymFunctionTableAccess64, SymGetModuleBase64, nullptr)) {
        break;
      }
      const usize pc = static_cast<usize>(frame.AddrPC.Offset);
      if (pc == 0) break;
      const ModuleHit hit = module_for(pc, modules);
      char line[256] = {};
      std::snprintf(line, sizeof line, "  STACK #%lu pc=0x%llx module=%s+0x%llx\n",
                    static_cast<unsigned long>(walked + 1), static_cast<unsigned long long>(pc),
                    hit.name.c_str(), static_cast<unsigned long long>(hit.offset));
      lines += line;
      if (frame.AddrReturn.Offset == 0) break;
    }
    if (walked == 0) lines += "  STACK walk-unavailable\n";
  }
  (void)ResumeThread(thread);
}

usize dump_hang_threads(u32 pid) {
  const HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
  if (snapshot == INVALID_HANDLE_VALUE) return 0;
  const auto modules = target_modules(pid);
  HANDLE process = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, pid);
  const bool symbols = process != nullptr && SymInitialize(process, nullptr, TRUE) != FALSE;
  std::string lines;
  usize count = 0;
  THREADENTRY32 entry{};
  entry.dwSize = sizeof entry;
  if (Thread32First(snapshot, &entry)) {
    do {
      if (entry.th32OwnerProcessID != pid) continue;
      usize start = 0;
      std::string module_name = "?";
      const HANDLE thread =
          OpenThread(THREAD_QUERY_LIMITED_INFORMATION | THREAD_GET_CONTEXT | THREAD_SUSPEND_RESUME,
                     FALSE, entry.th32ThreadID);
      if (thread != nullptr) {
        (void)NtQueryInformationThread(thread, static_cast<THREADINFOCLASS>(9), &start, sizeof start, nullptr);
      }
      if (start != 0) {
        for (const auto& module : modules) {
          if (start >= module.base && start - module.base < module.size) {
            char offset[32] = {};
            std::snprintf(offset, sizeof offset, "%llx", static_cast<unsigned long long>(start - module.base));
            module_name = narrow(module.name) + " +0x" + offset;
            break;
          }
        }
      }
      char line[512] = {};
      std::snprintf(line, sizeof line, "HANG tid=%lu start=0x%llx module=%s\n", entry.th32ThreadID,
                    static_cast<unsigned long long>(start), module_name.c_str());
      lines += line;
      if (thread != nullptr) {
        if (symbols) {
          append_stack_frames(process, thread, modules, lines);
        } else {
          lines += "  STACK unavailable (process open or SymInitialize failed)\n";
        }
        CloseHandle(thread);
      }
      ++count;
    } while (Thread32Next(snapshot, &entry));
  }
  CloseHandle(snapshot);
  if (process != nullptr) {
    if (symbols) SymCleanup(process);
    CloseHandle(process);
  }

  wchar_t local_app_data[512] = {};
  const DWORD n = GetEnvironmentVariableW(L"LOCALAPPDATA", local_app_data, static_cast<DWORD>(std::size(local_app_data)));
  if (n > 0 && n < std::size(local_app_data)) {
    const std::filesystem::path dir = std::filesystem::path(local_app_data) / L"rtc" / L"logs";
    std::error_code ec;
    std::filesystem::create_directories(dir, ec);
    const std::filesystem::path path = dir / ("hang-" + std::to_string(pid) + ".log");
    std::FILE* file = nullptr;
    if (_wfopen_s(&file, path.c_str(), L"ab") == 0 && file != nullptr) {
      char header[256] = {};
      std::snprintf(header, sizeof header, "HANG dump pid=%lu threads=%zu modules=%zu\n", pid, count, modules.size());
      std::fwrite(header, 1, std::strlen(header), file);
      std::fwrite(lines.data(), 1, lines.size(), file);
      std::fclose(file);
      out("HANG dump pid=%lu threads=%zu modules=%zu -> %s\n", pid, count, modules.size(),
          narrow(path.wstring()).c_str());
    }
  }
  return count;
}

// ________________________________ identity + commit

u64 free_commit_bytes() {
  MEMORYSTATUSEX status{};
  status.dwLength = sizeof status;
  if (!GlobalMemoryStatusEx(&status)) return 0;
  return status.ullAvailPageFile;
}

u64 mib(u64 bytes) { return bytes / (1024 * 1024); }

bool file_sha256(const std::wstring& path, std::array<u8, 32>& digest, std::string& error) {
  HANDLE file = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING,
                            FILE_FLAG_SEQUENTIAL_SCAN, nullptr);
  if (file == INVALID_HANDLE_VALUE) return fail(error, "%s", narrow(path).c_str());
  core::Sha256 hash;
  u8 buffer[kReadChunk] = {};
  for (;;) {
    DWORD read = 0;
    if (!ReadFile(file, buffer, sizeof buffer, &read, nullptr)) {
      const DWORD code = GetLastError();
      CloseHandle(file);
      return fail(error, "read failed (err %lu)", code);
    }
    if (read == 0) break;
    hash.update(core::span<const u8>(buffer, read));
  }
  CloseHandle(file);
  digest = hash.finish();
  return true;
}

// ________________________________ launch

struct Handles {
  HANDLE process = nullptr;
  HANDLE thread = nullptr;
  void close() {
    if (thread != nullptr) CloseHandle(thread);
    if (process != nullptr) CloseHandle(process);
    thread = nullptr;
    process = nullptr;
  }
  ~Handles() { close(); }
};

} // namespace

int launch(const core::Config& config, const wchar_t* config_abs) {
  std::string error;
  const auto exe = config.get("target", "exe");
  if (!exe) {
    out_error("target.exe is missing from config");
    return 2;
  }
  const std::string cwd = config.get("target", "cwd").value_or("");
  const auto dll_rel = config.get("layer", "dll");
  if (!dll_rel) {
    out_error("layer.dll is missing");
    return 2;
  }
  const std::string dll_path = expand_env(*dll_rel);
  const std::wstring dll_wide = full_path(widen(dll_path));
  if (GetFileAttributesW(dll_wide.c_str()) == INVALID_FILE_ATTRIBUTES) {
    out_error("layer DLL " + dll_path + ": missing");
    return 2;
  }
  const u32 timeout_ms =
      static_cast<u32>(config.get_u64("layer", "inject_timeout_ms").value_or(15000));

  if (!config.get("target", "export_name") || !config.get_u64("target", "expect_export_rva")) {
    out_error("target export_name and expect_export_rva are required for v0 identity");
    return 2;
  }

  const std::wstring exe_wide = widen(*exe);
  WIN32_FILE_ATTRIBUTE_DATA attributes{};
  if (!GetFileAttributesExW(exe_wide.c_str(), GetFileExInfoStandard, &attributes)) {
    out_error(*exe + ": open failed");
    return 2;
  }
  const u64 file_size = (static_cast<u64>(attributes.nFileSizeHigh) << 32) | attributes.nFileSizeLow;
  if (const auto expected = config.get_u64("target", "expect_size"); expected && *expected != 0 &&
                                                                          *expected != file_size) {
    out_error("size mismatch: " + std::to_string(file_size) + " != " + std::to_string(*expected));
    return 2;
  }
  if (const auto expected = config.get("target", "expect_sha256"); expected && !expected->empty()) {
    std::array<u8, 32> digest{};
    if (!file_sha256(exe_wide, digest, error)) {
      out_error(error);
      return 2;
    }
    char hex[65] = {};
    for (usize i = 0; i < digest.size(); ++i) std::snprintf(hex + 2 * i, 3, "%02x", digest[i]);
    if (_stricmp(hex, expected->c_str()) != 0) {
      out_error("sha256 mismatch: " + std::string(hex) + " != " + *expected +
                " (the image is not the expected file; refused)");
      return 2;
    }
    out("IDENT sha256 %s\n", hex);
  }

  SetEnvironmentVariableW(L"RTC_CONFIG", config_abs);
  const std::string log_dir = expand_env(config.get("layer", "log_dir").value_or("%LOCALAPPDATA%/rtc/logs"));
  {
    std::error_code ec;
    std::filesystem::create_directories(std::filesystem::path(widen(log_dir)), ec);
    if (ec) {
      out_error("log directory " + log_dir + ": " + ec.message());
      return 2;
    }
  }

  std::wstring command = L"\"" + exe_wide + L"\" " + widen(config.get("target", "args").value_or(""));
  std::vector<wchar_t> command_line(command.begin(), command.end());
  command_line.push_back(L'\0');
  std::vector<wchar_t> env_block;
  DWORD process_flags = CREATE_SUSPENDED;

  if (const auto proxy_dir = config.get("layer", "proxy_dir"); proxy_dir && !proxy_dir->empty()) {
    const auto files = proxy_files(config);
    if (!preflight_proxy(*proxy_dir, files, error)) {
      out_error(error);
      return 2;
    }
    if (!proxy_env_block(*proxy_dir, cwd, env_block, error)) {
      out_error(error);
      return 2;
    }
    process_flags |= CREATE_UNICODE_ENVIRONMENT;
  }

  const u64 required_mb = environment_u64(L"RTC_PREFLIGHT_COMMIT_MB");
  const u64 free_before = free_commit_bytes();
  out("PREFLIGHT free_commit=0x%llx free_mb=%llu required_mb=%llu\n",
      static_cast<unsigned long long>(free_before), static_cast<unsigned long long>(mib(free_before)),
      static_cast<unsigned long long>(required_mb));
  if (required_mb > 0 && mib(free_before) < required_mb) {
    out("PREFLIGHT verdict=REFUSE (not a measurement run)\n");
    return 3;
  }
  out("PREFLIGHT verdict=OK\n");

  STARTUPINFOW startup{};
  startup.cb = sizeof startup;
  PROCESS_INFORMATION process_info{};
  std::wstring cwd_wide = widen(cwd);
  const wchar_t* cwd_ptr = cwd_wide.empty() ? nullptr : cwd_wide.c_str();
  if (!CreateProcessW(exe_wide.c_str(), command_line.data(), nullptr, nullptr, FALSE, process_flags,
                      env_block.empty() ? nullptr : env_block.data(), cwd_ptr, &startup, &process_info)) {
    out_error("CreateProcessW failed (err " + std::to_string(GetLastError()) + ")");
    return 2;
  }
  Handles handles{process_info.hProcess, process_info.hThread};

  out("T0 tick_ms=%llu\n", static_cast<unsigned long long>(GetTickCount64()));
  out("target pid %lu\n", process_info.dwProcessId);

  if (!inject_at_entry(handles.process, handles.thread, narrow(dll_wide), timeout_ms, error)) {
    TerminateProcess(handles.process, 1);
    out_error(error);
    return 2;
  }

  const u64 run_timeout_s = environment_u64(L"RTC_RUN_TIMEOUT_S");
  if (run_timeout_s > 0) {
    const DWORD wait = WaitForSingleObject(handles.process, static_cast<DWORD>(run_timeout_s * 1000));
    if (wait != WAIT_OBJECT_0) {
      out("RUN_TIMEOUT after %llus (no exit; terminating)\n", static_cast<unsigned long long>(run_timeout_s));
      const usize n = dump_hang_threads(process_info.dwProcessId);
      out("RUN_TIMEOUT hang_threads=%zu\n", n);
      TerminateProcess(handles.process, 4);
      WaitForSingleObject(handles.process, 10000);
      return 4;
    }
  } else if (WaitForSingleObject(handles.process, INFINITE) != WAIT_OBJECT_0) {
    out_error("waiting for target process failed");
    return 2;
  }

  u32 exit_code = 0;
  DWORD native_exit = 0;
  if (!GetExitCodeProcess(handles.process, &native_exit)) {
    out_error("GetExitCodeProcess failed (err " + std::to_string(GetLastError()) + ")");
    return 2;
  }
  exit_code = native_exit;
  // The oracle closes both handles before the 8 s commit sample so the kernel is
  // not holding the process object while the pool returns.
  handles.close();
  out("TARGET exit_code=%lu hex=0x%08lx\n", exit_code, exit_code);

  // P-0037/P-0040: the pool returns within ~5 s of the exit; measure once at +8 s.
  Sleep(8000);
  out("COMMIT free_before_mb=%llu free_after_mb=%llu (measured 8 s after exit)\n",
      static_cast<unsigned long long>(mib(free_before)), static_cast<unsigned long long>(mib(free_commit_bytes())));
  if (environment_u64(L"RTC_COMMIT_TRACE") == 1) {
    u64 waited = 8;
    for (const u64 at : {30ull, 120ull}) {
      Sleep(static_cast<DWORD>((at - waited) * 1000));
      waited = at;
      out("COMMIT free_after_%llus_mb=%llu\n", static_cast<unsigned long long>(at),
          static_cast<unsigned long long>(mib(free_commit_bytes())));
    }
  }
  return static_cast<int>(exit_code);
}
} // namespace loader
