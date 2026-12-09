// R2: C++ port of proxy/crates/rtc-proxy/src/verify_ctx.rs (G2 one-shot DR0).
#include "proxy/verify_ctx.h"

#include "proxy/typed_common.h"

#include <windows.h>

#include <array>
#include <atomic>
#include <cstdio>
#include <cstring>

namespace proxy::verify_ctx {
namespace {

inline constexpr u32 kContextDebugRegisters = 0x00100000u | 0x10u;

std::atomic<usize> g_image{0};
std::atomic<bool> g_armed{false};
std::atomic<bool> g_fired{false};
std::atomic<usize> g_last_mirror{0};
std::atomic<u32> g_arm_fails{0};
std::atomic<u32> g_arm_fail_logs{0};

std::string fmt_hex(u64 v) {
  char buf[32];
  std::snprintf(buf, sizeof(buf), "0x%llx", static_cast<unsigned long long>(v));
  return buf;
}

usize image_base() noexcept {
  usize v = g_image.load(std::memory_order_relaxed);
  if (v != 0) return v;
  const usize b = reinterpret_cast<usize>(GetModuleHandleW(nullptr));
  g_image.store(b, std::memory_order_relaxed);
  return b;
}

u64 ctx_get(const u8* ctx, usize off) noexcept {
  u64 v;
  std::memcpy(&v, ctx + off, 8);
  return v;
}
void ctx_set(u8* ctx, usize off, u64 v) noexcept { std::memcpy(ctx + off, &v, 8); }

bool caller_is_verifier() noexcept {
  const usize img = image_base();
  if (img == 0) return false;
  const u64 want = img + VERIFY_CALLER_RVA;
  volatile u64 anchor = 0;
  const usize start = reinterpret_cast<usize>(&anchor);
  for (usize off = 0; off < 0x200; off += 8) {
    const usize p = start + off;
    if (typed::readable_len(p, 8) < 8) continue;
    u64 v;
    std::memcpy(&v, reinterpret_cast<const void*>(p), 8);
    if (v == want) return true;
  }
  return false;
}

// Err(code, dr7): 1 = GetThreadContext failed, 2 = foreign local enables,
// 3 = SetThreadContext failed.
std::optional<std::pair<u32, u64>> arm_here() {
  const usize img = image_base();
  if (img == 0) return std::pair<u32, u64>{1, 0};
  const usize target = img + ABORT_BRANCH_RVA;
  HANDLE h = GetCurrentThread();
  std::array<u8, CTX_SIZE> ctx{};
  const u32 flags = kContextDebugRegisters;
  std::memcpy(ctx.data() + CTX_FLAGS, &flags, 4);
  if (GetThreadContext(h, reinterpret_cast<CONTEXT*>(ctx.data())) == 0) {
    return std::pair<u32, u64>{1, 0};
  }
  const u64 dr7 = ctx_get(ctx.data(), CTX_DR7);
  if ((dr7 & 0xF) != 0) return std::pair<u32, u64>{2, dr7};
  ctx_set(ctx.data(), CTX_DR0, target);
  ctx_set(ctx.data(), CTX_DR6, 0);
  ctx_set(ctx.data(), CTX_DR7, dr7 | DR7_L0);
  if (SetThreadContext(h, reinterpret_cast<const CONTEXT*>(ctx.data())) == 0) {
    return std::pair<u32, u64>{3, dr7};
  }
  typed::trace_try("VERIFYCTX armed target=IMG+" + fmt_hex(ABORT_BRANCH_RVA).substr(2) +
                   " mirror=" + fmt_hex(g_last_mirror.load(std::memory_order_relaxed)) +
                   " tid=" + std::to_string(GetCurrentThreadId()));
  return std::nullopt;
}

} // namespace

bool enabled() noexcept {
  static const bool on = [] {
    const auto v = typed::env_get("RTC_DIAG_VERIFY_CTX");
    return v && *v == "1";
  }();
  return on;
}

std::string stats_line() {
  char buf[512];
  std::snprintf(buf, sizeof(buf),
                "VERIFYCTX enabled=%s armed=%s fired=%s arm_fails=%u img=%s target=%s mirror=%s",
                enabled() ? "true" : "false", g_armed.load(std::memory_order_relaxed) ? "true" : "false",
                g_fired.load(std::memory_order_relaxed) ? "true" : "false",
                g_arm_fails.load(std::memory_order_relaxed), fmt_hex(image_base()).c_str(),
                fmt_hex(image_base() + ABORT_BRANCH_RVA).c_str(),
                fmt_hex(g_last_mirror.load(std::memory_order_relaxed)).c_str());
  return buf;
}

void on_fence_verify(usize mirror) noexcept {
  if (!enabled() || g_fired.load(std::memory_order_relaxed) || g_armed.load(std::memory_order_relaxed)) return;
  if (!caller_is_verifier()) return;
  bool expected = false;
  if (!g_armed.compare_exchange_strong(expected, true, std::memory_order_relaxed)) return;
  g_last_mirror.store(mirror, std::memory_order_relaxed);
  if (const auto err = arm_here()) {
    g_armed.store(false, std::memory_order_relaxed);
    const u32 n = g_arm_fails.fetch_add(1, std::memory_order_relaxed) + 1;
    if (g_arm_fail_logs.fetch_add(1, std::memory_order_relaxed) < 8) {
      typed::trace_try("VERIFYCTX arm failed n=" + std::to_string(n) +
                       " reason=" + std::to_string(err->first) + " dr7=" + fmt_hex(err->second) +
                       " tid=" + std::to_string(GetCurrentThreadId()));
    }
  }
}

bool on_single_step(void* ctx_void) noexcept {
  if (!enabled() || ctx_void == nullptr) return false;
  auto* ctx = static_cast<u8*>(ctx_void);
  const u64 dr6 = ctx_get(ctx, CTX_DR6);
  if ((dr6 & 0x1) == 0) return false;
  const usize img = image_base();
  if (img == 0) return false;
  const usize rip = static_cast<usize>(ctx_get(ctx, CTX_RIP));
  if (rip - img != ABORT_BRANCH_RVA) return false;

  ctx_set(ctx, CTX_DR6, 0);
  ctx_set(ctx, CTX_DR7, ctx_get(ctx, CTX_DR7) & ~DR7_L0);
  g_fired.store(true, std::memory_order_relaxed);

  const u64 rdx = ctx_get(ctx, CTX_RDX);
  const u64 rdi = ctx_get(ctx, CTX_RDI);
  const u64 rsi = ctx_get(ctx, CTX_RSI);
  const u64 r12 = ctx_get(ctx, CTX_R12);
  const u64 r14 = ctx_get(ctx, CTX_R14);
  const usize mirror = g_last_mirror.load(std::memory_order_relaxed);
  u64 at_rdi = ~0ULL;
  if (rdi >= 0x10000 && typed::readable_len(static_cast<usize>(rdi), 8) >= 8) {
    at_rdi = ctx_get(reinterpret_cast<const u8*>(static_cast<usize>(rdi)), 0);
  }
  char buf[640];
  std::snprintf(buf, sizeof(buf),
                "VERIFYCTX branchA t_ms=%llu tid=%u dr6=%s rip=IMG+%s rdx=%s rdi=%s [rdi]=%s "
                "mirror=%s mirror_match=%s rsi=%s r12=%s r14=%s",
                static_cast<unsigned long long>(typed::tick_ms()), typed::current_tid(),
                fmt_hex(dr6).c_str(), fmt_hex(rip - img).c_str(), fmt_hex(rdx).c_str(), fmt_hex(rdi).c_str(),
                fmt_hex(at_rdi).c_str(), fmt_hex(mirror).c_str(),
                static_cast<usize>(rdi) == mirror ? "true" : "false", fmt_hex(rsi).c_str(),
                fmt_hex(r12).c_str(), fmt_hex(r14).c_str());
  typed::trace_try(buf);
  return true;
}
} // namespace proxy::verify_ctx
