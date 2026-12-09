// R2: C++ port of proxy/crates/rtc-proxy/src/typed_chad.rs (dry XDSP-Audio).
#include "proxy/handlers/chad_x.h"

#include "proxy/typed_common.h"

#include <atomic>
#include <cstdio>
#include <cstring>
#include <string>

namespace proxy::chad {
namespace {

using proxy::typed::E_INVALIDARG;
using proxy::typed::E_NOTIMPL;
using proxy::typed::E_POINTER;
using proxy::typed::S_OK;

std::string fmt_hex(usize v) {
  char buf[32];
  std::snprintf(buf, sizeof(buf), "0x%llx", static_cast<unsigned long long>(v));
  return buf;
}
std::string fmt_ptr(const void* p) { return fmt_hex(reinterpret_cast<usize>(p)); }

struct DspObj {
  usize base;
  u32 len;
  u32 ir_seconds;
  u32 max_streams;
  u32 max_channels;
  std::atomic<u32> active;
};
static_assert(sizeof(DspObj) == 32); // 8 + 5*4, tail padding to align 8 (matches Rust repr(C))

struct Status {
  u32 last_submitted;
  u32 last_processed;
  u32 first_failed;
  i32 result;
};
static_assert(sizeof(Status) == STATUS_BYTES);

struct StreamObj {
  usize dsp;
  u32 frames;
  u32 channels;
  u32 sequence;
  Status* status;
};

bool writable4(u32* p) noexcept {
  return p != nullptr && proxy::typed::writable_len(reinterpret_cast<usize>(p), 4) >= 4;
}

u32 le_u32(const u8* p) noexcept {
  u32 v;
  std::memcpy(&v, p, 4);
  return v;
}
u64 le_u64(const u8* p) noexcept {
  u64 v;
  std::memcpy(&v, p, 8);
  return v;
}

} // namespace
} // namespace proxy::chad

extern "C" proxy::chad::i32 rtc_typed_xdsp_connect_max_streams(void* base, proxy::chad::u32 base_len,
                                                              proxy::chad::u32 ir_seconds,
                                                              proxy::chad::u32 max_streams,
                                                              proxy::chad::u32 max_channels,
                                                              void** handle_out) {
  using namespace proxy::chad;
  proxy::typed::ensure_init();
  if (!proxy::typed::apu_bridge_enabled()) {
    proxy::typed::trace("XDspConnectWithMaximumStreamLimit base=" + fmt_ptr(base) +
                 " len=" + fmt_hex(base_len) + " ir=" + std::to_string(ir_seconds) +
                 " max=" + std::to_string(max_streams) + " ch=" + std::to_string(max_channels) +
                 " -> E_NOTIMPL (RTC_APU off)");
    return E_NOTIMPL;
  }
  if (base == nullptr || base_len < 0x10000 || max_channels < 1 || max_channels > 2 || max_streams == 0) {
    return E_INVALIDARG;
  }
  if (handle_out == nullptr || proxy::typed::writable_len(reinterpret_cast<usize>(handle_out), 8) < 8) {
    return E_POINTER;
  }
  auto* object = new DspObj();
  object->base = reinterpret_cast<usize>(base);
  object->len = base_len;
  object->ir_seconds = ir_seconds;
  object->max_streams = max_streams;
  object->max_channels = max_channels;
  object->active.store(0, std::memory_order_relaxed);
  *handle_out = object;
  proxy::typed::trace("XDspConnectWithMaximumStreamLimit base=" + fmt_ptr(base) +
               " len=" + fmt_hex(base_len) + " ir=" + std::to_string(ir_seconds) +
               " max=" + std::to_string(max_streams) + " ch=" + std::to_string(max_channels) +
               " -> handle=" + fmt_ptr(object) + " S_OK (DIAG dry-DSP)");
  return S_OK;
}

extern "C" proxy::chad::i32 rtc_typed_xdsp_disconnect(void* handle) {
  using namespace proxy::chad;
  proxy::typed::ensure_init();
  if (!proxy::typed::apu_bridge_enabled()) return E_NOTIMPL;
  if (handle == nullptr) return E_INVALIDARG;
  auto* object = reinterpret_cast<DspObj*>(handle);
  if (object->active.load(std::memory_order_relaxed) != 0) {
    proxy::typed::trace("XDspDisconnect -> XDSP_E_NOT_ALL_HANDLES_DEACTIVATED");
    return XDSP_E_NOT_ALL_HANDLES_DEACTIVATED;
  }
  proxy::typed::trace("XDspDisconnect handle=" + fmt_ptr(handle) + " base=" + fmt_hex(object->base) +
               " len=" + fmt_hex(object->len) + " -> S_OK");
  delete object;
  return S_OK;
}

extern "C" proxy::chad::i32 rtc_typed_xdsp_activate(void* client, const void* params, void** status_out,
                                                    void** stream_out) {
  using namespace proxy::chad;
  proxy::typed::ensure_init();
  if (!proxy::typed::apu_bridge_enabled()) return E_NOTIMPL;
  if (status_out == nullptr || stream_out == nullptr) return E_POINTER;
  *status_out = nullptr;
  *stream_out = nullptr;
  if (client == nullptr || params == nullptr) return E_INVALIDARG;
  const std::vector<u8> bytes = proxy::typed::read_bytes_guarded(reinterpret_cast<usize>(params), ACTIVATION_BYTES);
  if (bytes.size() < ACTIVATION_BYTES) return E_INVALIDARG;
  const u32 kind = le_u32(bytes.data());
  const u32 block = le_u32(bytes.data() + 8);
  const u32 channels = le_u32(bytes.data() + 12);
  bool valid = false;
  if (kind == 1) {
    valid = (channels >= 1 && channels <= 2) && (block == 0x200 || block == 0x400);
  } else if (kind == 2 || kind == 3) {
    valid = channels == 1 && (block == 0x200 || block == 0x400 || block == 0x800);
  }
  if (!valid) {
    proxy::typed::trace("XDspActivate params type=" + std::to_string(kind) + " block=" + std::to_string(block) +
                 " channels=" + std::to_string(channels) + " -> E_INVALIDARG");
    return E_INVALIDARG;
  }
  auto* dsp = reinterpret_cast<DspObj*>(client);
  const u32 active = dsp->active.fetch_add(1, std::memory_order_relaxed);
  if (active >= dsp->max_streams) {
    dsp->active.fetch_sub(1, std::memory_order_relaxed);
    proxy::typed::trace("XDspActivate active=" + std::to_string(active) + " max=" +
                 std::to_string(dsp->max_streams) + " -> XDSP_E_NO_DEVICE_RESOURCES");
    return XDSP_E_NO_DEVICE_RESOURCES;
  }
  auto* status = new Status{0, 0, 0, S_OK};
  auto* stream = new StreamObj();
  stream->dsp = reinterpret_cast<usize>(client);
  stream->frames = block;
  stream->channels = channels;
  stream->sequence = 0;
  stream->status = status;
  *status_out = status;
  *stream_out = stream;
  // NB: the Rust oracle prints status_out (the out-param address), kept bug-for-bug.
  proxy::typed::trace("XDspActivate type=" + std::to_string(kind) + " block=" + std::to_string(block) +
               " channels=" + std::to_string(channels) + " -> status=" + fmt_ptr(status_out) +
               " stream=" + fmt_ptr(stream) + " S_OK (DIAG dry-DSP)");
  return S_OK;
}

extern "C" proxy::chad::i32 rtc_typed_xdsp_deactivate(void* stream) {
  using namespace proxy::chad;
  proxy::typed::ensure_init();
  if (!proxy::typed::apu_bridge_enabled()) return E_NOTIMPL;
  if (stream == nullptr) return E_INVALIDARG;
  auto* object = reinterpret_cast<StreamObj*>(stream);
  auto* dsp = reinterpret_cast<DspObj*>(object->dsp);
  dsp->active.fetch_sub(1, std::memory_order_relaxed);
  proxy::typed::trace("XDspDeactivate stream=" + fmt_ptr(stream) + " submitted=" +
               std::to_string(object->sequence) + " -> S_OK");
  delete object->status;
  delete object;
  return S_OK;
}

extern "C" proxy::chad::i32 rtc_typed_xdsp_submit_command(void* stream, const void* command,
                                                         proxy::chad::u32* sequence_out) {
  using namespace proxy::chad;
  proxy::typed::ensure_init();
  if (!proxy::typed::apu_nullcodec()) {
    proxy::typed::trace("XDspSubmitCommand -> E_NOTIMPL (dry DSP only under RTC_APU=2)");
    return E_NOTIMPL;
  }
  if (stream == nullptr || command == nullptr) return E_INVALIDARG;
  if (writable4(sequence_out)) *sequence_out = 0;
  const std::vector<u8> bytes = proxy::typed::read_bytes_guarded(reinterpret_cast<usize>(command), COMMAND_BYTES);
  if (bytes.size() < COMMAND_BYTES) return E_INVALIDARG;
  const usize input = static_cast<usize>(le_u64(bytes.data() + 8));
  const usize output = static_cast<usize>(le_u64(bytes.data() + 16));
  auto* object = reinterpret_cast<StreamObj*>(stream);
  const usize samples = static_cast<usize>(object->frames) * object->channels;
  const usize want = samples * 4;
  usize zeroed = 0;
  if (output != 0 && proxy::typed::writable_len(output, want) >= want) {
    std::memset(reinterpret_cast<void*>(output), 0, want);
    zeroed = want;
  }
  object->sequence += 1;
  object->status->last_submitted = object->sequence;
  object->status->last_processed = object->sequence;
  object->status->first_failed = 0;
  object->status->result = S_OK;
  if (writable4(sequence_out)) *sequence_out = object->sequence;
  proxy::typed::trace("XDspSubmitCommand stream=" + fmt_ptr(stream) + " input=" + fmt_hex(input) +
               " output=" + fmt_hex(output) + " frames=" + std::to_string(object->frames) +
               " ch=" + std::to_string(object->channels) + " zeroed=" + fmt_hex(zeroed) +
               " seq=" + std::to_string(object->sequence) + " -> S_OK (NULL-DSP dry sink, no reverb)");
  return S_OK;
}
