// P-0047: hardware-breakpoint trace for the title's hash-table scan (DIAG, default OFF).
//
// No image patch: DR0 is an exec breakpoint at a configured RVA, DR2 is a one-shot
// exec breakpoint at the return address. RVAs are CONFIG, not baked into the wall verdict.
//
//   RTC_DIAG_HASH_TRACE=1        enable
//   RTC_DIAG_HASH_ENTRY=<rva>    DR0 at image_base + rva (scan function entry)
//   RTC_DIAG_HASH_BASE=<rva>     RVA of the pointer to the table base
//   RTC_DIAG_HASH_COUNT=<rva>    RVA of the bucket count
//   RTC_DIAG_HASH_MAX=<n>        detailed-line budget (default 64)
//
// The table is read through readable_len; nothing is written to the image or the table.

#![allow(dead_code)]

use core::ffi::c_void;
use std::sync::atomic::{AtomicU32, AtomicUsize, Ordering};
use std::sync::{Mutex, OnceLock};

const CTX_DR0: usize = 0x48;
const CTX_DR2: usize = 0x58;
const CTX_DR6: usize = 0x68;
const CTX_DR7: usize = 0x70;
const CTX_RAX: usize = 0x78;
const CTX_RCX: usize = 0x80;
const CTX_RDX: usize = 0x88;
const CTX_R8: usize = 0xB8;
const CTX_R9: usize = 0xC0;
const CTX_RSP: usize = 0x98;
const CTX_RIP: usize = 0xF8;

const DR7_L0: u64 = 1 << 0;
const DR7_L2: u64 = 1 << 4;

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
}

struct State {
    entry_rva: usize,
    base_rva: usize,
    count_rva: usize,
    max_lines: u32,
    armed: Mutex<Vec<u32>>,
    stash: Mutex<Vec<(u32, u64, u64, u64)>>,
}

static STATE: OnceLock<State> = OnceLock::new();
static ENTRIES: AtomicU32 = AtomicU32::new(0);
static RETURNS: AtomicU32 = AtomicU32::new(0);
static LINES: AtomicU32 = AtomicU32::new(0);
static SNAPSHOT: AtomicU32 = AtomicU32::new(0);

fn hex_rva(name: &str) -> usize {
    std::env::var(name)
        .ok()
        .and_then(|v| usize::from_str_radix(v.trim().trim_start_matches("0x"), 16).ok())
        .unwrap_or(0)
}

pub fn enabled() -> bool {
    matches!(std::env::var("RTC_DIAG_HASH_TRACE").ok().as_deref(), Some("1"))
}

fn state() -> &'static State {
    STATE.get_or_init(|| State {
        entry_rva: hex_rva("RTC_DIAG_HASH_ENTRY"),
        base_rva: hex_rva("RTC_DIAG_HASH_BASE"),
        count_rva: hex_rva("RTC_DIAG_HASH_COUNT"),
        max_lines: std::env::var("RTC_DIAG_HASH_MAX").ok().and_then(|v| v.parse().ok()).unwrap_or(64),
        armed: Mutex::new(Vec::new()),
        stash: Mutex::new(Vec::new()),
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

/// Table pointer/count come from configured image globals. Values are read, never guessed.
fn table() -> (usize, u32, Option<u64>) {
    let st = state();
    let base_ptr = image_base().wrapping_add(st.base_rva);
    let count_ptr = image_base().wrapping_add(st.count_rva);
    let base = unsafe { read_u64(base_ptr) }.unwrap_or(0) as usize;
    let count = if count_ptr >= 0x10000 && unsafe { readable(count_ptr, 4) } {
        unsafe { core::ptr::read_unaligned(count_ptr as *const u32) }
    } else {
        0
    };
    (base, count, unsafe { read_u64(base_ptr) })
}

pub fn note_tiling(tag: &str, tiles: u32, shape: [u32; 3], count: u32, first: u32, entries: &[(u32, u16, u16, u32)]) {
    if !enabled() || !budget() {
        return;
    }
    let list = entries
        .iter()
        .take(8)
        .map(|e| format!("({},{}x{},{})", e.0, e.1, e.2, e.3))
        .collect::<Vec<_>>()
        .join(" ");
    log(&format!(
        "HASH tiling {tag} tid={} tiles={tiles} shape={}x{}x{} count={count} first={first} entries=[{list}]",
        tid(), shape[0], shape[1], shape[2]
    ));
}

pub fn snapshot_now(tag: &str) {
    if !enabled() || !budget() {
        return;
    }
    let (base, count, raw) = table();
    log(&format!(
        "HASH snapshot tag={tag} tid={} base={base:#x} count={count} base_ptr_raw={}",
        tid(),
        raw.map(|v| format!("{v:#x}")).unwrap_or_else(|| "unreadable".into())
    ));
    let n = count.min(16) as usize;
    for i in 0..n {
        let off = base.wrapping_add(i * 16);
        if let (Some(a), Some(b)) = (unsafe { read_u64(off) }, unsafe { read_u64(off + 8) }) {
            log(&format!("HASH slot tag={tag} i={i} at={off:#x} a={a:#x} b={b:#x}"));
        }
    }
}

fn dr7_want() -> u64 {
    DR7_L0
}

unsafe fn arm_thread(h: *mut c_void) -> bool {
    let st = state();
    let mut ctx = Ctx::new();
    if GetThreadContext(h, ctx.0.as_mut_ptr() as *mut c_void) == 0 {
        return false;
    }
    let dr7 = ctx.get(CTX_DR7);
    let want = dr7_want();
    if dr7 & 0xF != 0 && dr7 & 0xF != want & 0xF {
        return false;
    }
    ctx.set(CTX_DR0, image_base().wrapping_add(st.entry_rva) as u64);
    ctx.set(CTX_DR6, 0);
    ctx.set(CTX_DR7, dr7 | want);
    SetThreadContext(h, ctx.0.as_ptr() as *const c_void) != 0
}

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
            "HASH arm threads+={armed_now} total={} entry=IMG+{:#x} base=IMG+{:#x} count=IMG+{:#x}",
            st.armed.lock().map(|g| g.len()).unwrap_or(0),
            st.entry_rva,
            st.base_rva,
            st.count_rva
        ));
    }
}

fn snapshot(tag: &str) {
    if SNAPSHOT.swap(1, Ordering::Relaxed) == 0 {
        snapshot_now(tag);
    }
}

pub fn start() {
    static STARTED: AtomicU32 = AtomicU32::new(0);
    if !enabled() {
        return;
    }
    if STARTED.swap(1, Ordering::SeqCst) != 0 {
        return;
    }
    let st = state();
    if st.entry_rva == 0 || st.base_rva == 0 || st.count_rva == 0 {
        log("HASH enabled but entry/base/count RVA not configured -> not armed (honest)");
        return;
    }
    log(&format!(
        "HASH start entry=IMG+{:#x} base=IMG+{:#x} count=IMG+{:#x} max_lines={}",
        st.entry_rva, st.base_rva, st.count_rva, st.max_lines
    ));
    snapshot("start");
    let _ = std::thread::Builder::new().name("rtc-hash".into()).spawn(|| loop {
        arm_all();
        std::thread::sleep(std::time::Duration::from_millis(25));
    });
}

fn stash(tid: u32, key0: u64, key1: u64, ret: u64) {
    if let Ok(mut g) = state().stash.lock() {
        g.push((tid, key0, key1, ret));
        if g.len() > 64 {
            g.remove(0);
        }
    }
}

fn take(tid: u32) -> Option<(u64, u64, u64)> {
    let mut g = state().stash.lock().ok()?;
    let i = g.iter().rposition(|(t, _, _, _)| *t == tid)?;
    let (_, k0, k1, ret) = g.remove(i);
    Some((k0, k1, ret))
}

/// VEH branch for EXCEPTION_SINGLE_STEP. Returns true only for our DR0/DR2 hits.
pub fn on_single_step(ctx: *mut u8) -> bool {
    if !enabled() || ctx.is_null() {
        return false;
    }
    let c = unsafe { &mut *(ctx as *mut Ctx) };
    let dr6 = c.get(CTX_DR6);
    if dr6 & 0x5 == 0 {
        return false;
    }
    c.set(CTX_DR6, 0);
    if dr6 & 0x1 != 0 {
        let n = ENTRIES.fetch_add(1, Ordering::Relaxed) + 1;
        let (k0, k1, r8, r9, rsp) = (
            c.get(CTX_RCX),
            c.get(CTX_RDX),
            c.get(CTX_R8),
            c.get(CTX_R9),
            c.get(CTX_RSP) as usize,
        );
        let ret = unsafe { read_u64(rsp) }.unwrap_or(0);
        if budget() {
            let (base, count, _) = table();
            log(&format!(
                "HASH enter #{n} tid={} key0={k0:#x} key1={k1:#x} r8={r8:#x} r9={r9:#x} \
                 ret=IMG+{:#x} table={base:#x} buckets={count}",
                tid(),
                ret.wrapping_sub(image_base() as u64)
            ));
        }
        stash(tid(), k0, k1, ret);
        if ret >= 0x10000 {
            c.set(CTX_DR2, ret);
            c.set(CTX_DR7, c.get(CTX_DR7) | DR7_L2);
        }
        if n == 1 {
            snapshot("first_entry");
        }
    }
    if dr6 & 0x4 != 0 {
        let n = RETURNS.fetch_add(1, Ordering::Relaxed) + 1;
        let rax = c.get(CTX_RAX);
        let keys = take(tid()).unwrap_or((0, 0, 0));
        if budget() {
            log(&format!(
                "HASH return #{n} tid={} rax={rax:#x} eax={:#x} key0={:#x} key1={:#x} rip=IMG+{:#x}",
                tid(),
                rax as u32,
                keys.0,
                keys.1,
                (c.get(CTX_RIP) as usize).wrapping_sub(image_base()) as u64
            ));
        }
        c.set(CTX_DR7, c.get(CTX_DR7) & !DR7_L2);
        c.set(CTX_DR2, 0);
    }
    true
}

pub fn stats_line() -> String {
    format!(
        "HASH stats entries={} returns={} armed_threads={} snapshots={}",
        ENTRIES.load(Ordering::Relaxed),
        RETURNS.load(Ordering::Relaxed),
        state().armed.lock().map(|g| g.len()).unwrap_or(0),
        SNAPSHOT.load(Ordering::Relaxed)
    )
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn dr0_and_dr2_enable_bits_are_distinct() {
        assert_eq!(DR7_L0, 1);
        assert_eq!(DR7_L2, 0x10);
        assert_eq!(dr7_want(), 1);
    }
}
