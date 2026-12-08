// G2: cold, one-shot DR0 exec capture at the title's branch-A abort call.
//
// The comparison we need is `[mirror] == -1` at IMG+0x4fb0b4c, and the taken branch lands on
// `call abort_thunk` at IMG+0x4fb0e24. The abort reporter overwrites live registers (its body
// reloads rdi at IMG+0x247452e), so a dump at the later int3 cannot name the compared value.
// An exec DR0 at IMG+0x4fb0e24 fires before that call and the VEH context still has rdx/rdi.
//
// DIAG-cold, default OFF: RTC_DIAG_VERIFY_CTX=1. The DR is armed on the single thread that calls
// our fence_get_gpu_address from the verifier at IMG+0x4fb0aef -- never mass-armed. Only DR0 is
// touched, and only when no foreign local debug enable is present. Read-only.
//
// CONTEXT offsets are from Windows SDK 10.0.22621.0 um/winnt.h (CONTEXT AMD64):
//   ContextFlags=0x30, Dr0=0x48, Dr6=0x68, Dr7=0x70, Rdx=0x88, Rsi=0xa8, Rdi=0xb0,
//   R12=0xd8, R14=0xe8, Rip=0xf8. NOTE: 0xd0 is R11, not R14.

#![allow(dead_code)]

use core::ffi::c_void;
use std::sync::atomic::{AtomicBool, AtomicU32, AtomicUsize, Ordering::Relaxed};
use std::sync::OnceLock;

const CTX_SIZE: usize = 1232;
const CTX_FLAGS: usize = 0x30;
const CTX_DR0: usize = 0x48;
const CTX_DR6: usize = 0x68;
const CTX_DR7: usize = 0x70;
const CTX_RDX: usize = 0x88;
const CTX_RSI: usize = 0xa8;
const CTX_RDI: usize = 0xb0;
const CTX_R12: usize = 0xd8;
const CTX_R14: usize = 0xe8;
const CTX_RIP: usize = 0xf8;

const CONTEXT_AMD64: u32 = 0x0010_0000;
const CONTEXT_DEBUG_REGISTERS: u32 = CONTEXT_AMD64 | 0x10;
const DR7_L0: u64 = 1 << 0;

/// call abort_thunk; return address 0x4fb0e29 is the recorded backtrace (branch A: rdx == -1).
const ABORT_BRANCH_RVA: usize = 0x4fb0e24;
/// Return address after `call [vtable+0x60]` in the verifier; proves the caller is the fence check.
const VERIFY_CALLER_RVA: usize = 0x4fb0aef;

#[link(name = "kernel32")]
unsafe extern "system" {
    fn GetCurrentThread() -> *mut c_void;
    fn GetThreadContext(h: *mut c_void, ctx: *mut c_void) -> i32;
    fn SetThreadContext(h: *mut c_void, ctx: *const c_void) -> i32;
    fn GetModuleHandleW(name: *const u16) -> *mut c_void;
    fn GetCurrentThreadId() -> u32;
}

static ENABLED: OnceLock<bool> = OnceLock::new();
static IMAGE: AtomicUsize = AtomicUsize::new(0);
static ARMED: AtomicBool = AtomicBool::new(false);
static FIRED: AtomicBool = AtomicBool::new(false);
static LAST_MIRROR: AtomicUsize = AtomicUsize::new(0);
static ARM_FAILS: AtomicU32 = AtomicU32::new(0);
static ARM_FAIL_LOGS: AtomicU32 = AtomicU32::new(0);

pub fn enabled() -> bool {
    *ENABLED.get_or_init(|| {
        matches!(std::env::var("RTC_DIAG_VERIFY_CTX").ok().as_deref(), Some("1"))
    })
}

pub fn stats_line() -> String {
    format!(
        "VERIFYCTX enabled={} armed={} fired={} arm_fails={} img={:#x} target={:#x} mirror={:#x}",
        enabled(),
        ARMED.load(Relaxed),
        FIRED.load(Relaxed),
        ARM_FAILS.load(Relaxed),
        image_base(),
        image_base().wrapping_add(ABORT_BRANCH_RVA),
        LAST_MIRROR.load(Relaxed)
    )
}

fn image_base() -> usize {
    let v = IMAGE.load(Relaxed);
    if v != 0 {
        return v;
    }
    let b = unsafe { GetModuleHandleW(core::ptr::null()) } as usize;
    IMAGE.store(b, Relaxed);
    b
}

fn ctx_get(ctx: *const u8, off: usize) -> u64 {
    unsafe { core::ptr::read_unaligned(ctx.add(off) as *const u64) }
}

fn ctx_set(ctx: *mut u8, off: usize, v: u64) {
    unsafe { core::ptr::write_unaligned(ctx.add(off) as *mut u64, v) };
}

fn readable(addr: usize, want: usize) -> bool {
    crate::typed_common::readable_len(addr, want) >= want
}

/// The caller's return address is on the stack above our frame. Taking the address of a local
/// forces a stack slot; scanning upward for the exact verifier return address is read-only and
/// avoids guessing a compiler-dependent frame offset.
fn caller_is_verifier() -> bool {
    let img = image_base();
    if img == 0 {
        return false;
    }
    let want = (img.wrapping_add(VERIFY_CALLER_RVA)) as u64;
    let anchor = 0u64;
    let start = &anchor as *const u64 as usize;
    for off in (0..0x200usize).step_by(8) {
        let p = start.saturating_add(off);
        if !readable(p, 8) {
            continue;
        }
        if unsafe { core::ptr::read_unaligned(p as *const u64) } == want {
            return true;
        }
    }
    false
}

/// Err(code, dr7): 1 = GetThreadContext failed, 2 = foreign local enables, 3 = SetThreadContext failed.
unsafe fn arm_here() -> Result<(), (u32, u64)> {
    let img = image_base();
    if img == 0 {
        return Err((1, 0));
    }
    let target = img.wrapping_add(ABORT_BRANCH_RVA);
    let h = GetCurrentThread();
    let mut ctx = [0u8; CTX_SIZE];
    unsafe { core::ptr::write_unaligned(ctx.as_mut_ptr().add(CTX_FLAGS) as *mut u32, CONTEXT_DEBUG_REGISTERS) };
    if unsafe { GetThreadContext(h, ctx.as_mut_ptr() as *mut c_void) } == 0 {
        return Err((1, 0));
    }
    let dr7 = ctx_get(ctx.as_ptr(), CTX_DR7);
    if dr7 & 0xF != 0 {
        return Err((2, dr7)); // foreign local enables: do not fight over the debug registers
    }
    ctx_set(ctx.as_mut_ptr(), CTX_DR0, target as u64);
    ctx_set(ctx.as_mut_ptr(), CTX_DR6, 0);
    ctx_set(ctx.as_mut_ptr(), CTX_DR7, dr7 | DR7_L0); // DR0 local exec, LEN/RW = 00
    if unsafe { SetThreadContext(h, ctx.as_ptr() as *const c_void) } == 0 {
        return Err((3, dr7));
    }
    crate::typed_common::trace_try(&format!(
        "VERIFYCTX armed target=IMG+{ABORT_BRANCH_RVA:#x} mirror={:#x} tid={}",
        LAST_MIRROR.load(Relaxed),
        unsafe { GetCurrentThreadId() }
    ));
    Ok(())
}

/// Called from our fence_get_gpu_address. Only the verifier's call path arms the single DR.
pub fn on_fence_verify(mirror: usize) {
    if !enabled() || FIRED.load(Relaxed) || ARMED.load(Relaxed) {
        return;
    }
    if !caller_is_verifier() {
        return;
    }
    if ARMED.compare_exchange(false, true, Relaxed, Relaxed).is_err() {
        return;
    }
    LAST_MIRROR.store(mirror, Relaxed);
    if let Err((code, dr7)) = unsafe { arm_here() } {
        ARMED.store(false, Relaxed);
        let n = ARM_FAILS.fetch_add(1, Relaxed) + 1;
        if ARM_FAIL_LOGS.fetch_add(1, Relaxed) < 8 {
            crate::typed_common::trace_try(&format!(
                "VERIFYCTX arm failed n={n} reason={code} dr7={dr7:#x} tid={}",
                unsafe { GetCurrentThreadId() }
            ));
        }
    }
}

/// VEH branch for EXCEPTION_SINGLE_STEP. Claims only our DR0 hit at IMG+0x4fb0e24.
/// Returns true when the exception was ours; the caller then reports CONTINUE_EXECUTION.
pub unsafe fn on_single_step(ctx: *mut u8) -> bool {
    if !enabled() || ctx.is_null() {
        return false;
    }
    let dr6 = ctx_get(ctx, CTX_DR6);
    if dr6 & 0x1 == 0 {
        return false;
    }
    let img = image_base();
    if img == 0 {
        return false;
    }
    let rip = ctx_get(ctx, CTX_RIP) as usize;
    if rip.wrapping_sub(img) != ABORT_BRANCH_RVA {
        return false;
    }

    // One-shot: clear DR6 and our local enable while the context is still in the VEH.
    ctx_set(ctx, CTX_DR6, 0);
    ctx_set(ctx, CTX_DR7, ctx_get(ctx, CTX_DR7) & !DR7_L0);
    FIRED.store(true, Relaxed);

    let rdx = ctx_get(ctx, CTX_RDX);
    let rdi = ctx_get(ctx, CTX_RDI);
    let rsi = ctx_get(ctx, CTX_RSI);
    let r12 = ctx_get(ctx, CTX_R12);
    let r14 = ctx_get(ctx, CTX_R14);
    let mirror = LAST_MIRROR.load(Relaxed);
    let at_rdi = if rdi >= 0x10000 && readable(rdi as usize, 8) {
        ctx_get(rdi as *const u8, 0)
    } else {
        u64::MAX
    };
    crate::typed_common::trace_try(&format!(
        "VERIFYCTX branchA t_ms={} tid={} dr6={dr6:#x} rip=IMG+{:#x} rdx={rdx:#x} \
         rdi={rdi:#x} [rdi]={at_rdi:#x} mirror={mirror:#x} mirror_match={} rsi={rsi:#x} \
         r12={r12:#x} r14={r14:#x}",
        crate::typed_common::tick_ms(),
        crate::typed_common::current_tid(),
        rip.wrapping_sub(img),
        rdi as usize == mirror,
    ));
    true
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn context_offsets_match_winnt_amd64() {
        // 10.0.22621.0 um/winnt.h, CONTEXT structure (see the header comment at the top).
        assert_eq!((CTX_FLAGS, CTX_DR0, CTX_DR6, CTX_DR7), (0x30, 0x48, 0x68, 0x70));
        assert_eq!((CTX_RDX, CTX_RSI, CTX_RDI), (0x88, 0xa8, 0xb0));
        // 0xd0 is R11; R12/R14 must not use the value from the task draft.
        assert_eq!((CTX_R12, CTX_R14, CTX_RIP), (0xd8, 0xe8, 0xf8));
    }

    #[test]
    fn dr0_local_exec_is_bit_zero() {
        assert_eq!(DR7_L0, 1);
        assert_eq!(ABORT_BRANCH_RVA, 0x4fb0e24);
        assert_eq!(VERIFY_CALLER_RVA, 0x4fb0aef);
    }
}
