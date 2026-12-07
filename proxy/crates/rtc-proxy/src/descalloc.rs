// P-0038: hardware-breakpoint trace for the title's descriptor path (DIAG, default OFF).
//
// Why DR and not a code patch: the image is never written. A debug register is per-thread CPU
// state that Windows context-switches with the thread, so arming has to walk the process threads
// and re-arm the ones created later.
//
// Every address is CONFIG:
//   RTC_DIAG_DESCALLOC=1              enable (off by default; not part of the repro stack)
//   RTC_DIAG_DESCALLOC_ENTRY=<rva>    exec breakpoint (DR0) at image_base + rva
//   RTC_DIAG_DESCALLOC_ENTRY2=<rva>   second exec breakpoint (DR1), counted separately
//   RTC_DIAG_DESCALLOC_HEAD=<va>      write watchpoint (DR3) on this absolute address
//   RTC_DIAG_DESCALLOC_MAX=<n>        cap on detailed lines (default 64)
//
// The tool answers the question a page ledger cannot: how many times the path ran, what it was
// handed, and what it returned. A DR watchpoint sees CPU stores only — a remap done by the kernel
// is invisible to it, which is why the ledger cross-check stays a separate measurement.

#![allow(dead_code)]

use core::ffi::c_void;
use std::sync::atomic::{AtomicU32, AtomicUsize, Ordering};
use std::sync::{Mutex, OnceLock};

// CONTEXT (x64) offsets used by the rest of this crate.
const CTX_RAX: usize = 0x78;
const CTX_RCX: usize = 0x80;
const CTX_RDX: usize = 0x88;
const CTX_R8: usize = 0xB8;
const CTX_R9: usize = 0xC0;
const CTX_RSP: usize = 0x98;
const CTX_RIP: usize = 0xF8;
const CTX_DR0: usize = 0x48;
const CTX_DR6: usize = 0x68;
const CTX_DR7: usize = 0x70;

const DR7_L0: u64 = 1 << 0;
const DR7_L1: u64 = 1 << 2;
// DR1 is exec as well (RW1 = 00, LEN1 = 00), so only the local enable differs.
const DR7_L2: u64 = 1 << 4;
const DR7_L3: u64 = 1 << 6;
// DR3: write (RW=01) over 8 bytes (LEN=11). Bit layout: RW3 = bits 28..29, LEN3 = bits 30..31.
const DR7_DR3_WRITE8: u64 = (0b01 << 28) | (0b11 << 30);

#[link(name = "kernel32")]
unsafe extern "system" {
    fn GetCurrentThreadId() -> u32;
    fn GetThreadContext(h: *mut c_void, ctx: *mut c_void) -> i32;
    fn SetThreadContext(h: *mut c_void, ctx: *const c_void) -> i32;
    fn SuspendThread(h: *mut c_void) -> u32;
    fn ResumeThread(h: *mut c_void) -> u32;
    fn OpenThread(access: u32, inherit: i32, tid: u32) -> *mut c_void;
    fn CloseHandle(h: *mut c_void) -> i32;
    fn CreateToolhelp32Snapshot(flags: u32, pid: u32) -> *mut c_void;
    fn Thread32First(snap: *mut c_void, entry: *mut ThreadEntry32) -> i32;
    fn Thread32Next(snap: *mut c_void, entry: *mut ThreadEntry32) -> i32;
    fn GetCurrentProcessId() -> u32;
    fn GetModuleHandleW(name: *const u16) -> *mut c_void;
}

const TH32CS_SNAPTHREAD: u32 = 0x0000_0004;
const THREAD_GET_CONTEXT: u32 = 0x0008;
const THREAD_SET_CONTEXT: u32 = 0x0010;
const THREAD_SUSPEND_RESUME: u32 = 0x0002;
const CONTEXT_AMD64: u32 = 0x0010_0000;
const CONTEXT_CONTROL: u32 = CONTEXT_AMD64 | 0x1;
const CONTEXT_INTEGER: u32 = CONTEXT_AMD64 | 0x2;
const CONTEXT_DEBUG_REGISTERS: u32 = CONTEXT_AMD64 | 0x10;
const CTX_FLAGS: u32 = CONTEXT_CONTROL | CONTEXT_INTEGER | CONTEXT_DEBUG_REGISTERS;

#[repr(C)]
struct ThreadEntry32 {
    size: u32,
    usage: u32,
    thread_id: u32,
    owner_pid: u32,
    base_prio: i32,
    prio_delta: i32,
    flags: u32,
}

/// A 1232-byte CONTEXT is the x64 size; the fields we touch are at fixed offsets, so an
/// opaque aligned buffer plus typed reads keeps this module free of a full CONTEXT mirror.
#[repr(C, align(16))]
struct Ctx([u8; 1232]);

impl Ctx {
    fn new() -> Self {
        let mut c = Ctx([0u8; 1232]);
        unsafe { core::ptr::write_unaligned(c.0.as_mut_ptr().add(0x30) as *mut u32, CTX_FLAGS) };
        c
    }
    fn get(&self, off: usize) -> u64 {
        unsafe { core::ptr::read_unaligned(self.0.as_ptr().add(off) as *const u64) }
    }
    fn set(&mut self, off: usize, v: u64) {
        unsafe { core::ptr::write_unaligned(self.0.as_mut_ptr().add(off) as *mut u64, v) };
    }
    fn get_u32(&self, off: usize) -> u32 {
        unsafe { core::ptr::read_unaligned(self.0.as_ptr().add(off) as *const u32) }
    }
}

struct State {
    entry_rva: usize,
    entry2_rva: usize,
    head_addr: u64,
    max_lines: u32,
    placement_base: AtomicUsize,
    placement_size: AtomicUsize,
    armed: Mutex<Vec<u32>>,
    out_stash: Mutex<Vec<(u32, u64)>>,
}

static STATE: OnceLock<State> = OnceLock::new();
static ENTRIES: AtomicU32 = AtomicU32::new(0);
static ENTRIES2: AtomicU32 = AtomicU32::new(0);
static RETURNS: AtomicU32 = AtomicU32::new(0);
static HEAD_WRITES: AtomicU32 = AtomicU32::new(0);
static LINES: AtomicU32 = AtomicU32::new(0);

fn hex_rva(name: &str) -> usize {
    std::env::var(name)
        .ok()
        .and_then(|v| usize::from_str_radix(v.trim().trim_start_matches("0x"), 16).ok())
        .unwrap_or(0)
}

pub fn enabled() -> bool {
    matches!(std::env::var("RTC_DIAG_DESCALLOC").ok().as_deref(), Some("1"))
}

fn state() -> &'static State {
    STATE.get_or_init(|| State {
        entry_rva: hex_rva("RTC_DIAG_DESCALLOC_ENTRY"),
        entry2_rva: hex_rva("RTC_DIAG_DESCALLOC_ENTRY2"),
        head_addr: hex_rva("RTC_DIAG_DESCALLOC_HEAD") as u64,
        max_lines: std::env::var("RTC_DIAG_DESCALLOC_MAX").ok().and_then(|v| v.parse().ok()).unwrap_or(64),
        placement_base: AtomicUsize::new(0),
        placement_size: AtomicUsize::new(0),
        armed: Mutex::new(Vec::new()),
        out_stash: Mutex::new(Vec::new()),
    })
}

fn image_base() -> usize {
    static B: AtomicUsize = AtomicUsize::new(0);
    let v = B.load(Ordering::Relaxed);
    if v != 0 {
        return v;
    }
    let b = unsafe { GetModuleHandleW(core::ptr::null()) } as usize;
    B.store(b, Ordering::Relaxed);
    b
}

fn tid() -> u32 {
    unsafe { GetCurrentThreadId() }
}

fn log(line: &str) {
    crate::typed_common::trace(line);
}

fn budget() -> bool {
    LINES.fetch_add(1, Ordering::Relaxed) < state().max_lines
}

unsafe fn readable(p: usize, n: usize) -> bool {
    crate::typed_common::readable_len(p, n) >= n
}

unsafe fn read_u64(p: usize) -> Option<u64> {
    if p < 0x10000 || !readable(p, 8) {
        return None;
    }
    Some(core::ptr::read_unaligned(p as *const u64))
}

/// P-0038 §1.4: a state line for the three points the spec names (heap creation, first allocator
/// hit, the assert). Reads what is actually configured: the placement range and the watch address.
/// No field is invented when the config does not name one.
pub fn snapshot(tag: &str) {
    if !enabled() {
        return;
    }
    let st = state();
    let base = st.placement_base.load(Ordering::Relaxed);
    let size = st.placement_size.load(Ordering::Relaxed);
    let head = st.head_addr;
    let head_now = unsafe { read_u64(head as usize) };
    log(&format!(
        "DESCALLOC snapshot tag={tag} tid={} placement={base:#x}+{size:#x} head_addr={head:#x} \
         head_now={} entries={} entry2={} returns={} headwrites={}",
        tid(),
        head_now.map(|v| format!("{v:#x}")).unwrap_or_else(|| "unreadable".into()),
        ENTRIES.load(Ordering::Relaxed),
        ENTRIES2.load(Ordering::Relaxed),
        RETURNS.load(Ordering::Relaxed),
        HEAD_WRITES.load(Ordering::Relaxed),
    ));
    if base >= 0x10000 && unsafe { readable(base, 256) } {
        let b = unsafe { core::slice::from_raw_parts(base as *const u8, 256) };
        log(&format!("DESCALLOC slots tag={tag} base={base:#x} first8={}", crate::typed_common::hex(b)));
    }
    if head >= 0x10000 {
        let at = (head as usize).saturating_sub(128) & !7;
        if unsafe { readable(at, 256) } {
            let b = unsafe { core::slice::from_raw_parts(at as *const u8, 256) };
            log(&format!("DESCALLOC around tag={tag} at={at:#x} bytes={}", crate::typed_common::hex(b)));
        }
    }
}

/// Record the descriptor-heap placement range (P-0035 measured: address + count*increment).
pub fn note_placement(base: usize, size: usize) {
    if !enabled() || base == 0 {
        return;
    }
    let st = state();
    st.placement_base.store(base, Ordering::Relaxed);
    st.placement_size.store(size, Ordering::Relaxed);
    snapshot("heap_create");
}

/// The DR7 bits this trace needs: DR0 local enable (exec, len 0) and, when a watch address is
/// configured, DR3 local enable with RW=01 (write) and LEN=11 (8 bytes). Pure, so it is tested.
fn dr7_want(with_head: bool) -> u64 {
    dr7_want2(with_head, false)
}

fn dr7_want2(with_head: bool, with_entry2: bool) -> u64 {
    DR7_L0
        | if with_entry2 { DR7_L1 } else { 0 }
        | if with_head { DR7_L3 | DR7_DR3_WRITE8 } else { 0 }
}

/// Arm one thread with DR0 (exec at the configured entry) and, when configured, DR3 (write on the
/// head address). Refuses to touch a thread that already carries somebody else's local enables.
unsafe fn arm_thread(h: *mut c_void) -> bool {
    let st = state();
    let mut ctx = Ctx::new();
    if GetThreadContext(h, ctx.0.as_mut_ptr() as *mut c_void) == 0 {
        return false;
    }
    let dr7 = ctx.get(CTX_DR7);
    let want = dr7_want2(st.head_addr != 0, st.entry2_rva != 0);
    if dr7 & 0xF != 0 && dr7 & 0xF != want & 0xF {
        return false; // foreign local enables: do not fight over the registers
    }
    let entry = image_base().wrapping_add(st.entry_rva);
    ctx.set(CTX_DR0, entry as u64);
    if st.entry2_rva != 0 {
        ctx.set(0x50, image_base().wrapping_add(st.entry2_rva) as u64); // DR1
    }
    if st.head_addr != 0 {
        ctx.set(0x60, st.head_addr); // DR3
    }
    ctx.set(CTX_DR6, 0);
    ctx.set(CTX_DR7, dr7 | want);
    SetThreadContext(h, ctx.0.as_ptr() as *const c_void) != 0
}

/// Arm every thread of this process once; called from the watchdog so threads created later are
/// picked up without a DllMain THREAD_ATTACH hook.
fn arm_all() {
    let st = state();
    let pid = unsafe { GetCurrentProcessId() };
    let snap = unsafe { CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0) };
    if snap as isize == -1 {
        return;
    }
    let mut e = ThreadEntry32 {
        size: core::mem::size_of::<ThreadEntry32>() as u32,
        usage: 0,
        thread_id: 0,
        owner_pid: 0,
        base_prio: 0,
        prio_delta: 0,
        flags: 0,
    };
    let mut armed_now = 0u32;
    let me = tid();
    if unsafe { Thread32First(snap, &mut e) } != 0 {
        loop {
            if e.owner_pid == pid && e.thread_id != me {
                let known = st.armed.lock().map(|g| g.contains(&e.thread_id)).unwrap_or(true);
                if !known {
                    let h = unsafe {
                        OpenThread(THREAD_GET_CONTEXT | THREAD_SET_CONTEXT | THREAD_SUSPEND_RESUME, 0, e.thread_id)
                    };
                    if !h.is_null() {
                        let was = unsafe { SuspendThread(h) };
                        let ok = unsafe { arm_thread(h) };
                        unsafe { ResumeThread(h) };
                        if was != 0xFFFF_FFFF && ok {
                            armed_now += 1;
                            if let Ok(mut g) = st.armed.lock() {
                                g.push(e.thread_id);
                            }
                        }
                        unsafe { CloseHandle(h) };
                    }
                }
            }
            if unsafe { Thread32Next(snap, &mut e) } == 0 {
                break;
            }
        }
    }
    unsafe { CloseHandle(snap) };
    if armed_now != 0 && budget() {
        log(&format!(
            "DESCALLOC arm threads+={armed_now} total={} entry=IMG+{:#x} head={:#x}",
            st.armed.lock().map(|g| g.len()).unwrap_or(0),
            st.entry_rva,
            st.head_addr
        ));
    }
}

/// Start the watchdog. Idempotent; does nothing unless the flag and an entry RVA are configured.
pub fn start() {
    static STARTED: AtomicU32 = AtomicU32::new(0);
    if !enabled() {
        return;
    }
    let st = state();
    if st.entry_rva == 0 {
        log("DESCALLOC enabled but RTC_DIAG_DESCALLOC_ENTRY is not set -> not armed (honest)");
        return;
    }
    if STARTED.swap(1, Ordering::SeqCst) != 0 {
        return;
    }
    log(&format!(
        "DESCALLOC start entry=IMG+{:#x} head={:#x} max_lines={} (DR0 exec, DR3 write)",
        st.entry_rva, st.head_addr, st.max_lines
    ));
    let _ = std::thread::Builder::new().name("rtc-descalloc".into()).spawn(|| loop {
        arm_all();
        std::thread::sleep(std::time::Duration::from_millis(25));
    });
}

fn stash_out(tid: u32, out: u64) {
    let st = state();
    if let Ok(mut g) = st.out_stash.lock() {
        g.push((tid, out));
        if g.len() > 64 {
            g.remove(0);
        }
    }
}

fn take_out(tid: u32) -> Option<u64> {
    let st = state();
    let mut g = st.out_stash.lock().ok()?;
    let i = g.iter().rposition(|(t, _)| *t == tid)?;
    Some(g.remove(i).1)
}

/// VEH branch for `EXCEPTION_SINGLE_STEP`. Returns true when the exception was one of ours.
pub fn on_single_step(ctx: *mut u8) -> bool {
    if !enabled() || ctx.is_null() {
        return false;
    }
    let c = unsafe { &mut *(ctx as *mut Ctx) };
    let dr6 = c.get(CTX_DR6);
    if dr6 & 0xF == 0 {
        return false;
    }
    c.set(CTX_DR6, 0);
    let st = state();

    if dr6 & 0x1 != 0 {
        let n = ENTRIES.fetch_add(1, Ordering::Relaxed) + 1;
        let (rcx, rdx, r8, r9, rsp) = (
            c.get(CTX_RCX),
            c.get(CTX_RDX),
            c.get(CTX_R8),
            c.get(CTX_R9),
            c.get(CTX_RSP) as usize,
        );
        let ret = unsafe { read_u64(rsp) }.unwrap_or(0);
        if budget() {
            let head = if st.head_addr != 0 { unsafe { read_u64(st.head_addr as usize) } } else { None };
            log(&format!(
                "DESCALLOC enter #{n} tid={} rcx={rcx:#x} rdx={rdx:#x} r8={r8:#x} r9={r9:#x} \
                 ret=IMG+{:#x} head={}",
                tid(),
                ret.wrapping_sub(image_base() as u64),
                head.map(|v| format!("{v:#x}")).unwrap_or_else(|| "-".into()),
            ));
        }
        stash_out(tid(), rcx);
        if ret >= 0x10000 {
            c.set(0x58, ret as u64); // DR2 = the one-shot return address
            c.set(CTX_DR7, c.get(CTX_DR7) | DR7_L2);
        }
        if n == 1 {
            snapshot("first_entry");
        }
    }
    if dr6 & 0x4 != 0 {
        let n = RETURNS.fetch_add(1, Ordering::Relaxed) + 1;
        let rax = c.get(CTX_RAX);
        if budget() {
            let head = if st.head_addr != 0 { unsafe { read_u64(st.head_addr as usize) } } else { None };
            log(&format!(
                "DESCALLOC return #{n} tid={} rax={rax:#x} eax={:#x} head={}",
                tid(),
                rax as u32,
                head.map(|v| format!("{v:#x}")).unwrap_or_else(|| "-".into()),
            ));
        }
        let _ = take_out(tid());
        c.set(CTX_DR7, c.get(CTX_DR7) & !DR7_L2);
        c.set(0x58, 0);
    }
    if dr6 & 0x2 != 0 {
        let n = ENTRIES2.fetch_add(1, Ordering::Relaxed) + 1;
        if budget() {
            log(&format!(
                "DESCALLOC enter2 #{n} tid={} rcx={:#x} rdx={:#x} r8={:#x} r9={:#x}",
                tid(),
                c.get(CTX_RCX),
                c.get(CTX_RDX),
                c.get(CTX_R8),
                c.get(CTX_R9),
            ));
        }
    }
    if dr6 & 0x8 != 0 {
        HEAD_WRITES.fetch_add(1, Ordering::Relaxed);
        if budget() {
            let rip = c.get(CTX_RIP) as usize;
            let now = unsafe { read_u64(st.head_addr as usize) };
            log(&format!(
                "DESCALLOC headwrite tid={} rip={rip:#x} writer=IMG+{:#x} new={}",
                tid(),
                rip.wrapping_sub(image_base()),
                now.map(|v| format!("{v:#x}")).unwrap_or_else(|| "unreadable".into()),
            ));
        }
    }
    true
}

/// One line for the assert context: the counts are what the verdict tree reads.
pub fn stats_line() -> String {
    format!(
        "DESCALLOC stats entries={} entry2={} returns={} headwrites={} armed_threads={}",
        ENTRIES.load(Ordering::Relaxed),
        ENTRIES2.load(Ordering::Relaxed),
        RETURNS.load(Ordering::Relaxed),
        HEAD_WRITES.load(Ordering::Relaxed),
        state().armed.lock().map(|g| g.len()).unwrap_or(0)
    )
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn dr7_layout_matches_the_architectural_bits() {
        // DR0: local enable bit 0, RW0=00 (exec), LEN0=00.
        assert_eq!(dr7_want(false), 1);
        // DR3: local enable bit 6, RW3 bits 28..29 = 01 (write), LEN3 bits 30..31 = 11 (8 bytes).
        let with = dr7_want(true);
        assert_eq!(with & 0x1, 1, "DR0 local enable");
        assert_eq!((with >> 6) & 0x1, 1, "DR3 local enable");
        assert_eq!((with >> 2) & 0x1, 0, "DR1 must stay off");
        assert_eq!((with >> 28) & 0b11, 0b01, "DR3 R/W = write");
        assert_eq!((with >> 30) & 0b11, 0b11, "DR3 LEN = 8 bytes");
        assert_eq!((with >> 24) & 0b11, 0, "DR2 must stay untouched until a return is armed");
    }

    #[test]
    fn a_return_arm_only_sets_the_local_enable() {
        let l2 = DR7_L2;
        assert_eq!(l2, 0x10);
        // the one-shot return is exec: RW2/LEN2 stay 00, so only the enable bit changes
        assert_eq!(l2 & 0xF0, 0x10);
    }
}
