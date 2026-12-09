// R2: C++ port of proxy/crates/rtc-proxy/src/typed_xapu.rs (XApu pipeline +
// ACP->XApu bridge state). Format strings mirror the Rust oracle.
#include "proxy/handlers/audio_x.h"

#include "proxy/typed_common.h"

#include <windows.h>

#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <string>
#include <utility>
#include <vector>

namespace proxy::xapu {
namespace {

// Local copies: winerror.h macros would expand over any same-named
// declaration after <windows.h>.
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
inline constexpr i32 S_OK = 0;
inline constexpr i32 E_NOTIMPL = static_cast<i32>(0x80004001u);
inline constexpr i32 E_POINTER = static_cast<i32>(0x80004003u);
inline constexpr i32 E_INVALIDARG = static_cast<i32>(0x80070057u);

#ifdef E_OUTOFMEMORY
#undef E_OUTOFMEMORY
#endif
inline constexpr i32 E_OUTOFMEMORY = static_cast<i32>(0x8007000Eu);
inline constexpr i32 XAPU_E_QUEUE_FULL = static_cast<i32>(0x8AC81000u);
inline constexpr i32 XAPU_E_PENDING_RESULTS = static_cast<i32>(0x8AC81001u);
inline constexpr i32 XAPU_E_INVALID_COMMAND = static_cast<i32>(0x8AC81002u);
inline constexpr i32 XAPU_E_INVALID_STREAM = static_cast<i32>(0x8AC81003u);
inline constexpr i32 XAPU_E_PROCESSING_ERROR = static_cast<i32>(0x8AC81007u);

inline constexpr u32 kOptionResultReadyEvent = 8;
inline constexpr usize kPage = 0x1000;
inline constexpr u32 kMemReserveCommit = 0x3000;
inline constexpr u32 kMemRelease = 0x8000;
inline constexpr u32 kPageReadwrite = 0x04;
inline constexpr u32 kStOutputReady = 1;
inline constexpr u32 kOptSignalOnCompletion = 1;
inline constexpr u32 kNoTruncation = 0xFFFFFFFFu;

std::string fmt_hex(usize v) {
  char buf[32];
  std::snprintf(buf, sizeof(buf), "0x%llx", static_cast<unsigned long long>(v));
  return buf;
}
std::string fmt_ptr(const void* p) { return fmt_hex(reinterpret_cast<usize>(p)); }

u32 rd32(const u8* b, usize off) noexcept {
  u32 v;
  std::memcpy(&v, b + off, 4);
  return v;
}
u64 rd64(const u8* b, usize off) noexcept {
  u64 v;
  std::memcpy(&v, b + off, 8);
  return v;
}
float rd32f(const u8* b, usize off) noexcept {
  float v;
  std::memcpy(&v, b + off, 4);
  return v;
}
void wr32(u8* b, usize off, u32 v) noexcept { std::memcpy(b + off, &v, 4); }
void wr64(u8* b, usize off, u64 v) noexcept { std::memcpy(b + off, &v, 8); }
void wr32f(u8* b, usize off, float v) noexcept { std::memcpy(b + off, &v, 4); }

std::array<u8, RESULT_BYTES> zero_result() noexcept { return {}; }

struct BuiltResult {
  std::array<u8, RESULT_BYTES> result;
  i32 hr;
};

BuiltResult build_activate_result(Connection& c, u32 stream, void* cmd) {
  const std::vector<u8> b =
      proxy::typed::read_bytes_guarded(reinterpret_cast<usize>(cmd), ACTIVATE_BYTES);
  if (b.size() < ACTIVATE_BYTES) return {zero_result(), E_INVALIDARG};
  const u32 channels = rd32(b.data(), 24);
  const u64 proc_len = rd32(b.data(), 44);
  const u64 proc_buf = rd64(b.data(), 48);
  if (channels < 1 || channels > 2) return {zero_result(), E_INVALIDARG};
  if (c.process_type != 1 && (proc_len % 16 != 0 || proc_buf % 16 != 0 || !in_base(c, proc_buf, proc_len)))
    return {zero_result(), E_INVALIDARG};
  Stream& s = c.streams[stream];
  s.channels = channels;
  s.start_pitch = rd32f(b.data(), 40);
  s.active = true;
  auto r = echo_only_result(b.data());
  wr32(r.data(), 24, kStOutputReady);
  wr32(r.data(), 44, static_cast<u32>(S_OK));
  wr32f(r.data(), 64, s.start_pitch);
  return {r, S_OK};
}

BuiltResult build_process_result(Connection& c, u32 stream, void* cmd) {
  const std::vector<u8> b =
      proxy::typed::read_bytes_guarded(reinterpret_cast<usize>(cmd), PROCESS_BYTES);
  if (b.size() < PROCESS_BYTES) return {zero_result(), E_INVALIDARG};
  const u32 first_frame = rd32(b.data(), 32);
  const u32 frame_req = rd32(b.data(), 36);
  const u64 in_len = rd32(b.data(), 40);
  const u64 in_ptr = rd64(b.data(), 44);
  const u64 max_out = rd32(b.data(), 52);
  const u64 out_ptr = rd64(b.data(), 56);
  const float target_pitch = rd32f(b.data(), 28);
  if (in_len % 16 != 0 || max_out % 16 != 0 || in_ptr % 16 != 0 || out_ptr % 16 != 0)
    return {zero_result(), E_INVALIDARG};
  if (!in_base(c, in_ptr, in_len) || !in_base(c, out_ptr, max_out)) {
    proxy::typed::trace("XApuProcess buffer OUTSIDE baseData -> E_INVALIDARG");
    return {zero_result(), E_INVALIDARG};
  }
  u64 ch = 1;
  if (const auto it = c.streams.find(stream); it != c.streams.end()) ch = it->second.channels;
  const u64 cap_frames = max_out / (ch * 4);
  u64 frames = c.process_type == 1 ? 960 : c.max_frame_out;
  if (frame_req != kNoTruncation) frames = frames < frame_req ? frames : frame_req;
  frames = frames < cap_frames ? frames : cap_frames;
  if (first_frame > 0) frames = 0;
  const u32 out_len = static_cast<u32>(frames * ch * 4);
  if (out_len > 0) {
    if (proxy::typed::writable_len(static_cast<usize>(out_ptr), out_len) < out_len)
      return {zero_result(), XAPU_E_PROCESSING_ERROR};
    std::memset(reinterpret_cast<void*>(static_cast<usize>(out_ptr)), 0, out_len);
  }
  auto r = echo_only_result(b.data());
  wr32(r.data(), 24, kStOutputReady);
  wr64(r.data(), 28, 0);
  wr64(r.data(), 36, 1);
  wr32(r.data(), 44, static_cast<u32>(S_OK));
  wr32(r.data(), 48, static_cast<u32>(frames));
  wr32(r.data(), 52, out_len);
  wr64(r.data(), 56, out_ptr);
  wr32f(r.data(), 64, c.process_type == 1 ? 1.0f : target_pitch);
  wr32(r.data(), 68, static_cast<u32>(in_len));
  wr64(r.data(), 72, in_ptr);
  return {r, S_OK};
}

} // namespace

bool bridge_on() noexcept {
  static const bool on = [] {
    const auto v = proxy::typed::env_get("RTC_APU_ACP_XAPU_BRIDGE");
    return v && *v == "1";
  }();
  return on;
}
u32 bridge_frames() noexcept {
  static const u32 frames = [] {
    const auto v = proxy::typed::env_get("RTC_APU_BRIDGE_FRAMES");
    return v ? static_cast<u32>(std::strtoul(v->c_str(), nullptr, 10)) : 0u;
  }();
  return frames;
}
u32 bridge_channels() noexcept {
  static const u32 channels = [] {
    const auto v = proxy::typed::env_get("RTC_APU_BRIDGE_CHANNELS");
    return v ? static_cast<u32>(std::strtoul(v->c_str(), nullptr, 10)) : 1u;
  }();
  return channels;
}
bool xapu_pipeline_enabled() noexcept {
  static const bool on = [] {
    const auto v = proxy::typed::env_get("RTC_APU_XAPU_PIPELINE");
    return v && *v == "1";
  }();
  return on;
}

std::atomic<u32> g_owed{0};
std::atomic<u32> g_bridge_seq{0};
std::mutex g_live_mutex;
std::vector<usize> g_live; // live connection handles

usize round_page(usize n) noexcept { return (n + kPage - 1) & ~(kPage - 1); }

std::array<u8, RESULT_BYTES> echo_only_result(const u8* id) noexcept {
  std::array<u8, RESULT_BYTES> r{};
  std::memcpy(r.data(), id, CMD_ID_BYTES);
  return r;
}

bool in_base(const Connection& c, u64 p, u64 len) noexcept {
  return p != 0 && p >= c.base && p + len >= p && p + len <= c.base + c.base_len;
}

std::array<u8, RESULT_BYTES> synth_result(Connection& c) {
  const usize n = c.tail_cursor % (BRIDGE_TAIL / BRIDGE_SLICE);
  c.tail_cursor += 1;
  const u64 out_ptr = c.tail + n * BRIDGE_SLICE;
  const u64 in_ptr = out_ptr + 2048;
  const u32 seq = g_bridge_seq.fetch_add(1, std::memory_order_seq_cst) + 1;
  auto r = zero_result();
  wr32(r.data(), 0, 3);
  wr32(r.data(), 4, 0);
  wr32(r.data(), 8, seq);
  wr32(r.data(), 12, 0);
  wr64(r.data(), 16, 0);
  wr32(r.data(), 24, kStOutputReady);
  wr64(r.data(), 28, 0);
  wr64(r.data(), 36, 1);
  wr32(r.data(), 44, static_cast<u32>(S_OK));
  const u64 ch = bridge_channels() > 0 ? bridge_channels() : 1;
  const u64 want_frames = bridge_frames();
  const usize out_len = want_frames > 0
                            ? static_cast<usize>((want_frames * ch * 4) < BRIDGE_SLICE ? want_frames * ch * 4
                                                                                        : BRIDGE_SLICE)
                            : 0;
  const bool in_our_tail = n * BRIDGE_SLICE + out_len <= c.tail_len;
  if (out_len > 0 && in_our_tail) {
    std::memset(reinterpret_cast<void*>(static_cast<usize>(out_ptr)), 0, out_len);
  }
  const u32 out_len32 = (out_len > 0 && in_our_tail) ? static_cast<u32>(out_len) : 0;
  wr32(r.data(), 48, static_cast<u32>(out_len32 / (ch * 4)));
  wr32(r.data(), 52, out_len32);
  wr64(r.data(), 56, out_ptr);
  wr32f(r.data(), 64, 1.0f);
  wr32(r.data(), 68, 16);
  wr64(r.data(), 72, in_ptr);
  return r;
}

} // namespace proxy::xapu

extern "C" proxy::xapu::u32 rtc_xapu_bridge_owe(proxy::xapu::u32 n) {
  using namespace proxy::xapu;
  if (!bridge_on()) return 0;
  {
    std::lock_guard<std::mutex> lock(g_live_mutex);
    if (!g_live.empty()) {
      for (usize h : g_live) {
        auto* c = reinterpret_cast<Connection*>(h);
        for (u32 i = 0; i < n; ++i) c->results.push_back(synth_result(*c));
        if (c->event != 0) SetEvent(reinterpret_cast<void*>(c->event));
      }
      proxy::typed::trace("BRIDGE push tid=" + std::to_string(GetCurrentThreadId()) + " +" + std::to_string(n) +
                   " -> live=" + std::to_string(g_live.size()) + " (owed closed)");
      return 0;
    }
  }
  const u32 v = g_owed.fetch_add(n, std::memory_order_seq_cst) + n;
  proxy::typed::trace("BRIDGE owe tid=" + std::to_string(GetCurrentThreadId()) + " +" + std::to_string(n) +
               " -> owed=" + std::to_string(v));
  return v;
}

extern "C" proxy::xapu::u32 rtc_xapu_bridge_live() {
  using namespace proxy::xapu;
  std::lock_guard<std::mutex> lock(g_live_mutex);
  return static_cast<proxy::xapu::u32>(g_live.size());
}

extern "C" proxy::xapu::i32 rtc_typed_xapu_connect(const void* params, void* data, void** handle_out) {
  using namespace proxy::xapu;
  proxy::typed::ensure_init();
  if (!proxy::typed::apu_bridge_enabled()) {
    proxy::typed::trace("XApuConnect params=" + fmt_ptr(params) + " data=" + fmt_ptr(data) +
                 " -> E_NOTIMPL (RTC_APU off)");
    return E_NOTIMPL;
  }
  if (params == nullptr || data == nullptr || handle_out == nullptr) return E_POINTER;
  if (proxy::typed::writable_len(reinterpret_cast<usize>(data), CONNECT_OUTPUT_BYTES) < CONNECT_OUTPUT_BYTES)
    return E_POINTER;
  const std::vector<u8> input =
      proxy::typed::read_bytes_guarded(reinterpret_cast<usize>(params), CONNECT_INPUT_BYTES);
  if (input.size() < CONNECT_INPUT_BYTES) return E_POINTER;
  const usize base_len = rd32(input.data(), INPUT_BASE_DATA_LENGTH);
  const u32 options = rd32(input.data(), INPUT_OPTIONS);
  if (base_len == 0) {
    proxy::typed::trace("XApuConnect input=" + proxy::typed::hex(input.data(), input.size()) +
                 " -> E_INVALIDARG (baseDataLength=0)");
    return E_INVALIDARG;
  }
  const u32 process_type = rd32(input.data(), 0);
  const u32 max_streams = rd32(input.data(), 4);
  const u32 max_queued = rd32(input.data(), 8);
  const u32 max_frame_out = rd32(input.data(), 16);
  if (xapu_pipeline_enabled() &&
      !((process_type >= 1 && process_type <= 3) && (max_streams >= 1 && max_streams <= 500) &&
        (max_queued >= 1 && max_queued <= 16) &&
        (process_type == 1 || max_frame_out == 256 || max_frame_out == 480 || max_frame_out == 512 ||
         max_frame_out == 960 || max_frame_out == 1024))) {
    proxy::typed::trace("XApuConnect pt=" + std::to_string(process_type) +
                 " streams=" + std::to_string(max_streams) + " queued=" + std::to_string(max_queued) +
                 " frames=" + std::to_string(max_frame_out) + " -> E_INVALIDARG");
    return E_INVALIDARG;
  }
  const usize want = round_page(base_len) + (bridge_on() ? BRIDGE_TAIL : 0);
  void* base = VirtualAlloc(nullptr, want, kMemReserveCommit, kPageReadwrite);
  if (base == nullptr) {
    proxy::typed::trace("XApuConnect baseDataLength=" + fmt_hex(base_len) +
                 " -> E_OUTOFMEMORY (commit " + fmt_hex(want) + ")");
    return E_OUTOFMEMORY;
  }
  void* event = (options & kOptionResultReadyEvent) != 0 ? CreateEventW(nullptr, 1, 0, nullptr) : nullptr;
  const usize tail = reinterpret_cast<usize>(base) + round_page(base_len);
  auto* conn = new Connection();
  conn->base = reinterpret_cast<usize>(base);
  conn->base_len = base_len;
  conn->event = reinterpret_cast<usize>(event);
  conn->options = options;
  conn->process_type = process_type;
  conn->max_streams = max_streams;
  conn->max_queued = max_queued;
  conn->max_frame_out = max_frame_out;
  conn->tail = tail;
  conn->tail_len = bridge_on() ? BRIDGE_TAIL : 0;
  void* handle = conn;
  const u64 base_val = reinterpret_cast<u64>(base);
  std::memcpy(data, &base_val, 8);
  const u64 event_val = reinterpret_cast<u64>(event);
  std::memcpy(static_cast<u8*>(data) + 8, &event_val, 8);
  *handle_out = handle;
  {
    std::lock_guard<std::mutex> lock(g_live_mutex);
    g_live.push_back(reinterpret_cast<usize>(handle));
  }
  if (bridge_on()) {
    const u32 owed = g_owed.exchange(0, std::memory_order_seq_cst);
    if (owed > 0) {
      for (u32 i = 0; i < owed; ++i) conn->results.push_back(synth_result(*conn));
      if (conn->event != 0) SetEvent(reinterpret_cast<void*>(conn->event));
      proxy::typed::trace("BRIDGE flush tid=" + std::to_string(GetCurrentThreadId()) +
                   " owed=" + std::to_string(owed) + " -> queue=" + std::to_string(conn->results.size()) +
                   " handle=" + fmt_ptr(handle) + " tail=" + fmt_hex(tail));
    }
  }
  proxy::typed::trace("XApuConnect input=" + proxy::typed::hex(input.data(), input.size()) +
               " baseData=" + fmt_ptr(base) + " len=" + fmt_hex(base_len) + " event=" + fmt_ptr(event) +
               " options=" + fmt_hex(options) + " pt=" + std::to_string(process_type) +
               " streams=" + std::to_string(max_streams) + " queued=" + std::to_string(max_queued) +
               " frames=" + std::to_string(max_frame_out) + " handle=" + fmt_ptr(handle) +
               " -> S_OK (DIAG silent-audio, decode not emulated)");
  return S_OK;
}

extern "C" proxy::xapu::i32 rtc_typed_xapu_disconnect(void* handle) {
  using namespace proxy::xapu;
  proxy::typed::ensure_init();
  if (!proxy::typed::apu_bridge_enabled()) return E_NOTIMPL;
  if (handle == nullptr) return E_POINTER;
  auto* c = reinterpret_cast<Connection*>(handle);
  if (xapu_pipeline_enabled() && !c->results.empty()) {
    proxy::typed::trace("XApuDisconnect handle=" + fmt_ptr(handle) +
                 " pending_results=" + std::to_string(c->results.size()) + " -> XAPU_E_PENDING_RESULTS");
    return XAPU_E_PENDING_RESULTS;
  }
  const usize base = c->base;
  const usize base_len = c->base_len;
  const usize event = c->event;
  {
    // Held until the Connection is gone: owe() pushes under the same lock.
    std::lock_guard<std::mutex> lock(g_live_mutex);
    std::erase(g_live, reinterpret_cast<usize>(handle));
    if (base != 0) VirtualFree(reinterpret_cast<void*>(base), 0, kMemRelease);
    if (event != 0) CloseHandle(reinterpret_cast<void*>(event));
    delete c;
  }
  proxy::typed::trace("XApuDisconnect handle=" + fmt_ptr(handle) + " base=" + fmt_hex(base) +
               " len=" + fmt_hex(base_len) + " event=" + fmt_hex(event) + " -> S_OK (released)");
  return S_OK;
}

extern "C" proxy::xapu::i32 rtc_typed_xapu_enqueue_command(void* handle, void* command,
                                                          proxy::xapu::u32* total_out) {
  using namespace proxy::xapu;
  proxy::typed::ensure_init();
  if (!proxy::typed::apu_bridge_enabled() || !xapu_pipeline_enabled()) return E_NOTIMPL;
  if (handle == nullptr || command == nullptr) return E_POINTER;
  auto* c = reinterpret_cast<Connection*>(handle);
  const std::vector<u8> head =
      proxy::typed::read_bytes_guarded(reinterpret_cast<usize>(command), CMD_ID_BYTES);
  if (head.size() < CMD_ID_BYTES) return E_INVALIDARG;
  const u32 typ = rd32(head.data(), 0);
  const u32 stream = rd32(head.data(), 4);
  const u32 options = rd32(head.data(), 12);
  if (stream >= c->max_streams) return XAPU_E_INVALID_STREAM;
  if (typ < 1 || typ > 5 || typ == 4) return XAPU_E_INVALID_COMMAND;
  const u32 pending = c->streams[stream].pending;
  if (pending >= c->max_queued) return XAPU_E_QUEUE_FULL;
  BuiltResult built;
  if (typ == 1) {
    built = build_activate_result(*c, stream, command);
  } else if (typ == 3) {
    built = build_process_result(*c, stream, command);
  } else {
    built = {echo_only_result(head.data()), S_OK};
  }
  if (built.hr != S_OK) return built.hr;
  c->streams[stream].pending += 1;
  c->total_commands += 1;
  c->results.push_back(built.result);
  if (total_out != nullptr && proxy::typed::writable_len(reinterpret_cast<usize>(total_out), 4) == 4) {
    std::memcpy(total_out, &c->total_commands, 4);
  }
  if ((options & kOptSignalOnCompletion) != 0 && c->event != 0) {
    SetEvent(reinterpret_cast<void*>(c->event));
  }
  proxy::typed::trace("XApuEnqueue type=" + std::to_string(typ) + " stream=" + std::to_string(stream) +
               " seq=" + std::to_string(rd32(head.data(), 8)) + " ctx=" + fmt_hex(static_cast<usize>(rd64(head.data(), 16))) +
               " -> S_OK total=" + std::to_string(c->total_commands));
  return S_OK;
}

extern "C" proxy::xapu::i32 rtc_typed_xapu_dequeue_result(void* handle, void* result) {
  using namespace proxy::xapu;
  proxy::typed::ensure_init();
  if (!proxy::typed::apu_bridge_enabled() || !xapu_pipeline_enabled()) return E_NOTIMPL;
  if (handle == nullptr || result == nullptr) return E_POINTER;
  if (proxy::typed::writable_len(reinterpret_cast<usize>(result), RESULT_BYTES) < RESULT_BYTES) return E_POINTER;
  auto* c = reinterpret_cast<Connection*>(handle);
  std::array<u8, RESULT_BYTES> r;
  if (!c->results.empty()) {
    r = c->results.front();
    c->results.pop_front();
  } else if (bridge_on()) {
    r = synth_result(*c);
  } else {
    return XAPU_E_PENDING_RESULTS;
  }
  std::memcpy(result, r.data(), RESULT_BYTES);
  c->total_results += 1;
  const u32 stream = rd32(r.data(), 4);
  if (auto it = c->streams.find(stream); it != c->streams.end()) {
    if (it->second.pending > 0) it->second.pending -= 1;
  }
  proxy::typed::trace("XApuDequeue tid=" + std::to_string(GetCurrentThreadId()) +
               " stream=" + std::to_string(stream) + " frames=" + std::to_string(rd32(r.data(), 48)) +
               " bytes=" + std::to_string(rd32(r.data(), 52)) + " out=" +
               fmt_hex(static_cast<usize>(rd64(r.data(), 56))) + " ctx=" +
               fmt_hex(static_cast<usize>(rd64(r.data(), 16))) + " -> S_OK");
  return S_OK;
}

extern "C" proxy::xapu::u32 rtc_typed_xapu_get_result_count(void* handle, proxy::xapu::u32* total_out) {
  using namespace proxy::xapu;
  proxy::typed::ensure_init();
  if (handle == nullptr) return 0;
  auto* c = reinterpret_cast<Connection*>(handle);
  if (total_out != nullptr && proxy::typed::writable_len(reinterpret_cast<usize>(total_out), 4) == 4) {
    std::memcpy(total_out, &c->total_results, 4);
  }
  u32 n = static_cast<u32>(c->results.size());
  if (n == 0 && bridge_on()) n = 1;
  if (n == 0) proxy::typed::trace("XApuGetResultCount handle=" + fmt_ptr(handle) + " -> 0 (no pending result)");
  return n;
}
