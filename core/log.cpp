#include "core/log.h"

#include "core/spsc_ring.h"

#include <windows.h>

#include <atomic>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <type_traits>

namespace core::log {
namespace {
struct Line {
  char b[512];
  u32 n;
};
static_assert(std::is_nothrow_move_constructible_v<Line>);

SpscRing<Line>* g_ring = nullptr;
HANDLE g_file = INVALID_HANDLE_VALUE;
HANDLE g_thread = nullptr;
std::atomic<bool> g_stop{false};

const char* prefix(Level level) noexcept {
  switch (level) {
    case Level::Debug: return "D ";
    case Level::Info: return "I ";
    case Level::Warn: return "W ";
    case Level::Error: return "E ";
  }
  return "? ";
}

void write_line(const Line& line) noexcept {
  if (g_file == INVALID_HANDLE_VALUE) return;
  DWORD written = 0;
  (void)WriteFile(g_file, line.b, line.n, &written, nullptr);
}

DWORD WINAPI sink_thread(LPVOID) noexcept {
  for (;;) {
    const auto line = g_ring->pop();
    if (line) {
      write_line(*line);
      continue;
    }
    if (g_stop.load(std::memory_order_acquire)) break;
    Sleep(1);
  }
  return 0;
}
} // namespace

void init(const wchar_t* directory) noexcept {
  if (g_ring != nullptr) shutdown();
  if (directory == nullptr) return;
  (void)CreateDirectoryW(directory, nullptr);
  wchar_t path[512] = {};
  (void)swprintf(path, 512, L"%ls\\bridge.log", directory);
  g_file = CreateFileW(path, GENERIC_WRITE, FILE_SHARE_READ, nullptr, CREATE_ALWAYS, 0, nullptr);
  static SpscRing<Line> ring(4096);
  g_ring = &ring;
  g_stop.store(false, std::memory_order_release);
  g_thread = CreateThread(nullptr, 0, sink_thread, nullptr, 0, nullptr);
}

void line(Level level, const char* fmt, ...) noexcept {
  if (g_ring == nullptr || fmt == nullptr) return;
  char message[480] = {};
  va_list args;
  va_start(args, fmt);
  const int written = vsnprintf(message, sizeof message, fmt, args);
  va_end(args);
  const char* tag = prefix(level);
  const usize tag_len = std::strlen(tag);
  usize msg_len = written > 0 ? static_cast<usize>(written) : 0;
  if (msg_len >= sizeof message) msg_len = sizeof message - 1;
  if (msg_len > sizeof message - 1 - tag_len) msg_len = sizeof message - 1 - tag_len;

  Line out{};
  std::memcpy(out.b, tag, tag_len);
  std::memcpy(out.b + tag_len, message, msg_len);
  out.b[tag_len + msg_len] = '\n';
  out.n = static_cast<u32>(tag_len + msg_len + 1);
  (void)g_ring->push(out);
}

void shutdown() noexcept {
  if (g_ring == nullptr) return;
  g_stop.store(true, std::memory_order_release);
  if (g_thread != nullptr) {
    (void)WaitForSingleObject(g_thread, 5000);
    (void)CloseHandle(g_thread);
    g_thread = nullptr;
  }
  while (const auto pending = g_ring->pop()) write_line(*pending);
  if (g_file != INVALID_HANDLE_VALUE) {
    (void)CloseHandle(g_file);
    g_file = INVALID_HANDLE_VALUE;
  }
  g_ring = nullptr;
}
} // namespace core::log
