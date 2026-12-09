
pub fn exception_flag_names(f: u32) -> String {
    const TABLE: [(u32, &str); 8] = [
        (0x01, "NONCONTINUABLE"),
        (0x02, "UNWINDING"),
        (0x04, "EXIT_UNWIND"),
        (0x08, "STACK_INVALID"),
        (0x10, "NESTED_CALL"),
        (0x20, "TARGET_UNWIND"),
        (0x40, "COLLIDED_UNWIND"),
        (0x80, "SOFTWARE_ORIGINATE"),
    ];
    let mut v: Vec<String> = TABLE.iter().filter(|(b, _)| f & b != 0).map(|(_, n)| n.to_string()).collect();
    let rest = f & !0xFF;
    if rest != 0 {
        v.push(format!("UNKNOWN_BITS={rest:#x}"));
    }
    if v.is_empty() {
        "-".into()
    } else {
        v.join("|")
    }
}

pub fn exception_class(code: u32) -> &'static str {
    match code {
        0x8000_0003 => "BREAKPOINT(int3; ExceptionAddress = адрес int3, PRECEDENT)",
        0x8000_0004 => "SINGLE_STEP",
        0xC000_0005 => "ACCESS_VIOLATION",
        0xC000_001D => "ILLEGAL_INSTRUCTION",
        0xC000_0094 => "INT_DIVIDE_BY_ZERO",
        0xC000_00FD => "STACK_OVERFLOW",
        0xC000_0409 => "FAIL_FAST(__fastfail)",
        0xE06D_7363 => "MSVC_CPP_THROW",
        _ if code & 0x2000_0000 != 0 => "APP-DEFINED(customer bit 29 set; смысл UNKNOWN)",
        _ => "UNCLASSIFIED",
    }
}

pub fn is_fatalish(code: u32) -> bool {
    matches!(code, 0x8000_0003 | 0x8000_0004) || (code >> 28) == 0xC
}

pub fn alloc_class(byte: u8) -> (u8, u8, u8) {
    let cl = (byte >> 3) & 3;
    let dl = byte & 3;
    (cl, dl, if dl > 1 { 1 } else { 3 })
}

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum Level {
    Full,
    Repeat,
    Skip,
}

fn is_power_of_ten(mut n: u32) -> bool {
    if n == 0 {
        return false;
    }
    while n % 10 == 0 {
        n /= 10;
    }
    n == 1
}

pub fn level_for(code: u32, count: u32) -> Level {
    let limit = if is_fatalish(code) { 8 } else { 2 };
    if count <= limit {
        Level::Full
    } else if is_power_of_ten(count) {
        Level::Repeat
    } else {
        Level::Skip
    }
}

pub fn throw_level(count: u32) -> Level {
    if count <= 8 {
        Level::Full
    } else if is_power_of_ten(count) {
        Level::Repeat
    } else {
        Level::Skip
    }
}

#[derive(Debug, Clone, Copy)]
pub struct KeyEntry {
    pub code: u32,
    pub hash: u32,
    pub addr: usize,
    pub count: u32,
}

#[derive(Debug)]
pub struct KeyTable {
    pub entries: Vec<KeyEntry>,
    pub dropped: u32,
}

const MAX_KEYS: usize = 256;

impl KeyTable {
    pub const fn new() -> Self {
        KeyTable { entries: Vec::new(), dropped: 0 }
    }

    pub fn hit(&mut self, code: u32, hash: u32, addr: usize) -> Option<u32> {
        if let Some(e) = self.entries.iter_mut().find(|e| e.code == code && e.hash == hash) {
            e.count = e.count.saturating_add(1);
            return Some(e.count);
        }
        if self.entries.len() >= MAX_KEYS {
            self.dropped = self.dropped.saturating_add(1);
            return None;
        }
        self.entries.push(KeyEntry { code, hash, addr, count: 1 });
        Some(1)
    }
    pub fn summary(&self, max: usize) -> String {
        let v: Vec<String> = self
            .entries
            .iter()
            .take(max)
            .map(|e| format!("{:#010x}/{:#010x}@{:#x}=x{}", e.code, e.hash, e.addr, e.count))
            .collect();
        format!("distinct={} dropped={} [{}]", self.entries.len(), self.dropped, v.join(" "))
    }
}

#[cfg(not(windows))]
pub fn install() {}
#[cfg(not(windows))]
pub fn describe_addr(addr: usize) -> String {
    format!("{addr:#x}")
}
#[cfg(not(windows))]
pub fn backtrace_string(_skip: u32, _n: u32) -> String {
    String::new()
}
#[cfg(not(windows))]
pub fn hrdr_dump() -> String {
    String::new()
}
#[cfg(not(windows))]
pub fn hrdr_start() {}
#[cfg(not(windows))]
pub fn hrdr_enabled() -> bool {
    false
}
#[cfg(not(windows))]
pub fn hrdr2_enabled() -> bool {
    false
}
#[cfg(not(windows))]
pub fn hrdr2_start() {}
#[cfg(not(windows))]
pub fn hrdr2_dump() -> String {
    String::new()
}
#[cfg(not(windows))]
pub fn hrdr3_enabled() -> bool {
    false
}
#[cfg(not(windows))]
pub fn hrdr3_start() {}
#[cfg(not(windows))]
pub fn hrdr4_enabled() -> bool {
    false
}
#[cfg(not(windows))]
pub fn hrdr4_start() {}
#[cfg(not(windows))]
pub fn hrdr4_dump() -> String {
    String::new()
}

#[cfg(windows)]
#[allow(unused_imports)]
pub use win::{backtrace_string, hrdr2_dump, hrdr2_enabled, hrdr2_start, hrdr3_enabled, hrdr3_start, hrdr4_dump, hrdr4_enabled, hrdr4_start, hrdr_dump, hrdr_enabled, hrdr_start, install, module_basename};

/// P-0032: the per-thread one-shot latch of the audio init (see `win::guard_state`).
/// Read it on the current thread only — a watcher thread sees its own slot.
#[cfg(windows)]
pub(crate) fn guard_state() -> Option<(u8, u64)> {
    win::guard_state()
}
#[cfg(not(windows))]
pub(crate) fn guard_state() -> Option<(u8, u64)> {
    None
}

#[cfg(windows)]
mod win {
    use core::ffi::c_void;
    use std::sync::atomic::{AtomicU32, AtomicU64, AtomicUsize, Ordering};
    use std::sync::{Mutex, OnceLock};

    use super::{alloc_class, exception_class, exception_flag_names, is_fatalish, level_for, KeyTable, Level};
    use crate::typed_common::{
        current_tid, hex, last_call_name, ledger_dump_try, readable_len, rq5_policy, trace, trace_try, PROXY_ALIAS,
    };

    #[repr(C)]
    struct ExceptionRecord {
        code: u32,
        flags: u32,
        record: *mut ExceptionRecord,
        address: *mut c_void,
        num_params: u32,
        info: [usize; 15],
    }

    #[repr(C)]
    struct ExceptionPointers {
        record: *mut ExceptionRecord,
        context: *mut c_void,
    }

    type Filter = unsafe extern "system" fn(*mut ExceptionPointers) -> i32;

    #[link(name = "kernel32")]
    unsafe extern "system" {
        fn AddVectoredExceptionHandler(first: u32, handler: Filter) -> *mut c_void;
        fn SetUnhandledExceptionFilter(filter: Option<Filter>) -> Option<Filter>;
        fn RtlCaptureStackBackTrace(skip: u32, count: u32, frames: *mut *mut c_void, hash: *mut u32) -> u16;
        fn GetModuleHandleW(name: *const u16) -> *mut c_void;
        fn GetModuleHandleExW(flags: u32, addr: *const c_void, out: *mut *mut c_void) -> i32;
        fn GetModuleFileNameW(module: *mut c_void, out: *mut u16, len: u32) -> u32;
    }

    const FROM_ADDR_NOREF: u32 = 0x6;

    static OWN_BASE: AtomicUsize = AtomicUsize::new(0);
    static NTDLL_BASE: AtomicUsize = AtomicUsize::new(0);
    static KERNELBASE_BASE: AtomicUsize = AtomicUsize::new(0);
    static KERNEL32_BASE: AtomicUsize = AtomicUsize::new(0);
    static PREV_UEF: AtomicUsize = AtomicUsize::new(0);
    static FULL_TABLE_LOGGED: AtomicU32 = AtomicU32::new(0);
    // H1: cold, once-per-process real device-removal reason at the abort wall.
    static DEVREASON_LOGGED: AtomicU32 = AtomicU32::new(0);
static DRED_WALL_DUMPED: AtomicU32 = AtomicU32::new(0);
    // J9f: once-per-process cold dump at the first IMG+0x131a2ad hit.
    static MARK_DUMPED: AtomicU32 = AtomicU32::new(0);

    // J9g DIAG: DR0 state machine for the marker-check epilogue (0 idle, 1 at call
    // site, 2 at return). Armed on the marker thread from the MARKOBJ dump.
    static MARK_DR_STATE: AtomicU32 = AtomicU32::new(0);
    static MARK_DR_PP: AtomicUsize = AtomicUsize::new(0);
    static MARK_DR_SAMPLES: AtomicU32 = AtomicU32::new(0);
    static MARK_DR_ON: OnceLock<bool> = OnceLock::new();

    fn mark_dr_enabled() -> bool {
        *MARK_DR_ON.get_or_init(|| std::env::var("RTC_DIAG_MARK_DR").map(|v| v == "1").unwrap_or(false))
    }

    fn img_base() -> Option<usize> {
        let b = unsafe { GetModuleHandleW(core::ptr::null()) } as usize;
        if b != 0 {
            Some(b)
        } else {
            None
        }
    }

    // J9g: single-step landing for our DR0 at the checker-A epilogue vcall
    // (IMG+0x193e2d4 call site, then IMG+0x193e2db return). Dumps the target
    // object/vtable module at the site and the HRESULT (eax) at the return.
    unsafe fn mark_dr_step(info: *mut ExceptionPointers) -> Option<bool> {
        let ctx = unsafe { (*info).context } as *mut u8;
        if ctx.is_null() {
            return None;
        }
        let dr6 = unsafe { core::ptr::read_unaligned(ctx.add(0x68) as *const u64) };
        if dr6 & 1 == 0 {
            return None;
        }
        let reg = |off: usize| (unsafe { core::ptr::read_unaligned(ctx.add(off) as *const u64) }) as usize;
        match MARK_DR_STATE.load(Ordering::SeqCst) {
            1 => {
                let rcx = reg(0x80);
                let rdx = reg(0x88);
                let r8 = reg(0xB8);
                let r9 = reg(0xC0);
                let rsp = reg(0x98);
                let r10 = reg(0xC8);
                let vt = if rcx != 0 && readable_len(rcx, 8) >= 8 {
                    (unsafe { core::ptr::read_unaligned(rcx as *const u64) }) as usize
                } else {
                    0
                };
                let mut s = format!(
                    "MARKDR site rcx={rcx:#x} vt={vt:#x} vtmod={} r10mod={} va={rdx:#x} va_read={:#x} desc={r8:#x} r9layout={r9:#x}",
                    describe_addr(vt),
                    describe_addr(r10),
                    readable_len(rdx, 0x1000)
                );
                if rsp != 0 && readable_len(rsp, 0x38) >= 0x38 {
                    let at = |o: usize| unsafe { core::ptr::read_unaligned((rsp + o) as *const u64) } as usize;
                    let (stk20, stk28, stk30) = (at(0x20), at(0x28), at(0x30));
                    MARK_DR_PP.store(stk30, Ordering::SeqCst);
                    s += &format!(" clear={stk20:#x} riid={stk28:#x} pp={stk30:#x}");
                    if stk20 != 0 && readable_len(stk20, 16) >= 16 {
                        let c0 = unsafe { core::ptr::read_unaligned(stk20 as *const u64) };
                        let c1 = unsafe { core::ptr::read_unaligned((stk20 + 8) as *const u64) };
                        s += &format!(" clear_q=({c0:#x},{c1:#x})");
                    }
                }
                if r8 != 0 && readable_len(r8, 72) >= 72 {
                    let mut d = String::new();
                    for i in 0..9 {
                        let q = unsafe { core::ptr::read_unaligned((r8 + i * 8) as *const u64) };
                        d += &format!(" {q:#x}");
                    }
                    s += &format!(" desc_q=[{d} ]");
                }
                s += &format!(" t_ms={}", crate::typed_common::tick_ms());
                trace_try(&s);
                if let Some(base) = img_base() {
                    unsafe { core::ptr::write_unaligned(ctx.add(0x48) as *mut u64, (base + 0x193e2db) as u64) };
                }
                unsafe { core::ptr::write_unaligned(ctx.add(0x68) as *mut u64, 0) };
                MARK_DR_STATE.store(2, Ordering::SeqCst);
                Some(true)
            }
            2 => {
                let eax = reg(0x78) as u32;
                let pp = MARK_DR_PP.load(Ordering::SeqCst);
                let out = if pp != 0 && readable_len(pp, 8) >= 8 {
                    (unsafe { core::ptr::read_unaligned(pp as *const u64) }) as usize
                } else {
                    0
                };
                trace_try(&format!(
                    "MARKDR ret eax={eax:#010x} pp={pp:#x} out={out:#x} outmod={} t_ms={}",
                    describe_addr(out),
                    crate::typed_common::tick_ms()
                ));
                // J9h: re-arm for up to 8 samples total (the first false family now
                // succeeds; later families may still fail at this call).
                if MARK_DR_SAMPLES.fetch_add(1, Ordering::SeqCst) < 8 {
                    if let Some(base) = img_base() {
                        unsafe {
                            core::ptr::write_unaligned(ctx.add(0x48) as *mut u64, (base + 0x193e2d4) as u64);
                            core::ptr::write_unaligned(ctx.add(0x68) as *mut u64, 0);
                        }
                        MARK_DR_STATE.store(1, Ordering::SeqCst);
                        return Some(true);
                    }
                }
                let dr7 = unsafe { core::ptr::read_unaligned(ctx.add(0x70) as *const u64) };
                unsafe {
                    core::ptr::write_unaligned(ctx.add(0x48) as *mut u64, 0);
                    core::ptr::write_unaligned(ctx.add(0x70) as *mut u64, dr7 & !0xF0003u64);
                    core::ptr::write_unaligned(ctx.add(0x68) as *mut u64, 0);
                }
                MARK_DR_STATE.store(0, Ordering::SeqCst);
                Some(true)
            }
            _ => None,
        }
    }
    // J9h DIAG (RTC_DIAG_HRDR=1): DR0 on the title HRESULT-check wrapper entry
    // IMG+0x4e9b660 (ecx=HRESULT, [rsp]=caller return). Atomics ring dumped at
    // DEVLOST by the gfx_x devwatch; only the gfx_x VEH claims the exception
    // (clears DR6, CONTINUE_EXECUTION), other dlls note-and-pass so the gfx_x
    // ring is complete regardless of VEH chain order.
    static HRDR_ON: OnceLock<bool> = OnceLock::new();
    pub fn hrdr_enabled() -> bool {
        *HRDR_ON.get_or_init(|| std::env::var("RTC_DIAG_HRDR").map(|v| v == "1").unwrap_or(false))
    }
    const HRDR_LEN: usize = 8192;
    const HRDR_CAP: usize = 16384;
    static HRDR_SEQ: AtomicUsize = AtomicUsize::new(0);
    static HRDR_HR: [AtomicU32; HRDR_LEN] = [const { AtomicU32::new(0) }; HRDR_LEN];
    static HRDR_RET: [AtomicUsize; HRDR_LEN] = [const { AtomicUsize::new(0) }; HRDR_LEN];
    static HRDR_RSI: [AtomicUsize; HRDR_LEN] = [const { AtomicUsize::new(0) }; HRDR_LEN];
    static HRDR_DEV60: [AtomicUsize; HRDR_LEN] = [const { AtomicUsize::new(0) }; HRDR_LEN];
    static HRDR_TID: [AtomicU32; HRDR_LEN] = [const { AtomicU32::new(0) }; HRDR_LEN];
    static HRDR_T: [AtomicU64; HRDR_LEN] = [const { AtomicU64::new(0) }; HRDR_LEN];
    static HRDR_STARTED: AtomicU32 = AtomicU32::new(0);

    // J9h DIAG (RTC_DIAG_HRDR2=1): COLD DR0 at the checkpoint queue-create call
    // site IMG+0xba37b1 (call [rax+0x40], rcx=ctx+0x60 object, rsi=ctx). Fires
    // ~twice per run; names the object class (wrapper d3d12_xs / real d3d12 /
    // title image) the title creates its checkpoint queue on.
    static HRDR2_ON: OnceLock<bool> = OnceLock::new();
    pub fn hrdr2_enabled() -> bool {
        *HRDR2_ON.get_or_init(|| std::env::var("RTC_DIAG_HRDR2").map(|v| v == "1").unwrap_or(false))
    }
    static HRDR2_STARTED: AtomicU32 = AtomicU32::new(0);
    // Atomics ring (no I/O or syscalls in the handler — trace_try per hit
    // taxed the checkpoint retry loop into the watchdog, hrdr2A).
    const HRDR2_LEN: usize = 4096;
    static HRDR2_SEQ: AtomicUsize = AtomicUsize::new(0);
    static HRDR2_KIND: [AtomicU32; HRDR2_LEN] = [const { AtomicU32::new(0) }; HRDR2_LEN];
    static HRDR2_T: [AtomicU64; HRDR2_LEN] = [const { AtomicU64::new(0) }; HRDR2_LEN];
    static HRDR2_TID: [AtomicU32; HRDR2_LEN] = [const { AtomicU32::new(0) }; HRDR2_LEN];
    static HRDR2_A: [AtomicUsize; HRDR2_LEN] = [const { AtomicUsize::new(0) }; HRDR2_LEN];
    static HRDR2_B: [AtomicUsize; HRDR2_LEN] = [const { AtomicUsize::new(0) }; HRDR2_LEN];

    unsafe fn hrdr2_step(info: *mut ExceptionPointers) -> bool {
        let ctx = unsafe { (*info).context } as *mut u8;
        if ctx.is_null() {
            return false;
        }
        let dr6 = unsafe { core::ptr::read_unaligned(ctx.add(0x68) as *const u64) };
        let kind = if dr6 & 1 != 0 {
            1u32 // DR0 at call site
        } else if dr6 & 2 != 0 {
            2u32 // DR1 at return site
        } else {
            return false;
        };
        let reg = |off: usize| (unsafe { core::ptr::read_unaligned(ctx.add(off) as *const u64) }) as usize;
        let (a, b) = if kind == 1 {
            // entry: rcx=object, rax=vtbl, rsi=ctx packed as (rcx, rax); rsi in B2 via second slot below
            (reg(0x80), reg(0x78))
        } else {
            // return: rax=hr (zero-extended u32 in eax)
            (reg(0x78), reg(0xA8))
        };
        let seq = HRDR2_SEQ.fetch_add(1, Ordering::Relaxed);
        let k = seq % HRDR2_LEN;
        HRDR2_KIND[k].store(kind, Ordering::Relaxed);
        HRDR2_T[k].store(crate::typed_common::tick_ms(), Ordering::Relaxed);
        HRDR2_TID[k].store(current_tid(), Ordering::Relaxed);
        HRDR2_A[k].store(a, Ordering::Relaxed);
        HRDR2_B[k].store(b, Ordering::Relaxed);
        let claim = cfg!(rtc_module = "gfx_x");
        if claim {
            unsafe { core::ptr::write_unaligned(ctx.add(0x68) as *mut u64, dr6 & !(if kind == 1 { 1u64 } else { 2u64 })) };
            // Per-thread budget: the checkpoint retry loop spins millions of
            // hits (hrdr2C x5.9M) — disarm this thread past 2000 hits so the
            // loop regains full speed and reaches its natural abort/success.
            static HRDR2_BUDGET: OnceLock<Mutex<std::collections::HashMap<u32, u32>>> = OnceLock::new();
            let tid = current_tid();
            let over = match HRDR2_BUDGET.get_or_init(|| Mutex::new(std::collections::HashMap::new())).try_lock() {
                Ok(mut g) => {
                    let c = g.entry(tid).or_insert(0);
                    *c += 1;
                    *c > 2000
                }
                Err(_) => false,
            };
            if over {
                let dr7 = unsafe { core::ptr::read_unaligned(ctx.add(0x70) as *const u64) };
                unsafe { core::ptr::write_unaligned(ctx.add(0x70) as *mut u64, dr7 & !0x5u64) };
            }
        }
        claim
    }

    pub fn hrdr2_dump() -> String {
        let total = HRDR2_SEQ.load(Ordering::Relaxed);
        let n = total.min(HRDR2_LEN);
        let start = total - n;
        let mut s = format!("HRDR2RING count={total} last[{start}..{total}]:");
        for k in start..total {
            let i = k % HRDR2_LEN;
            let kind = HRDR2_KIND[i].load(Ordering::Relaxed);
            let (a, b) = (HRDR2_A[i].load(Ordering::Relaxed), HRDR2_B[i].load(Ordering::Relaxed));
            if kind == 1 {
                let slot8fn = if a != 0 && readable_len(a, 8) >= 8 {
                    let vt = unsafe { core::ptr::read_unaligned(a as *const u64) } as usize;
                    if vt != 0 && readable_len(vt + 0x40, 8) >= 8 {
                        (unsafe { core::ptr::read_unaligned((vt + 0x40) as *const u64) }) as usize
                    } else {
                        0
                    }
                } else {
                    0
                };
                s.push_str(&format!(
                    " [CALL t={} tid={} rcx={a:#x} vt={} slot8fn={}]",
                    HRDR2_T[i].load(Ordering::Relaxed),
                    HRDR2_TID[i].load(Ordering::Relaxed),
                    describe_addr(b),
                    describe_addr(slot8fn)
                ));
            } else {
                s.push_str(&format!(
                    " [RET t={} tid={} hr={:#010x}]",
                    HRDR2_T[i].load(Ordering::Relaxed),
                    HRDR2_TID[i].load(Ordering::Relaxed),
                    a as u32
                ));
            }
        }
        s
    }

    pub fn hrdr2_start() {
        if !hrdr2_enabled() || HRDR2_STARTED.swap(1, Ordering::SeqCst) != 0 {
            return;
        }
        let _ = std::thread::Builder::new().name("rtc-hrdr2".into()).spawn(|| {
            #[link(name = "kernel32")]
            unsafe extern "system" {
                fn OpenThread(access: u32, inherit: i32, tid: u32) -> *mut c_void;
                fn SuspendThread(h: *mut c_void) -> u32;
                fn ResumeThread(h: *mut c_void) -> u32;
                fn GetThreadContext(h: *mut c_void, ctx: *mut u8) -> i32;
                fn SetThreadContext(h: *mut c_void, ctx: *const u8) -> i32;
                fn CreateToolhelp32Snapshot(flags: u32, pid: u32) -> *mut c_void;
                fn Thread32First(snap: *mut c_void, entry: *mut u8) -> i32;
                fn Thread32Next(snap: *mut c_void, entry: *mut u8) -> i32;
                fn GetCurrentProcessId() -> u32;
                fn CloseHandle(h: *mut c_void) -> i32;
            }
            #[repr(C)]
            struct Te32 {
                dw_size: u32,
                cnt_usage: u32,
                th32_thread_id: u32,
                th32_owner_process_id: u32,
                th32_priority_class: i32,
                c_thread_priority: i32,
                dw_flags: u32,
            }
            let base = match img_base() {
                Some(b) => b,
                None => return,
            };
            let target = base + 0xba37b1;
            let target_ret = base + 0xba37bd;
            let self_tid = current_tid();
            let mut armed: Vec<u32> = Vec::new();
            loop {
                unsafe {
                    let snap = CreateToolhelp32Snapshot(0x4, 0);
                    if !snap.is_null() && snap as isize != -1 {
                        let mut te: Te32 = core::mem::zeroed();
                        te.dw_size = core::mem::size_of::<Te32>() as u32;
                        let mut ok = Thread32First(snap, &mut te as *mut Te32 as *mut u8);
                        while ok != 0 {
                            let tid = te.th32_thread_id;
                            if te.th32_owner_process_id == GetCurrentProcessId() && tid != self_tid && !armed.contains(&tid) {
                                let h = OpenThread(0x0002 | 0x0008 | 0x0010, 0, tid);
                                if !h.is_null() {
                                    if SuspendThread(h) != u32::MAX {
                                        let mut buf = [0u8; 1232];
                                        core::ptr::write_unaligned(buf.as_mut_ptr().add(48) as *mut u32, 0x100011u32);
                                        if GetThreadContext(h, buf.as_mut_ptr()) != 0 {
                                            core::ptr::write_unaligned(buf.as_mut_ptr().add(72) as *mut u64, target as u64);
                                            core::ptr::write_unaligned(buf.as_mut_ptr().add(80) as *mut u64, target_ret as u64);
                                            let dr7 = core::ptr::read_unaligned(buf.as_mut_ptr().add(112) as *const u64);
                                            core::ptr::write_unaligned(
                                                buf.as_mut_ptr().add(112) as *mut u64,
                                                (dr7 & !0xF0005u64) | 0x5,
                                            );
                                            if SetThreadContext(h, buf.as_ptr()) != 0 {
                                                armed.push(tid);
                                            }
                                        }
                                        ResumeThread(h);
                                    }
                                    CloseHandle(h);
                                }
                            }
                            ok = Thread32Next(snap, &mut te as *mut Te32 as *mut u8);
                        }
                        CloseHandle(snap);
                    }
                }
                std::thread::sleep(std::time::Duration::from_millis(500));
            }
        });
    }

    // J9h DIAG (RTC_DIAG_HRDR3=1): cold DR0 on d3d12.dll!D3D12CreateDevice —
    // names every real-device creation in-process (ours + any title-created
    // second device via its own loaded d3d12.dll).
    static HRDR3_ON: OnceLock<bool> = OnceLock::new();
    pub fn hrdr3_enabled() -> bool {
        *HRDR3_ON.get_or_init(|| std::env::var("RTC_DIAG_HRDR3").map(|v| v == "1").unwrap_or(false))
    }
    static HRDR3_STARTED: AtomicU32 = AtomicU32::new(0);

    unsafe fn hrdr3_step(info: *mut ExceptionPointers) -> bool {
        let ctx = unsafe { (*info).context } as *mut u8;
        if ctx.is_null() {
            return false;
        }
        let dr6 = unsafe { core::ptr::read_unaligned(ctx.add(0x68) as *const u64) };
        if dr6 & 1 == 0 {
            return false;
        }
        let reg = |off: usize| (unsafe { core::ptr::read_unaligned(ctx.add(off) as *const u64) }) as usize;
        trace_try(&format!(
            "HRDR3DEV t_ms={} tid={} adapter={:#x} level={:#x} ret={}",
            crate::typed_common::tick_ms(),
            current_tid(),
            reg(0x80),
            reg(0x88),
            describe_addr(if readable_len(reg(0x98), 8) >= 8 {
                (unsafe { core::ptr::read_unaligned(reg(0x98) as *const u64) }) as usize
            } else {
                0
            })
        ));
        let claim = cfg!(rtc_module = "gfx_x");
        if claim {
            unsafe { core::ptr::write_unaligned(ctx.add(0x68) as *mut u64, dr6 & !1u64) };
        }
        claim
    }

    pub fn hrdr3_start() {
        if !hrdr3_enabled() || HRDR3_STARTED.swap(1, Ordering::SeqCst) != 0 {
            return;
        }
        let _ = std::thread::Builder::new().name("rtc-hrdr3".into()).spawn(|| {
            #[link(name = "kernel32")]
            unsafe extern "system" {
                fn OpenThread(access: u32, inherit: i32, tid: u32) -> *mut c_void;
                fn SuspendThread(h: *mut c_void) -> u32;
                fn ResumeThread(h: *mut c_void) -> u32;
                fn GetThreadContext(h: *mut c_void, ctx: *mut u8) -> i32;
                fn SetThreadContext(h: *mut c_void, ctx: *const u8) -> i32;
                fn CreateToolhelp32Snapshot(flags: u32, pid: u32) -> *mut c_void;
                fn Thread32First(snap: *mut c_void, entry: *mut u8) -> i32;
                fn Thread32Next(snap: *mut c_void, entry: *mut u8) -> i32;
                fn GetCurrentProcessId() -> u32;
                fn CloseHandle(h: *mut c_void) -> i32;
            }
            #[repr(C)]
            struct Te32 {
                dw_size: u32,
                cnt_usage: u32,
                th32_thread_id: u32,
                th32_owner_process_id: u32,
                th32_priority_class: i32,
                c_thread_priority: i32,
                dw_flags: u32,
            }
            let target = {
                #[link(name = "kernel32")]
                unsafe extern "system" {
                    fn LoadLibraryExW(n: *const u16, f: *mut c_void, flags: u32) -> *mut c_void;
                    fn GetProcAddress(m: *mut c_void, n: *const u8) -> *const c_void;
                }
                let name: Vec<u16> = "d3d12.dll\0".encode_utf16().collect();
                let h = unsafe { LoadLibraryExW(name.as_ptr(), core::ptr::null_mut(), 0x800) };
                if h.is_null() {
                    return;
                }
                let p = unsafe { GetProcAddress(h, b"D3D12CreateDevice\0".as_ptr()) };
                if p.is_null() {
                    return;
                }
                p as usize
            };
            let self_tid = current_tid();
            let mut armed: Vec<u32> = Vec::new();
            loop {
                unsafe {
                    let snap = CreateToolhelp32Snapshot(0x4, 0);
                    if !snap.is_null() && snap as isize != -1 {
                        let mut te: Te32 = core::mem::zeroed();
                        te.dw_size = core::mem::size_of::<Te32>() as u32;
                        let mut ok = Thread32First(snap, &mut te as *mut Te32 as *mut u8);
                        while ok != 0 {
                            let tid = te.th32_thread_id;
                            if te.th32_owner_process_id == GetCurrentProcessId() && tid != self_tid && !armed.contains(&tid) {
                                let h = OpenThread(0x0002 | 0x0008 | 0x0010, 0, tid);
                                if !h.is_null() {
                                    if SuspendThread(h) != u32::MAX {
                                        let mut buf = [0u8; 1232];
                                        core::ptr::write_unaligned(buf.as_mut_ptr().add(48) as *mut u32, 0x100011u32);
                                        if GetThreadContext(h, buf.as_mut_ptr()) != 0 {
                                            core::ptr::write_unaligned(buf.as_mut_ptr().add(72) as *mut u64, target as u64);
                                            let dr7 = core::ptr::read_unaligned(buf.as_mut_ptr().add(112) as *const u64);
                                            core::ptr::write_unaligned(
                                                buf.as_mut_ptr().add(112) as *mut u64,
                                                (dr7 & !0xF0001u64) | 1,
                                            );
                                            if SetThreadContext(h, buf.as_ptr()) != 0 {
                                                armed.push(tid);
                                            }
                                        }
                                        ResumeThread(h);
                                    }
                                    CloseHandle(h);
                                }
                            }
                            ok = Thread32Next(snap, &mut te as *mut Te32 as *mut u8);
                        }
                        CloseHandle(snap);
                    }
                }
                std::thread::sleep(std::time::Duration::from_millis(500));
            }
        });
    }

    // J9h DIAG (RTC_DIAG_HRDR4=1): DR0 on D3D12Core's CreateCommandQueue impl
    // (orig device vtbl slot 8) — fires for ANY device object (hooked or not).
    // Atomics ring (rcx=this device, ret=caller), per-thread budget 64 then
    // disarm. Answers: is the checkpoint device our hooked object or another?
    static HRDR4_ON: OnceLock<bool> = OnceLock::new();
    pub fn hrdr4_enabled() -> bool {
        *HRDR4_ON.get_or_init(|| std::env::var("RTC_DIAG_HRDR4").map(|v| v == "1").unwrap_or(false))
    }
    static HRDR4_STARTED: AtomicU32 = AtomicU32::new(0);
    const HRDR4_LEN: usize = 1024;
    static HRDR4_SEQ: AtomicUsize = AtomicUsize::new(0);
    static HRDR4_THIS: [AtomicUsize; HRDR4_LEN] = [const { AtomicUsize::new(0) }; HRDR4_LEN];
    static HRDR4_RET: [AtomicUsize; HRDR4_LEN] = [const { AtomicUsize::new(0) }; HRDR4_LEN];
    static HRDR4_TID: [AtomicU32; HRDR4_LEN] = [const { AtomicU32::new(0) }; HRDR4_LEN];
    static HRDR4_T: [AtomicU64; HRDR4_LEN] = [const { AtomicU64::new(0) }; HRDR4_LEN];
    static HRDR4_BUDGET: OnceLock<Mutex<std::collections::HashMap<u32, u32>>> = OnceLock::new();

    unsafe fn hrdr4_step(info: *mut ExceptionPointers) -> bool {
        let ctx = unsafe { (*info).context } as *mut u8;
        if ctx.is_null() {
            return false;
        }
        let dr6 = unsafe { core::ptr::read_unaligned(ctx.add(0x68) as *const u64) };
        if dr6 & 1 == 0 {
            return false;
        }
        let reg = |off: usize| (unsafe { core::ptr::read_unaligned(ctx.add(off) as *const u64) }) as usize;
        let this = reg(0x80);
        let rsp = reg(0x98);
        let ret = if rsp != 0 && readable_len(rsp, 8) >= 8 {
            (unsafe { core::ptr::read_unaligned(rsp as *const u64) }) as usize
        } else {
            0
        };
        let tid = current_tid();
        let over = match HRDR4_BUDGET.get_or_init(|| Mutex::new(std::collections::HashMap::new())).try_lock() {
            Ok(mut g) => {
                let c = g.entry(tid).or_insert(0);
                *c += 1;
                *c > 64
            }
            Err(_) => false,
        };
        if !over {
            let k = HRDR4_SEQ.fetch_add(1, Ordering::Relaxed) % HRDR4_LEN;
            HRDR4_THIS[k].store(this, Ordering::Relaxed);
            HRDR4_RET[k].store(ret, Ordering::Relaxed);
            HRDR4_TID[k].store(tid, Ordering::Relaxed);
            HRDR4_T[k].store(crate::typed_common::tick_ms(), Ordering::Relaxed);
        }
        let claim = cfg!(rtc_module = "gfx_x");
        if claim {
            unsafe { core::ptr::write_unaligned(ctx.add(0x68) as *mut u64, dr6 & !1u64) };
            if over {
                let dr7 = unsafe { core::ptr::read_unaligned(ctx.add(0x70) as *const u64) };
                unsafe { core::ptr::write_unaligned(ctx.add(0x70) as *mut u64, dr7 & !1u64) };
            }
        }
        claim
    }

    pub fn hrdr4_dump() -> String {
        let total = HRDR4_SEQ.load(Ordering::Relaxed);
        let n = total.min(HRDR4_LEN);
        let start = total - n;
        let mut s = format!("HRDR4RING count={total} last[{start}..{total}]:");
        for k in start..total {
            let i = k % HRDR4_LEN;
            s.push_str(&format!(
                " [t={} tid={} this={:#x} ret={}]",
                HRDR4_T[i].load(Ordering::Relaxed),
                HRDR4_TID[i].load(Ordering::Relaxed),
                HRDR4_THIS[i].load(Ordering::Relaxed),
                describe_addr(HRDR4_RET[i].load(Ordering::Relaxed))
            ));
        }
        s
    }

    pub fn hrdr4_start() {
        if !hrdr4_enabled() || HRDR4_STARTED.swap(1, Ordering::SeqCst) != 0 {
            return;
        }
        let _ = std::thread::Builder::new().name("rtc-hrdr4".into()).spawn(|| {
            #[link(name = "kernel32")]
            unsafe extern "system" {
                fn OpenThread(access: u32, inherit: i32, tid: u32) -> *mut c_void;
                fn SuspendThread(h: *mut c_void) -> u32;
                fn ResumeThread(h: *mut c_void) -> u32;
                fn GetThreadContext(h: *mut c_void, ctx: *mut u8) -> i32;
                fn SetThreadContext(h: *mut c_void, ctx: *const u8) -> i32;
                fn CreateToolhelp32Snapshot(flags: u32, pid: u32) -> *mut c_void;
                fn Thread32First(snap: *mut c_void, entry: *mut u8) -> i32;
                fn Thread32Next(snap: *mut c_void, entry: *mut u8) -> i32;
                fn GetCurrentProcessId() -> u32;
                fn CloseHandle(h: *mut c_void) -> i32;
            }
            #[repr(C)]
            struct Te32 {
                dw_size: u32,
                cnt_usage: u32,
                th32_thread_id: u32,
                th32_owner_process_id: u32,
                th32_priority_class: i32,
                c_thread_priority: i32,
                dw_flags: u32,
            }
            // target = orig device vtbl slot8 fn (shared by all device objects)
            #[cfg(rtc_module = "gfx_x")]
            let target = match crate::devwrap::realdev_orig_slot8() {
                Some(a) => a,
                None => return,
            };
            #[cfg(not(rtc_module = "gfx_x"))]
            let target = {
                #[link(name = "kernel32")]
                unsafe extern "system" {
                    fn LoadLibraryExW(n: *const u16, f: *mut c_void, flags: u32) -> *mut c_void;
                    fn GetProcAddress(m: *mut c_void, n: *const u8) -> *const c_void;
                }
                unsafe {
                    let name: Vec<u16> = "d3d12.dll\0".encode_utf16().collect();
                    let h = LoadLibraryExW(name.as_ptr(), core::ptr::null_mut(), 0x800);
                    if h.is_null() {
                        return;
                    }
                    let p = GetProcAddress(h, b"D3D12CreateDevice\0".as_ptr());
                    if p.is_null() {
                        return;
                    }
                    const IID_DEV: [u32; 4] = [0x189819f1, 0x1db6, 0x4b57, 0];
                    let mut iid_bytes = [0u8; 16];
                    iid_bytes[0..4].copy_from_slice(&IID_DEV[0].to_le_bytes());
                    iid_bytes[4..6].copy_from_slice(&(IID_DEV[1] as u16).to_le_bytes());
                    iid_bytes[6..8].copy_from_slice(&(IID_DEV[2] as u16).to_le_bytes());
                    for (i, b) in [0xbeu8, 0x54, 0x18, 0x21, 0x33, 0x9b, 0x85, 0xf7].iter().enumerate() {
                        iid_bytes[8 + i] = *b;
                    }
                    let create_dev: unsafe extern "system" fn(*mut c_void, u32, *const u8, *mut *mut c_void) -> i32 =
                        core::mem::transmute(p);
                    let mut tmp: *mut c_void = core::ptr::null_mut();
                    if create_dev(core::ptr::null_mut(), 0xb000, iid_bytes.as_ptr(), &mut tmp) < 0 || tmp.is_null() {
                        return;
                    }
                    let vt = *(tmp as *const usize);
                    let f8 = *(vt as *const usize).add(8);
                    let rel: unsafe extern "system" fn(*mut c_void) -> u32 = core::mem::transmute(*(vt as *const usize).add(2));
                    rel(tmp);
                    f8
                }
            };
            let self_tid = current_tid();
            let mut armed: Vec<u32> = Vec::new();
            loop {
                unsafe {
                    let snap = CreateToolhelp32Snapshot(0x4, 0);
                    if !snap.is_null() && snap as isize != -1 {
                        let mut te: Te32 = core::mem::zeroed();
                        te.dw_size = core::mem::size_of::<Te32>() as u32;
                        let mut ok = Thread32First(snap, &mut te as *mut Te32 as *mut u8);
                        while ok != 0 {
                            let tid = te.th32_thread_id;
                            if te.th32_owner_process_id == GetCurrentProcessId() && tid != self_tid && !armed.contains(&tid) {
                                let h = OpenThread(0x0002 | 0x0008 | 0x0010, 0, tid);
                                if !h.is_null() {
                                    if SuspendThread(h) != u32::MAX {
                                        let mut buf = [0u8; 1232];
                                        core::ptr::write_unaligned(buf.as_mut_ptr().add(48) as *mut u32, 0x100011u32);
                                        if GetThreadContext(h, buf.as_mut_ptr()) != 0 {
                                            core::ptr::write_unaligned(buf.as_mut_ptr().add(72) as *mut u64, target as u64);
                                            let dr7 = core::ptr::read_unaligned(buf.as_mut_ptr().add(112) as *const u64);
                                            core::ptr::write_unaligned(
                                                buf.as_mut_ptr().add(112) as *mut u64,
                                                (dr7 & !0xF0001u64) | 1,
                                            );
                                            if SetThreadContext(h, buf.as_ptr()) != 0 {
                                                armed.push(tid);
                                            }
                                        }
                                        ResumeThread(h);
                                    }
                                    CloseHandle(h);
                                }
                            }
                            ok = Thread32Next(snap, &mut te as *mut Te32 as *mut u8);
                        }
                        CloseHandle(snap);
                    }
                }
                std::thread::sleep(std::time::Duration::from_millis(500));
            }
        });
    }

    unsafe fn hrdr_step(info: *mut ExceptionPointers) -> bool {
        let ctx = unsafe { (*info).context } as *mut u8;
        if ctx.is_null() {
            return false;
        }
        let dr6 = unsafe { core::ptr::read_unaligned(ctx.add(0x68) as *const u64) };
        if dr6 & 1 == 0 {
            return false;
        }
        let hr = unsafe { core::ptr::read_unaligned(ctx.add(0x80) as *const u64) } as u32;
        let rsp = unsafe { core::ptr::read_unaligned(ctx.add(0x98) as *const u64) } as usize;
        let ret = if rsp != 0 && readable_len(rsp, 8) >= 8 {
            (unsafe { core::ptr::read_unaligned(rsp as *const u64) }) as usize
        } else {
            0
        };
        // Caller-preserved rsi (ctx in the ba3770 family). dev60 deref deferred
        // to dump time (per-hit VirtualQuery cost stalled loading — hrdrB).
        let rsi = unsafe { core::ptr::read_unaligned(ctx.add(0xA8) as *const u64) } as usize;
        let dev60 = 0usize;
        let total = HRDR_SEQ.fetch_add(1, Ordering::Relaxed);
        if total < HRDR_CAP {
            let k = total % HRDR_LEN;
            HRDR_HR[k].store(hr, Ordering::Relaxed);
            HRDR_RET[k].store(ret, Ordering::Relaxed);
            HRDR_RSI[k].store(rsi, Ordering::Relaxed);
            HRDR_DEV60[k].store(dev60, Ordering::Relaxed);
            HRDR_TID[k].store(current_tid(), Ordering::Relaxed);
            HRDR_T[k].store(crate::typed_common::tick_ms(), Ordering::Relaxed);
        }
        let claim = cfg!(rtc_module = "gfx_x");
        if claim {
            unsafe { core::ptr::write_unaligned(ctx.add(0x68) as *mut u64, dr6 & !1u64) };
            // Per-thread budget (exact tid): loading threads burn thousands of
            // wrapper hits (one caller spammed 2002 in a single tick — hrdrD);
            // disarm THIS thread past 4000 so the checkpoint thread (few calls
            // in the window) stays armed without VEH-cost stall (hrdrB watchdog).
            static HRDR_BUDGET: OnceLock<Mutex<std::collections::HashMap<u32, u32>>> = OnceLock::new();
            let tid = current_tid();
            let over = match HRDR_BUDGET.get_or_init(|| Mutex::new(std::collections::HashMap::new())).try_lock() {
                Ok(mut g) => {
                    let c = g.entry(tid).or_insert(0);
                    *c += 1;
                    *c > 4000
                }
                Err(_) => false,
            };
            if over {
                let dr7 = unsafe { core::ptr::read_unaligned(ctx.add(0x70) as *const u64) };
                unsafe { core::ptr::write_unaligned(ctx.add(0x70) as *mut u64, dr7 & !1u64) };
            }
        }
        claim
    }

    pub fn hrdr_dump() -> String {
        let total = HRDR_SEQ.load(Ordering::Relaxed);
        let n = total.min(HRDR_LEN);
        let start = total - n;
        let mut s = format!("HRDRRING count={total} last[{start}..{total}]:");
        for k in start..total {
            let i = k % HRDR_LEN;
            let rsi = HRDR_RSI[i].load(Ordering::Relaxed);
            let dev60 = if rsi != 0 && readable_len(rsi + 0x60, 8) >= 8 {
                (unsafe { core::ptr::read_unaligned((rsi + 0x60) as *const u64) }) as usize
            } else {
                0
            };
            let dev60vt = if dev60 != 0 && readable_len(dev60, 8) >= 8 {
                (unsafe { core::ptr::read_unaligned(dev60 as *const u64) }) as usize
            } else {
                0
            };
            s.push_str(&format!(
                " [t={} tid={} hr={:#010x} ret={} rsi={:#x} dev60={:#x}/{}]",
                HRDR_T[i].load(Ordering::Relaxed),
                HRDR_TID[i].load(Ordering::Relaxed),
                HRDR_HR[i].load(Ordering::Relaxed),
                describe_addr(HRDR_RET[i].load(Ordering::Relaxed)),
                rsi,
                dev60,
                describe_addr(dev60vt)
            ));
        }
        s
    }

    pub fn hrdr_start() {
        if !hrdr_enabled() || HRDR_STARTED.swap(1, Ordering::SeqCst) != 0 {
            return;
        }
        let _ = std::thread::Builder::new().name("rtc-hrdr".into()).spawn(|| {
            #[link(name = "kernel32")]
            unsafe extern "system" {
                fn OpenThread(access: u32, inherit: i32, tid: u32) -> *mut c_void;
                fn SuspendThread(h: *mut c_void) -> u32;
                fn ResumeThread(h: *mut c_void) -> u32;
                fn GetThreadContext(h: *mut c_void, ctx: *mut u8) -> i32;
                fn SetThreadContext(h: *mut c_void, ctx: *const u8) -> i32;
                fn CreateToolhelp32Snapshot(flags: u32, pid: u32) -> *mut c_void;
                fn Thread32First(snap: *mut c_void, entry: *mut u8) -> i32;
                fn Thread32Next(snap: *mut c_void, entry: *mut u8) -> i32;
                fn GetCurrentProcessId() -> u32;
                fn CloseHandle(h: *mut c_void) -> i32;
            }
            #[repr(C)]
            struct Te32 {
                dw_size: u32,
                cnt_usage: u32,
                th32_thread_id: u32,
                th32_owner_process_id: u32,
                th32_priority_class: i32,
                c_thread_priority: i32,
                dw_flags: u32,
            }
            let base = match img_base() {
                Some(b) => b,
                None => return,
            };
            let target = base + 0x4e9b660;
            let mut armed: Vec<u32> = Vec::new();
            // J9h: arm only after init (wrapper is hit per-allocation during
            // init; VEH cost there stalls the title into its 30 s watchdog —
            // MEASURED hrdrA). Loading/checkpoint phase is the window of interest.
            std::thread::sleep(std::time::Duration::from_secs(25));
            let self_tid = current_tid();
            loop {
                if HRDR_SEQ.load(Ordering::Relaxed) >= HRDR_CAP {
                    break;
                }
                unsafe {
                    let snap = CreateToolhelp32Snapshot(0x4, 0);
                    if !snap.is_null() && snap as isize != -1 {
                        let mut te: Te32 = core::mem::zeroed();
                        te.dw_size = core::mem::size_of::<Te32>() as u32;
                        let mut ok = Thread32First(snap, &mut te as *mut Te32 as *mut u8);
                        while ok != 0 {
                            let tid = te.th32_thread_id;
                            if te.th32_owner_process_id == GetCurrentProcessId() && tid != self_tid && !armed.contains(&tid) {
                                let h = OpenThread(0x0002 | 0x0008 | 0x0010, 0, tid);
                                if !h.is_null() {
                                    if SuspendThread(h) != u32::MAX {
                                        let mut buf = [0u8; 1232];
                                        // CONTEXT flags @48; Dr0 @72; Dr7 @112.
                                        core::ptr::write_unaligned(buf.as_mut_ptr().add(48) as *mut u32, 0x100011u32);
                                        if GetThreadContext(h, buf.as_mut_ptr()) != 0 {
                                            core::ptr::write_unaligned(buf.as_mut_ptr().add(72) as *mut u64, target as u64);
                                            let dr7 = core::ptr::read_unaligned(buf.as_mut_ptr().add(112) as *const u64);
                                            core::ptr::write_unaligned(
                                                buf.as_mut_ptr().add(112) as *mut u64,
                                                (dr7 & !0xF0001u64) | 1,
                                            );
                                            if SetThreadContext(h, buf.as_ptr()) != 0 {
                                                armed.push(tid);
                                            }
                                        }
                                        ResumeThread(h);
                                    }
                                    CloseHandle(h);
                                }
                            }
                            ok = Thread32Next(snap, &mut te as *mut Te32 as *mut u8);
                        }
                        CloseHandle(snap);
                    }
                }
                std::thread::sleep(std::time::Duration::from_millis(500));
            }
            trace_try(&format!("HRDRRING arm done hits={} armed={}", HRDR_SEQ.load(Ordering::Relaxed), armed.len()));
        });
    }

    static KEYS: Mutex<KeyTable> = Mutex::new(KeyTable::new());

    fn wide(s: &str) -> Vec<u16> {
        s.encode_utf16().chain(core::iter::once(0)).collect()
    }

    const ASSERT_SKIPS: [(&str, &[u8]); 5] = [
        (
            "RTC_DESC_HEAP_SKIP_ASSERT",
            &[0x48, 0x85, 0xdb, 0x74, 0x06, 0x49, 0x39, 0xde, 0x74, 0x01],
        ),
        ("RTC_SPAN_SKIP_ASSERT", &[0x48, 0x3d, 0xff, 0xff, 0x1f, 0x00, 0x76, 0x01]),
        // audio worker/job assert IMG+0x1d52fa1: mov rax,[rax+0x1438]; cmp rax,-1; je -> int3
        ("RTC_APU_SKIP_ASSERT", &[0x48, 0x8b, 0x80, 0x38, 0x14, 0x00, 0x00, 0x48, 0x83, 0xf8, 0xff, 0x74, 0x01]),
        // J9f marker-check assert IMG+0x131a2ad: word[obj+0x10]&0x1f80 selects a checker
        // (0x193de10 for 0x980, 0x6dc20 via thunk otherwise); false -> int3, and the byte
        // after the int3 jumps back to the success path (node-mark tail at +0x131a2c0).
        ("RTC_MARK_SKIP_ASSERT", &[0xe8, 0x45, 0xb2, 0xba, 0x03, 0xeb, 0xe0]),
        // J9h chunk-allocator assert IMG+0x2474680: allocator call returns NULL ->
        // je int3; fallthrough jmp is the normal ret path (rax ignored by caller F).
        ("RTC_ALLOC_SKIP_ASSERT", &[0xe8, 0x6a, 0xb6, 0xac, 0x03, 0x48, 0x85, 0xc0, 0x74, 0x05]),
    ];

    static SKIP_ON: [OnceLock<bool>; ASSERT_SKIPS.len()] =
        [OnceLock::new(), OnceLock::new(), OnceLock::new(), OnceLock::new(), OnceLock::new()];

    // J9f experiment (RTC_MARK_SKIP_ASSERT=2): at the 0x131a2ad int3, emulate a plain
    // return from the marker function (restore rsi, pop its frame) WITHOUT running the
    // node-marking tail. A/B against mode 1 (fallthrough into the tail).
    static MARK_MODE: OnceLock<u8> = OnceLock::new();

    fn mark_mode() -> u8 {
        *MARK_MODE.get_or_init(|| match std::env::var("RTC_MARK_SKIP_ASSERT") {
            Ok(v) if v == "2" => 2,
            _ => 1,
        })
    }

    unsafe fn skip_console_assert(
        info: *mut ExceptionPointers,
        address: usize,
    ) -> Option<(usize, &'static str)> {
        if readable_len(address, 1) < 1 || unsafe { *(address as *const u8) } != 0xcc {
            return None;
        }
        let ctx = unsafe { (*info).context } as *mut u8;
        if ctx.is_null() {
            return None;
        }
        const RIP_OFF: usize = 0xF8;
        let rip = unsafe { core::ptr::read_unaligned(ctx.add(RIP_OFF) as *const u64) } as usize;
        if rip != address {
            return None;
        }
        for (i, (flag, tail)) in ASSERT_SKIPS.iter().enumerate() {
            let on = *SKIP_ON[i]
                .get_or_init(|| std::env::var(flag).map(|v| v == "1" || v == "2").unwrap_or(false));
            if !on || readable_len(address - tail.len(), tail.len()) < tail.len() {
                continue;
            }
            let before = unsafe {
                core::slice::from_raw_parts((address - tail.len()) as *const u8, tail.len())
            };
            if before != *tail {
                continue;
            }
            // J9f mode 2 (marker assert only): return from the marker function now,
            // skipping the node-marking tail the fallthrough would run.
            if *flag == "RTC_MARK_SKIP_ASSERT" && mark_mode() == 2 {
                let rsp = unsafe { core::ptr::read_unaligned(ctx.add(0x98) as *const u64) } as usize;
                if readable_len(rsp, 0x30) >= 0x30 {
                    let saved_rsi = unsafe { core::ptr::read_unaligned((rsp + 0x20) as *const u64) };
                    let ret_addr = unsafe { core::ptr::read_unaligned((rsp + 0x28) as *const u64) };
                    unsafe {
                        core::ptr::write_unaligned(ctx.add(RIP_OFF) as *mut u64, ret_addr);
                        // frame: call(-8) + push rsi(-8) + sub 0x20 => caller rsp is +0x30
                        core::ptr::write_unaligned(ctx.add(0x98) as *mut u64, (rsp + 0x30) as u64);
                        core::ptr::write_unaligned(ctx.add(0xA8) as *mut u64, saved_rsi);
                    }
                    return Some((ret_addr as usize, flag));
                }
            }
            unsafe { core::ptr::write_unaligned(ctx.add(RIP_OFF) as *mut u64, (rip + 1) as u64) };
            return Some((rip + 1, flag));
        }
        None
    }

    /// B2: the RVA inside the MAIN image, or None when the address is in another module.
    fn image_rva(addr: usize) -> Option<usize> {
        let mut m: *mut c_void = core::ptr::null_mut();
        let ok = unsafe { GetModuleHandleExW(FROM_ADDR_NOREF, addr as *const c_void, &mut m) };
        if ok == 0 || m.is_null() {
            return None;
        }
        let base = m as usize;
        let img = unsafe { GetModuleHandleW(core::ptr::null()) } as usize;
        if base == img && addr >= base {
            Some(addr - base)
        } else {
            None
        }
    }

    pub fn describe_addr(addr: usize) -> String {
        let mut m: *mut c_void = core::ptr::null_mut();
        let ok = unsafe { GetModuleHandleExW(FROM_ADDR_NOREF, addr as *const c_void, &mut m) };
        if ok == 0 || m.is_null() {
            return format!("{addr:#x}(no-module)");
        }
        let base = m as usize;
        let img = unsafe { GetModuleHandleW(core::ptr::null()) } as usize;
        let tag = if base == img {
            "IMG".to_string()
        } else if base == OWN_BASE.load(Ordering::Relaxed) {
            "PROXY".to_string()
        } else if base == NTDLL_BASE.load(Ordering::Relaxed) {
            "NTDLL".to_string()
        } else if base == KERNELBASE_BASE.load(Ordering::Relaxed) {
            "KERNELBASE".to_string()
        } else if base == KERNEL32_BASE.load(Ordering::Relaxed) {
            "KERNEL32".to_string()
        } else if base >= 0x7ff0_0000_0000 {
            // Unknown system/proxy module: name it (was MOD@base, which hid
            // faulting-module identity in AV backtraces — J8 next-wall hunt).
            module_basename(addr)
        } else {
            format!("MOD@{base:#x}")
        };
        format!("{tag}+{:#x}", addr - base)
    }

    pub fn module_basename(addr: usize) -> String {
        let mut m: *mut c_void = core::ptr::null_mut();
        let ok = unsafe { GetModuleHandleExW(FROM_ADDR_NOREF, addr as *const c_void, &mut m) };
        if ok == 0 || m.is_null() {
            return "?".to_string();
        }
        let mut buf = [0u16; 260];
        let n = unsafe { GetModuleFileNameW(m, buf.as_mut_ptr(), buf.len() as u32) } as usize;
        if n == 0 {
            return "?".to_string();
        }
        let full = String::from_utf16_lossy(&buf[..n.min(buf.len())]);
        full.rsplit(['\\', '/']).next().unwrap_or("?").to_string()
    }

    pub fn backtrace_string(skip: u32, n: u32) -> String {
        let n = n.clamp(1, 32);
        let mut frames: [*mut c_void; 32] = [core::ptr::null_mut(); 32];
        let got = unsafe { RtlCaptureStackBackTrace(skip, n, frames.as_mut_ptr(), core::ptr::null_mut()) } as usize;
        let v: Vec<String> = frames[..got].iter().map(|f| describe_addr(*f as usize)).collect();
        v.join(" <- ")
    }

    fn alloc_table_line(rsi: usize, rip: usize) -> Option<String> {
        const WALL: usize = 0x16f_71fb;
        const TABLE_RVA: usize = 0xaad_45b0;
        let img = unsafe { GetModuleHandleW(core::ptr::null()) } as usize;
        if img == 0 || rip.wrapping_sub(img) != WALL {
            return None;
        }
        let table = img + TABLE_RVA;
        if readable_len(table, 9 * 8) < 9 * 8 {
            return None;
        }
        let mut parts = Vec::new();
        for i in 0..9 {
            let p = unsafe { core::ptr::read_unaligned((table + 8 * i) as *const usize) };
            if p == 0 {
                parts.push(format!("[{i}]=0"));
                continue;
            }
            let vt = if readable_len(p, 8) >= 8 {
                unsafe { core::ptr::read_unaligned(p as *const usize) }
            } else {
                0
            };
            let slot0 = if vt != 0 && readable_len(vt, 8) >= 8 {
                unsafe { core::ptr::read_unaligned(vt as *const usize) }
            } else {
                0
            };
            parts.push(format!(
                "[{i}]={p:#x} vt={} slot0={}",
                describe_addr(vt),
                describe_addr(slot0)
            ));
        }
        let b = if readable_len(rsi + 0x10, 1) >= 1 {
            unsafe { core::ptr::read_unaligned((rsi + 0x10) as *const u8) }
        } else {
            0
        };
        let (cl, dl, idx) = alloc_class(b);
        Some(format!(
            "VEH alloc_table rsi10={b:#04x} cl={cl} dl={dl} idx={idx} round={} | {}",
            cl & 1,
            parts.join(" ")
        ))
    }

    fn code_bytes_line(address: usize) -> String {
        const BEFORE: usize = 0x60;
        const AFTER: usize = 0x20;
        let start = address.saturating_sub(BEFORE);
        let n = readable_len(start, BEFORE + AFTER);
        let (s, len, split) = if n > BEFORE {
            (start, n, BEFORE)
        } else {
            (address, readable_len(address, AFTER), 0)
        };
        if len == 0 || s == 0 {
            return format!("VEH code_bytes unreadable at {}", describe_addr(address));
        }
        let bytes = unsafe { core::slice::from_raw_parts(s as *const u8, len) };
        let (a, b) = bytes.split_at(split.min(len));
        format!(
            "VEH code_bytes start={} len={len} split_at_exception_address={split}: {} | {}",
            describe_addr(s),
            hex(a),
            hex(b)
        )
    }

    unsafe fn fatal_extras(info: *mut ExceptionPointers, rec: *mut ExceptionRecord, code: u32, address: usize) {
        if rq5_policy().oneshot {
            unsafe { oneshot_extras(info, address) };
        }
        if rq5_policy().fault_ctx {
            unsafe { fault_ctx(info, rec, address) };
        }
        let ctx = unsafe { (*info).context } as *const u8;
        if !ctx.is_null() {

            let r = |off: usize| unsafe { core::ptr::read_unaligned(ctx.add(off) as *const u64) };
            let eflags = unsafe { core::ptr::read_unaligned(ctx.add(0x44) as *const u32) };
            let rsp = r(0x98) as usize;
            let (top0, top1) = if readable_len(rsp, 16) >= 16 {
                unsafe {
                    (
                        core::ptr::read_unaligned(rsp as *const u64) as usize,
                        core::ptr::read_unaligned((rsp + 8) as *const u64) as usize,
                    )
                }
            } else {
                (0, 0)
            };
            let stack_at = |base: usize, off: usize| -> u64 {
                let at = base.wrapping_add(off);
                if readable_len(at, 8) < 8 { return 0; }
                unsafe { core::ptr::read_unaligned(at as *const u64) }
            };
            let rip = r(0xF8) as usize;
            // P-0027: a call/jmp through a NULL pointer faults fetching address 0.
            // Name the caller and dump return addresses so resolve_rva.py can symbolise.
            if code == 0xC000_0005 {
                let np = unsafe { (*rec).num_params };
                if np >= 2 && unsafe { (*rec).info[0] } == 8 && unsafe { (*rec).info[1] } == 0 {
                    let mut words = Vec::new();
                    for i in 0..8 {
                        words.push(format!("{:#x}", stack_at(rsp, i * 8)));
                    }
                    trace_try(&format!(
                        "VEH RIP0 caller={} rsp={rsp:#x} stack=[{}] — NULL function pointer; \
                         see NULLSLOT/VTAUDIT above",
                        describe_addr(rip),
                        words.join(",")
                    ));
                }
            }
            trace_try(&format!(
                "VEH regs rip={} rsp={rsp:#x} rax={:#x} rcx={:#x} rdx={:#x} r8={:#x} r9={:#x} rbx={:#x} rbp={:#x} \
                 rsi={:#x} rdi={:#x} eflags={eflags:#x} [rsp]={} [rsp+8]={} [rsp+0x70]={:#x} [rsp+0x78]={:#x}",
                describe_addr(rip),
                r(0x78),
                r(0x80),
                r(0x88),
                r(0xB8),
                r(0xC0),
                r(0x90),
                r(0xA0),
                r(0xA8),
                r(0xB0),
                if top0 != 0 { describe_addr(top0) } else { "unreadable".into() },
                if top1 != 0 { describe_addr(top1) } else { "unreadable".into() },

                stack_at(rsp, 0x70),
                stack_at(rsp, 0x78),
            ));
            if std::env::var("RTC_DIAG_ALLOC_TABLE").map(|v| v == "1").unwrap_or(false) {
                if let Some(line) = alloc_table_line(r(0xA8) as usize, rip) {
                    trace_try(&line);
                }
            }
        }
        if code == 0xC000_0005 {
            let np = unsafe { (*rec).num_params };
            if np >= 2 {
                let (kind, va) = unsafe { ((*rec).info[0], (*rec).info[1]) };
                let k = match kind {
                    0 => "read",
                    1 => "write",
                    8 => "execute(DEP)",
                    _ => "unknown",
                };
                trace_try(&format!("VEH av kind={k} target={va:#x}"));
                // P-0028: a write to a tiny address is a NULL struct-pointer the
                // title wrote through; name the last layer call that returned null.
                #[cfg(rtc_module = "gfx_x")]
                if kind == 1 && va <= 0x1000 {
                    trace_try(&format!(
                        "VEH WRITE_SMALL rip={} addr={va:#x} — last layer null/fail returns:",
                        describe_addr(address)
                    ));
                    crate::null_ring::dump_last("WRITE_SMALL");
                }
            }
        }
        if rq5_policy().veh_bytes {
            trace_try(&code_bytes_line(address));
        }
        trace_try(&format!("VEH ledger[last 12]: {}", ledger_dump_try(12)));
        if let Ok(g) = KEYS.try_lock() {
            trace_try(&format!("VEH summary: {}", g.summary(24)));
        }
    }

    unsafe fn read_u64(p: usize) -> Option<u64> {
        if p == 0 || readable_len(p, 8) < 8 {
            return None;
        }
        Some(unsafe { core::ptr::read_unaligned(p as *const u64) })
    }

    unsafe fn argument_object_vtbl(object: usize) -> Option<usize> {
        let p = (unsafe { read_u64(object) })? as usize;
        if p == 0 || readable_len(p, 8) < 8 {
            return None;
        }
        Some(p)
    }

    unsafe fn read_ascii(p: usize, max: usize) -> Option<String> {
        let n = readable_len(p, max);
        if p == 0 || n == 0 {
            return None;
        }
        let bytes = unsafe { core::slice::from_raw_parts(p as *const u8, n) };
        let end = bytes.iter().position(|&b| b == 0)?;
        let s = &bytes[..end];
        if s.is_empty() || !s.iter().all(|&b| (0x20..0x7f).contains(&b)) {
            return None;
        }
        Some(String::from_utf8_lossy(s).into_owned())
    }

    unsafe fn read_u32(p: usize) -> Option<u32> {
        if p == 0 || readable_len(p, 4) < 4 {
            return None;
        }
        Some(unsafe { core::ptr::read_unaligned(p as *const u32) })
    }

    unsafe fn dump_hex(p: usize, n: usize) -> String {
        let k = readable_len(p, n);
        if k == 0 {
            return format!("{} unreadable", describe_addr(p));
        }
        let b = unsafe { core::slice::from_raw_parts(p as *const u8, k) };
        hex(b)
    }

    static LAST_THROW_PLUS8: AtomicU64 = AtomicU64::new(0);
    static LAST_THROW_IN_INIT: AtomicU32 = AtomicU32::new(0);

    /// P-0032: per-thread one-shot latch = TEB->[0]+0x1440 (byte) / +0x1438 (owner tid).
    /// MEASURED: the read discriminates by thread (0/0x0 on a thread that never entered,
    /// 1/<own tid> on one that did), and our slot-0x85 calls run INSIDE the init, so a
    /// set latch there means "in progress", not "failed". It is per-thread TLS, so read
    /// it on the current thread only (a watcher thread sees its own slot). The release
    /// point (owner -> -1) was NOT observed at later fault sites; the wall that closed is
    /// the re-entry trap at 0x1d52fa1, not the latch value.
    pub(crate) fn guard_state() -> Option<(u8, u64)> {
        #[cfg(target_arch = "x86_64")]
        let teb: usize = unsafe {
            let p: usize;
            core::arch::asm!("mov {}, gs:[0x58]", out(reg) p, options(nostack, readonly, preserves_flags));
            p
        };
        #[cfg(not(target_arch = "x86_64"))]
        let teb: usize = 0;
        if teb == 0 {
            return None;
        }
        let base = unsafe { read_u64(teb) }? as usize;
        if base == 0 || readable_len(base + 0x1438, 9) < 9 {
            return None;
        }
        let owner = unsafe { core::ptr::read_unaligned((base + 0x1438) as *const u64) };
        let byte = unsafe { core::ptr::read_unaligned((base + 0x1440) as *const u8) };
        Some((byte, owner))
    }

    /// True when `frame` is the return address of the `call` to the 3-attempt init
    /// helper inside the one-shot wrapper. Matched by the bytes after the call
    /// (`test al,al; jne; mov rax,gs:[0x58]`), so no image RVA is hard-coded.
    fn is_oneshot_init_frame(frame: usize) -> bool {
        if frame < 32 {
            return false;
        }
        let at = frame - 5;
        if readable_len(at, 15) < 15 {
            return false;
        }
        let b = unsafe { core::slice::from_raw_parts(at as *const u8, 15) };
        b[0] == 0xE8 && b[5..15] == [0x84, 0xC0, 0x75, 0x2F, 0x65, 0x48, 0x8B, 0x04, 0x25, 0x58]
    }

    unsafe fn oneshot_extras(info: *mut ExceptionPointers, address: usize) {
        let ctx = unsafe { (*info).context } as *const u8;
        if ctx.is_null() {
            return;
        }
        let r = |off: usize| unsafe { core::ptr::read_unaligned(ctx.add(off) as *const u64) };
        let (rsp, rdi) = (r(0x98) as usize, r(0xB0) as usize);
        match guard_state() {
            Some((byte, owner)) => trace_try(&format!(
                "ONESHOT at={} tid={} guard_byte={byte} guard_owner={owner:#x} owner_is_tid={} \
                 last_cpp_throw_plus8={:#x} last_cpp_throw_in_init={}",
                describe_addr(address),
                current_tid(),
                owner == current_tid() as u64,
                LAST_THROW_PLUS8.load(Ordering::SeqCst),
                LAST_THROW_IN_INIT.load(Ordering::SeqCst),
            )),
            None => trace_try(&format!("ONESHOT at={} guard=unreadable (no TLS slot)", describe_addr(address))),
        }
        let mut slots = Vec::new();
        for i in 0..3 {
            let p = rdi.wrapping_add(8 * i);
            let v = if readable_len(p, 8) >= 8 { unsafe { core::ptr::read_unaligned(p as *const u64) } } else { 0 };
            let vt = if v != 0 && readable_len(v as usize, 8) >= 8 {
                unsafe { core::ptr::read_unaligned(v as usize as *const u64) }
            } else {
                0
            };
            slots.push(format!("[{i}]={v:#x} vt={}", if vt != 0 { describe_addr(vt as usize) } else { "0".into() }));
        }
        trace_try(&format!("ONESHOT arg1 rdi={rdi:#x} {}", slots.join(" ")));
        // The wrapper builds a 7-pointer argument bag at [rsp+0x60]; [0] is the
        // descriptor it hands to the failing job (arg3 of the one-shot call).
        if readable_len(rsp + 0x60, 7 * 8) < 7 * 8 {
            return;
        }
        let mut bag = Vec::new();
        for i in 0..7 {
            let v = unsafe { core::ptr::read_unaligned((rsp + 0x60 + 8 * i) as *const u64) };
            bag.push(format!("{v:#x}"));
        }
        trace_try(&format!("ONESHOT wrapper_args [rsp+0x60..0x98]=[{}]", bag.join(",")));
        for (i, s) in bag.iter().enumerate() {
            let Ok(p) = usize::from_str_radix(s.trim_start_matches("0x"), 16) else { continue };
            if p < 0x10000 || readable_len(p, 0x48) < 0x48 {
                continue;
            }
            let tag = unsafe { core::ptr::read_unaligned((p + 0xe) as *const u16) };
            trace_try(&format!(
                "ONESHOT bag[{i}]={p:#x} word+0xe={tag:#x} bytes={}",
                dump_hex(p, 0x48)
            ));
        }
    }

    /// P-0035 (RTC_DIAG_BREAKCTX, default OFF): at an int3 inside the image, dump the full
    /// context, the code around rip, the stack (with IMG+RVA labels) and 64 bytes at the four
    /// argument registers. Never swallows the exception: the run behaves exactly as before.
    unsafe fn break_ctx(info: *mut ExceptionPointers, address: usize) {
        static SEEN: AtomicU32 = AtomicU32::new(0);
        if SEEN.fetch_add(1, Ordering::SeqCst) >= 48 {
            return;
        }
        if !describe_addr(address).starts_with("IMG+") {
            return;
        }
        let ctx = unsafe { (*info).context } as *const u8;
        if ctx.is_null() {
            return;
        }
        let r = |off: usize| unsafe { core::ptr::read_unaligned(ctx.add(off) as *const u64) } as usize;
        let (rip, rsp) = (r(0xF8), r(0x98));
        trace_try(&format!(
            "BREAKCTX at={} rip={:#x} tid={} rsp={rsp:#x} \
             rax={:#x} rcx={:#x} rdx={:#x} rbx={:#x} rbp={:#x} rsi={:#x} rdi={:#x} \
             r8={:#x} r9={:#x} r10={:#x} r11={:#x} r12={:#x} r13={:#x} r14={:#x} r15={:#x} eflags={:#x}",
            describe_addr(address),
            rip,
            current_tid(),
            r(0x78), r(0x80), r(0x88), r(0x90), r(0xA0), r(0xA8), r(0xB0),
            r(0xB8), r(0xC0), r(0xC8), r(0xD0), r(0xD8), r(0xE0), r(0xE8), r(0xF0),
            r(0x44) & 0xFFFF_FFFF
        ));
        trace_try(&format!(
            "BREAKCTX INSN base={} bytes={}",
            describe_addr(rip.wrapping_sub(32)),
            dump_hex(rip.wrapping_sub(32), 64)
        ));
        // P-0061 DIAG (default OFF): correlate the title's failed-create assert with the
        // most recent PSO-family out-parameter. Never swallows the exception.
        #[cfg(rtc_module = "gfx_x")]
        if crate::devwrap::diag_pso_create() && describe_addr(address) == "IMG+0x5707b8c" {
            trace_try(&format!(
                "PSO DIAG assert rsi={:#x} rcx={:#x} rax={:#x}",
                r(0xA8), r(0x80), r(0x78)
            ));
            trace_try(&crate::devwrap::diag_dump_pso_ring());
        }
        // Stack words that look like return addresses inside the image, with their RVA.
        let mut chain = Vec::new();
        for i in 0..128 {
            let a = rsp + i * 8;
            if readable_len(a, 8) < 8 {
                break;
            }
            let v = unsafe { core::ptr::read_unaligned(a as *const usize) };
            let d = describe_addr(v);
            if d.starts_with("IMG+") {
                chain.push(format!("+{:#x}={d}", i * 8));
                if chain.len() >= 16 {
                    break;
                }
            }
        }
        trace_try(&format!("BREAKCTX CHAIN [{}]", chain.join(" ")));
        for (name, off) in [("rcx", 0x80usize), ("rdx", 0x88), ("r8", 0xB8), ("r9", 0xC0)] {
            let p = r(off);
            if p >= 0x10000 && readable_len(p, 64) >= 64 {
                trace_try(&format!("BREAKCTX MEM reg={name} base={p:#x} bytes={}", dump_hex(p, 64)));
            }
        }
    }

    /// P-0033 (RTC_DIAG_FAULT_CTX, default OFF): at an access violation, find out WHO
    /// holds the faulting address. No locks and no heap: one-shot flag, stack scan and a
    /// bounded scan of every readable general register.
    unsafe fn fault_ctx(info: *mut ExceptionPointers, rec: *mut ExceptionRecord, address: usize) {
        static DONE: AtomicU32 = AtomicU32::new(0);
        if DONE.swap(1, Ordering::SeqCst) != 0 {
            return;
        }
        let code = unsafe { (*rec).code };
        if code != 0xC000_0005 {
            return;
        }
        let nparam = unsafe { *((rec as *const u8).add(24) as *const u32) };
        if nparam < 2 {
            return;
        }
        let kind = unsafe { *((rec as *const u8).add(32) as *const usize) };
        let target = unsafe { *((rec as *const u8).add(40) as *const usize) };
        let ctx = unsafe { (*info).context } as *const u8;
        if ctx.is_null() {
            trace_try("FAULTCTX no context record");
            return;
        }
        let r = |off: usize| unsafe { core::ptr::read_unaligned(ctx.add(off) as *const u64) } as usize;
        let (rip, rsp) = (r(0xF8), r(0x98));
        trace_try(&format!(
            "FAULTCTX code=0x{code:08X} access={} target={target:#x} rip={} rsp={rsp:#x} tid={}",
            if kind == 0 { "read" } else { "write" },
            describe_addr(rip),
            current_tid()
        ));

        let mut hits = 0usize;
        let words = 0x400 / 8;
        for i in 0..words {
            let a = rsp + i * 8;
            if readable_len(a, 8) < 8 {
                break;
            }
            let v = unsafe { core::ptr::read_unaligned(a as *const usize) };
            if v == target {
                trace_try(&format!("FAULTCTX HIT where=stack off=+{:#x} at={a:#x}", i * 8));
                hits += 1;
                if hits >= 16 {
                    break;
                }
            }
        }

        let regs = [
            ("rax", 0x78),
            ("rcx", 0x80),
            ("rdx", 0x88),
            ("rbx", 0x90),
            ("rbp", 0xA0),
            ("rsi", 0xA8),
            ("rdi", 0xB0),
            ("r8", 0xB8),
            ("r9", 0xC0),
            ("r10", 0xC8),
            ("r11", 0xD0),
            ("r12", 0xD8),
            ("r13", 0xE0),
            ("r14", 0xE8),
            ("r15", 0xF0),
        ];
        for (name, off) in regs {
            let v = r(off);
            let base = v & !7;
            if base < 0x10000 || readable_len(base, 0x100) < 0x100 {
                continue;
            }
            let mut found = 0usize;
            for i in 0..(0x100 / 8) {
                let a = base + i * 8;
                let w = unsafe { core::ptr::read_unaligned(a as *const usize) };
                if w == target {
                    trace_try(&format!("FAULTCTX HIT where={name} off=+{:#x} base={base:#x}", i * 8));
                    found += 1;
                }
            }
            if found == 0 {
                trace_try(&format!(
                    "FAULTCTX MEM reg={name} base={base:#x} bytes={}",
                    dump_hex(base, 0x100)
                ));
            }
        }
        trace_try(&format!("FAULTCTX INSN base={} bytes={}", describe_addr(rip & !7), dump_hex(rip & !7, 0x40)));
        trace_try(&format!("FAULTCTX STACK base={rsp:#x} bytes={}", dump_hex(rsp, 0x400)));
        trace_try(&format!("FAULTCTX hits={hits}"));
        #[cfg(rtc_module = "alloc_shim")]
        {
            crate::page_ledger::dump_covering(target, 0);
        }
    }

    unsafe fn cpp_names_near(lo: usize, hi: usize) -> Vec<(usize, String)> {
        let mut out: Vec<(usize, String)> = Vec::new();
        let mut p = lo;
        while p + 3 <= hi {
            if readable_len(p, 3) < 3 {
                p += 1;
                continue;
            }
            let b = unsafe { core::slice::from_raw_parts(p as *const u8, 3) };
            if b == b".?A" {
                if let Some(s) = unsafe { read_ascii(p, 256) } {
                    if s.starts_with(".?A") && !out.iter().any(|(_, x)| x == &s) {
                        out.push((p, s));
                    }
                }
                p += 3;
            } else {
                p += 1;
            }
        }
        out
    }

    unsafe fn catchable_type_decode(
        ct: usize,
        base: usize,
    ) -> Option<(u32, Option<String>, Vec<(u32, String)>)> {
        let td_rva = unsafe { read_u32(ct + 4) }?;
        if td_rva == 0 || base == 0 {
            return None;
        }
        let td = base.wrapping_add(td_rva as usize);
        let direct = unsafe { read_ascii(td + 0x10, 256) }.filter(|s| s.starts_with(".?A"));
        let cluster = unsafe {
            cpp_names_near(td.saturating_sub(0x10), td + 0x60)
                .into_iter()
                .map(|(a, s)| ((a - base) as u32, s))
                .collect()
        };
        Some((td_rva, direct, cluster))
    }

    unsafe fn cta_decode(
        cta: usize,
        base: usize,
    ) -> Option<(u32, Vec<(u32, Option<String>, Vec<(u32, String)>)>)> {
        let n = unsafe { read_u32(cta)? };
        if n == 0 || n > 64 {
            return None;
        }
        let mut types = Vec::new();
        for i in 0..(n.min(4) as usize) {
            let Some(ct_rva) = (unsafe { read_u32(cta + 4 + i * 4) }) else { return None };
            if ct_rva == 0 {
                return None;
            }
            match unsafe { catchable_type_decode(base.wrapping_add(ct_rva as usize), base) } {
                Some(t) => types.push(t),
                None if i == 0 => return None,
                None => types.push((0, None, Vec::new())),
            }
        }
        Some((n, types))
    }

    unsafe fn throw_info_line(throw_info: usize, base: usize) -> String {
        let mut words = [0u32; 4];
        let mut readable = 0usize;
        for (i, slot) in words.iter_mut().enumerate() {
            match unsafe { read_u32(throw_info + i * 4) } {
                Some(v) => {
                    *slot = v;
                    readable += 1;
                }
                None => break,
            }
        }
        let raw: Vec<String> = words[..readable].iter().map(|v| format!("{v:#x}")).collect();
        let mut out = format!("CPPTHROW info=[{}]", raw.join(","));
        if readable < 4 {
            out.push_str(" cta=UNKNOWN(ThrowInfo unreadable)");
            return out;
        }
        let cta_rva = words[3] as usize;
        if cta_rva == 0 || base == 0 {
            out.push_str(" cta=UNKNOWN(pCatchableTypeArray is 0 or base unknown)");
            return out;
        }
        let cta = base.wrapping_add(cta_rva);
        match unsafe { cta_decode(cta, base) } {
            Some((n, types)) => {
                out.push_str(&format!(" cta=+{cta_rva:#x} n={n} base={base:#x}"));
                for (i, (td_rva, direct, cluster)) in types.iter().enumerate() {
                    out.push_str(&format!(" pType{i}=+{td_rva:#x}"));
                    match direct {
                        Some(s) => out.push_str(&format!(" type{i}=\"{s}\"")),
                        None => out.push_str(&format!(" type{i}=UNKNOWN(no .?A at +0x10)")),
                    }
                    for (rva, nm) in cluster {
                        out.push_str(&format!(" cluster@+{rva:#x}=\"{nm}\""));
                    }
                }
                out
            }
            None => {
                out.push_str(&format!(
                    " cta=UNKNOWN(+{cta_rva:#x} did not decode as a CatchableTypeArray)"
                ));
                out.push_str(&format!(" cta_bytes={}", unsafe { dump_hex(cta, 32) }));
                out
            }
        }
    }

    static THROW_COUNT: AtomicU64 = AtomicU64::new(0);
    static MEMSET_GUARD_HITS: AtomicU32 = AtomicU32::new(0);

    fn memset_guard_enabled() -> bool {
        static F: OnceLock<bool> = OnceLock::new();
        *F.get_or_init(|| {
            std::env::var("RTC_DIAG_MEMSET_GUARD").ok().as_deref().map(str::trim) != Some("0")
        })
    }

    fn throw_full_enabled() -> bool {
        static F: OnceLock<bool> = OnceLock::new();
        *F.get_or_init(|| {
            std::env::var("RTC_DIAG_CPP_THROW_FULL").ok().as_deref().map(str::trim) == Some("1")
        })
    }

    unsafe fn cpp_throw_trace(rec: *mut ExceptionRecord, address: usize) {
        let np = (unsafe { (*rec).num_params } as usize).min(15);
        let info = unsafe { &(*rec).info };
        let param = |i: usize| -> usize { if i < np { info[i] } else { 0 } };
        let (magic, object, throw_info, image_base) = (param(0), param(1), param(2), param(3));
        // J9 light path (prod default): atomics only during C++ dispatch.
        // The full trace below (backtrace capture, module queries, string
        // allocs x1450/run) runs inside exception unwinding on title threads
        // — MEASURED AV in VCRUNTIME exception handling at ~25 s (j8-next1/2,
        // FAULTCTX write-to-null at _CxxFrameHandler region). Full trace
        // remains available via RTC_DIAG_CPP_THROW_FULL=1 for offline runs.
        if !throw_full_enabled() {
            LAST_THROW_PLUS8.store(unsafe { read_u64(object.wrapping_add(8)).unwrap_or(0) }, Ordering::SeqCst);
            THROW_COUNT.fetch_add(1, Ordering::Relaxed);
            return;
        }

        let mut frames: [*mut c_void; 32] = [core::ptr::null_mut(); 32];
        let mut hash: u32 = 0;
        let n = unsafe { RtlCaptureStackBackTrace(0, 32, frames.as_mut_ptr(), &mut hash) } as usize;
        let in_init = frames[..n].iter().any(|f| is_oneshot_init_frame(*f as usize));
        LAST_THROW_PLUS8.store(unsafe { read_u64(object.wrapping_add(8)).unwrap_or(0) }, Ordering::SeqCst);
        LAST_THROW_IN_INIT.store(in_init as u32, Ordering::SeqCst);
        let count = match KEYS.try_lock() {
            Ok(mut g) => g.hit(0xE06D_7363, hash, address).unwrap_or(1),
            Err(_) => 1,
        };
        match super::throw_level(count) {
            Level::Skip => return,
            Level::Repeat => {
                trace_try(&format!("CPPTHROW repeat key={hash:#010x} count={count}"));
                return;
            }
            Level::Full => {}
        }

        trace_try(&format!(
            "CPPTHROW code=0xe06d7363 magic={magic:#x} nparam={np} object={object:#x} throw_info={} \
             image_base={} veh_owner={PROXY_ALIAS} tid={} n={count} IN_INIT={} obj_plus8={:#x}",
            describe_addr(throw_info),
            if image_base == 0 { "0".into() } else { describe_addr(image_base) },
            current_tid(),
            if in_init { "yes" } else { "no" },
            unsafe { read_u64(object.wrapping_add(8)).unwrap_or(0) },
        ));
        if let Some(vtbl) = argument_object_vtbl(object) {
            trace_try(&format!("CPPTHROW object_vtbl={}", describe_addr(vtbl)));
        }

        trace_try(&format!(
            "CPPTHROW object_bytes={}",
            if object == 0 { "0".into() } else { unsafe { dump_hex(object, 0x20) } }
        ));
        trace_try(&format!("CPPTHROW throw_module={}", module_basename(throw_info)));
        trace_try(&unsafe { throw_info_line(throw_info, image_base) });
        let mut mods: Vec<String> = Vec::new();
        for f in frames[..n].iter().take(10) {
            let m = module_basename(*f as usize);
            if !mods.contains(&m) {
                mods.push(m);
            }
        }
        trace_try(&format!("CPPTHROW bt_mods={}", mods.join(",")));
        let bt: Vec<String> = frames[..n].iter().map(|f| describe_addr(*f as usize)).collect();
        trace_try(&format!("CPPTHROW bt[{n}]: {}", bt.join(" <- ")));
    }

    unsafe extern "system" fn handler(info: *mut ExceptionPointers) -> i32 {
        if info.is_null() {
            return 0;
        }
        let rec = unsafe { (*info).record };
        if rec.is_null() {
            return 0;
        }
        let (code, flags, address) = unsafe { ((*rec).code, (*rec).flags, (*rec).address as usize) };
        // J9: title memset-to-null/low-VA guard (narrow). MEASURED: AV write
        // inside VCRUNTIME140 memset (rep stosb) called from the title's
        // buffer-zeroing block (IMG+0x5ebea10) with dst = null global or raw
        // console VA (0x217800, FAULTCTX j8-next/j9-guard runs). Skipping the
        // call is semantically zeroing a nonexistent buffer. Kill-switch:
        // RTC_DIAG_MEMSET_GUARD=0.
        if code == 0xC000_0005 && memset_guard_enabled() {
            let np = unsafe { (*rec).num_params };
            if np >= 2 && unsafe { (*rec).info[0] } == 1 && unsafe { (*rec).info[1] } < 0x1000_0000 {
                let ctx = unsafe { (*info).context } as *mut u8;
                if !ctx.is_null() && module_basename(address).eq_ignore_ascii_case("VCRUNTIME140.dll") {
                    let rsp = unsafe { *((ctx.add(0x98)) as *const usize) };
                    if readable_len(rsp, 8) >= 8 {
                        // [rsp] is not the return address inside memset (saved
                        // regs first) — scan upward for the first title-image
                        // return address (unwind-lite, MEASURED needed).
                        let img = unsafe { GetModuleHandleW(core::ptr::null()) } as usize;
                        let mut found: Option<(usize, usize)> = None;
                        let mut off = 0usize;
                        while off <= 0xF8 {
                            let at = rsp + off;
                            if readable_len(at, 8) < 8 {
                                break;
                            }
                            let v = unsafe { *(at as *const usize) };
                            if v >= img && v < img + 0x2000_0000 {
                                found = Some((off, v));
                                break;
                            }
                            off += 8;
                        }
                        if let Some((off, ret)) = found {
                            let dst = unsafe { *((ctx.add(0x80)) as *const usize) };
                            unsafe {
                                *((ctx.add(0xF8)) as *mut usize) = ret;
                                *((ctx.add(0x98)) as *mut usize) = rsp + off + 8;
                                *((ctx.add(0x78)) as *mut usize) = dst;
                            }
                            MEMSET_GUARD_HITS.fetch_add(1, Ordering::Relaxed);
                            trace_try(&format!(
                                "VEH memset-null guard t_ms={} skipped VCRUNTIME memset(dst={:#x}) call",
                                crate::typed_common::tick_ms(),
                                unsafe { (*rec).info[1] }
                            ));
                            return -1;
                        }
                    }
                }
            }
        }
        // J9g: our DR0 at the marker-checker epilogue (armed in the MARKOBJ dump below).
        if code == 0x8000_0004 && mark_dr_enabled() {
            if let Some(true) = unsafe { mark_dr_step(info) } {
                return -1;
            }
        }
        // J9h: our DR0 at the title HR-check wrapper (RTC_DIAG_HRDR).
        if code == 0x8000_0004 && hrdr_enabled() {
            if unsafe { hrdr_step(info) } {
                return -1;
            }
        }
        // J9h: cold DR0 at the checkpoint queue-create call site (RTC_DIAG_HRDR2).
        if code == 0x8000_0004 && hrdr2_enabled() {
            if unsafe { hrdr2_step(info) } {
                return -1;
            }
        }
        // J9h: cold DR0 on d3d12.dll!D3D12CreateDevice (RTC_DIAG_HRDR3).
        if code == 0x8000_0004 && hrdr3_enabled() {
            if unsafe { hrdr3_step(info) } {
                return -1;
            }
        }
        // J9h: DR0 on D3D12Core CreateCommandQueue impl (RTC_DIAG_HRDR4).
        if code == 0x8000_0004 && hrdr4_enabled() {
            if unsafe { hrdr4_step(info) } {
                return -1;
            }
        }
        // P-0038: a hardware breakpoint of our own DR trace. Claimed only when DR6 shows one of
        // the four local breakpoints, so an unrelated single-step still takes the normal path.
        #[cfg(rtc_module = "gfx_x")]
        if code == 0x8000_0004 {
            let ctx = unsafe { (*info).context } as *mut u8;
            // G2: exact DR0 hit at IMG+0x4fb0e24, before the abort reporter clobbers registers.
            if unsafe { crate::verify_ctx::on_single_step(ctx) } {
                return -1;
            }
        }
        #[cfg(rtc_module = "gfx_x")]
        if code == 0x8000_0003 {
            // B2: name the create-family calls THIS thread made before the wall. P-0061's global
            // ring could not settle same-thread causality; this one is per-thread by construction.
            if let Some(rva) = image_rva(address) {
                // D3: 0x2474606 is the abort/terminate trap named in docs/evidence/d2.
                if matches!(rva, 0x5707b8c | 0xabfe1b | 0x34c0bd | 0x193e00f | 0x14a6390 | 0x2474606) {
                    trace_try(&format!(
                        "PSO THREAD WALL at={} rva={rva:#x} tid={} ring:[{}]",
                        describe_addr(address),
                        current_tid(),
                        crate::devwrap::pso_thread_dump()
                    ));
                    // H1: at the abort the PC device is already lost; name the REAL reason.
                    // One cold vtable query on our cached PC device; no flag, no title call.
                    if rva == 0x2474606 && DEVREASON_LOGGED.fetch_add(1, Ordering::SeqCst) == 0 {
                        let reason = unsafe { crate::devwrap::device_reason_public() };
                        trace_try(&format!(
                            "DEVREMOVED at=IMG+{rva:#x} reason={reason:#x} t_ms={} tid={}",
                            crate::typed_common::tick_ms(),
                            current_tid()
                        ));
                        // J1: one cold dump of the last PC calls on the unperturbed stack.
                        if crate::devwrap::pc_ring_enabled() {
                            trace_try(&format!(
                                "PCRING WALL rva={rva:#x} reason={reason:#x} last:[{}] create:[{}]",
                                crate::devwrap::pc_ring_dump(8192),
                                crate::devwrap::pc_create_ring_dump()
                            ));
                        }
                        if crate::reswrap::enabled() {
                            trace_try(&format!(
                                "RESFR WALL rva={rva:#x} reason={reason:#x} {}",
                                crate::reswrap::fr_dump()
                            ));
                        }
                        if hrdr_enabled() {
                            trace_try(&hrdr_dump());
                        }
                        if hrdr2_enabled() {
                            trace_try(&hrdr2_dump());
                        }
                        if hrdr4_enabled() {
                            trace_try(&hrdr4_dump());
                        }
                        // J5: cold DRED dump at the wall as well (the devwatch
                        // poller may miss fast-abort runs like 0x14a6390).
                        crate::devwrap::dump_dred();
                    }
                    if rva == 0x14a6390 && DRED_WALL_DUMPED.fetch_add(1, Ordering::SeqCst) == 0 {
                        // J6: the 14a6390 endpoint aborts before DEVLOST is ever
                        // observed, so dump the create ledger here too.
                        if crate::devwrap::pc_ring_enabled() {
                            trace_try(&format!(
                                "PCRING WALL rva={rva:#x} create:[{}]",
                                crate::devwrap::pc_create_ring_dump()
                            ));
                        }
                        crate::devwrap::dump_dred();
                    }
                    // E2: cold, read-only dump of the title's deferred-release ring/bucket and
                    // the slot-12 result in rdi. Never calls slot 12 and never writes memory.
                    if rva == 0x2474606 && crate::devwrap::drain_ctx_enabled() {
                        let ctx = unsafe { (*info).context } as *const u8;
                        let rdi = if ctx.is_null() {
                            0
                        } else {
                            (unsafe { core::ptr::read_unaligned(ctx.add(0xB0) as *const u64) }) as usize
                        };
                        unsafe {
                            crate::devwrap::dump_drain_ctx(address.wrapping_sub(rva), current_tid(), rdi);
                        }
                    }
                }
            }
            // J9f: once-per-process cold dump of the marker-check object at the first
            // 0x131a2ad hit (all modules, next to the skip below): why the checker
            // returned false, and whether the +0x30 node list the success tail walks
            // is sane.
            if image_rva(address) == Some(0x131a2ad) && MARK_DUMPED.fetch_add(1, Ordering::SeqCst) == 0 {
                let ctx = unsafe { (*info).context } as *const u8;
                let reg = |off: usize| -> usize {
                    if ctx.is_null() {
                        0
                    } else {
                        (unsafe { core::ptr::read_unaligned(ctx.add(off) as *const u64) }) as usize
                    }
                };
                let obj = reg(0xA8);
                let mut s = format!("MARKOBJ t_ms={} obj={obj:#x}", crate::typed_common::tick_ms());
                if obj != 0 && readable_len(obj, 0x48) >= 0x48 {
                    let u16at = |o: usize| unsafe { core::ptr::read_unaligned((obj + o) as *const u16) };
                    let u32at = |o: usize| unsafe { core::ptr::read_unaligned((obj + o) as *const u32) };
                    let u64at = |o: usize| unsafe { core::ptr::read_unaligned((obj + o) as *const u64) };
                    s += &format!(
                        " dw08={:#x} w0c={:#x} w0e={:#x} w10={:#x} w12={:#x} b44={:#x} q18={:#x} q20={:#x} q30={:#x}",
                        u32at(8),
                        u16at(0xc),
                        u16at(0xe),
                        u16at(0x10),
                        u16at(0x12),
                        unsafe { *((obj + 0x44) as *const u8) },
                        u64at(0x18),
                        u64at(0x20),
                        u64at(0x30)
                    );
                    let mut node = u64at(0x30) as usize;
                    for i in 0..6 {
                        if node == 0 || readable_len(node, 0x18) < 0x18 {
                            break;
                        }
                        let v = unsafe { core::ptr::read_unaligned(node as *const u64) };
                        let b10 = unsafe { *((node + 0x10) as *const u8) };
                        s += &format!(" node{i}={node:#x} v={v:#x} b10={b10:#x}");
                        if v & 7 == 2 {
                            break;
                        }
                        node = (v & !7) as usize;
                    }
                }
                let aux = reg(0xA0).wrapping_sub(0x80);
                if aux != 0 && readable_len(aux, 0x28) >= 0x28 {
                    let at = |o: usize| unsafe { core::ptr::read_unaligned((aux + o) as *const u64) };
                    s += &format!(
                        " aux={aux:#x} a00={:#x} a10={:#x} a18={:#x} a20={:#x}",
                        at(0),
                        at(0x10),
                        at(0x18),
                        at(0x20)
                    );
                }
                trace_try(&s);
                // J9g: arm DR0 on this (marker) thread at the checker-A epilogue call
                // site; mark_dr_step dumps object/vtable, then the HRESULT there.
                if mark_dr_enabled() && MARK_DR_STATE.load(Ordering::SeqCst) == 0 {
                    let ctxm = ctx as *mut u8;
                    if !ctxm.is_null() {
                        if let Some(base) = img_base() {
                            let dr7 = unsafe { core::ptr::read_unaligned(ctxm.add(0x70) as *const u64) };
                            let dr7 = (dr7 & !0xF0003u64) | 0x1;
                            unsafe {
                                core::ptr::write_unaligned(ctxm.add(0x48) as *mut u64, (base + 0x193e2d4) as u64);
                                core::ptr::write_unaligned(ctxm.add(0x70) as *mut u64, dr7);
                            }
                            MARK_DR_STATE.store(1, Ordering::SeqCst);
                        }
                    }
                }
            }
            if rq5_policy().break_ctx {
                unsafe { break_ctx(info, address) };
            }
            if let Some((rip, flag)) = unsafe { skip_console_assert(info, address) } {
                trace_try(&format!(
                    "VEH skip console assert t_ms={} at={} -> rip={} (flags: {flag}=1)",
                    crate::typed_common::tick_ms(),
                    describe_addr(address),
                    describe_addr(rip)
                ));
                return -1;
            }
        }

        // J9h DIAG: HRDR ring dump at the watchdog trap too (title may stall
        // into the watchdog instead of flipping — hrdrB).
        #[cfg(rtc_module = "gfx_x")]
        if image_rva(address) == Some(0x2215c35) && hrdr_enabled() {
            static HRDR_WD_DUMPED: AtomicU32 = AtomicU32::new(0);
            if HRDR_WD_DUMPED.fetch_add(1, Ordering::SeqCst) == 0 {
                trace_try(&hrdr_dump());
            }
        }
        #[cfg(rtc_module = "gfx_x")]
        if image_rva(address) == Some(0x2215c35) && hrdr2_enabled() {
            static HRDR2_WD_DUMPED: AtomicU32 = AtomicU32::new(0);
            if HRDR2_WD_DUMPED.fetch_add(1, Ordering::SeqCst) == 0 {
                trace_try(&hrdr2_dump());
            }
        }

        // J9h DIAG: scatter ring lives in this dll (alloc_shim); dump it once
        // at the abort trap so the silent window before the flip is visible.
        #[cfg(rtc_module = "alloc_shim")]
        if image_rva(address) == Some(0x2474606) && crate::phys_map::ring_enabled() {
            static PHYS_DUMPED: std::sync::atomic::AtomicBool = std::sync::atomic::AtomicBool::new(false);
            if !PHYS_DUMPED.swap(true, Ordering::SeqCst) {
                trace_try(&crate::phys_map::ring_dump());
            }
        }

        if code == 0xE06D_7363 {
            if rq5_policy().cpp_throw {
                unsafe { cpp_throw_trace(rec, address) };
            }
            return 0;
        }

        if matches!(code, 0x406D_1388 | 0x4001_0006 | 0x4001_000A) {
            return 0;
        }

        let mut frames: [*mut c_void; 32] = [core::ptr::null_mut(); 32];
        let mut hash: u32 = 0;
        let n = unsafe { RtlCaptureStackBackTrace(0, 32, frames.as_mut_ptr(), &mut hash) } as usize;

        let hit = match KEYS.try_lock() {
            Ok(mut g) => g.hit(code, hash, address),
            Err(_) => Some(1),
        };
        let count = match hit {
            Some(c) => c,
            None => {
                if FULL_TABLE_LOGGED.fetch_add(1, Ordering::Relaxed) >= 16 {
                    return 0;
                }
                1
            }
        };

        match level_for(code, count) {
            Level::Skip => return 0,
            Level::Repeat => {
                trace_try(&format!("VEH repeat code={code:#010x} key={hash:#010x} count={count}"));
                return 0;
            }
            Level::Full => {}
        }

        trace_try(&format!(
            "VEH t_ms={} code={code:#010x} flags={flags:#x} at={} last_typed_call={} veh_owner={PROXY_ALIAS} tid={} class={} \
             flag_names=[{}] key={hash:#010x} n={count}",
            crate::typed_common::tick_ms(),
            describe_addr(address),
            last_call_name(),
            current_tid(),
            exception_class(code),
            exception_flag_names(flags),
        ));
        let bt: Vec<String> = frames[..n].iter().map(|f| describe_addr(*f as usize)).collect();
        trace_try(&format!("VEH bt[{n}]: {}", bt.join(" <- ")));

        if is_fatalish(code) {
            unsafe { fatal_extras(info, rec, code, address) };
        }
        0
    }

    unsafe extern "system" fn uef(info: *mut ExceptionPointers) -> i32 {
        if !info.is_null() {
            let rec = unsafe { (*info).record };
            if !rec.is_null() {
                let (code, flags, address) = unsafe { ((*rec).code, (*rec).flags, (*rec).address as usize) };
                trace_try(&format!(
                    "UEF reached t_ms={} (no frame handler handled it) code={code:#010x} flags={flags:#x} at={} \
                     last_typed_call={} veh_owner={PROXY_ALIAS} tid={}",
                    crate::typed_common::tick_ms(),
                    describe_addr(address),
                    last_call_name(),
                    current_tid()
                ));
            }
        }
        let p = PREV_UEF.load(Ordering::SeqCst);
        if p != 0 {
            let f: Filter = unsafe { core::mem::transmute::<usize, Filter>(p) };
            return unsafe { f(info) };
        }
        0
    }

    pub fn install() {
        let mut m: *mut c_void = core::ptr::null_mut();
        if unsafe { GetModuleHandleExW(FROM_ADDR_NOREF, install as *const () as *const c_void, &mut m) } != 0 {
            OWN_BASE.store(m as usize, Ordering::Relaxed);
        }
        let ntdll = wide("ntdll.dll");
        let kbase = wide("kernelbase.dll");
        let k32 = wide("kernel32.dll");
        NTDLL_BASE.store(unsafe { GetModuleHandleW(ntdll.as_ptr()) } as usize, Ordering::Relaxed);
        KERNELBASE_BASE.store(unsafe { GetModuleHandleW(kbase.as_ptr()) } as usize, Ordering::Relaxed);
        KERNEL32_BASE.store(unsafe { GetModuleHandleW(k32.as_ptr()) } as usize, Ordering::Relaxed);

        let h = unsafe { AddVectoredExceptionHandler(1, handler) };
        trace(&format!("VEH installed ok={} owner={PROXY_ALIAS}", !h.is_null()));

        if rq5_policy().veh_uef {
            let prev = unsafe { SetUnhandledExceptionFilter(Some(uef)) };
            PREV_UEF.store(prev.map(|f| f as usize).unwrap_or(0), Ordering::SeqCst);

            trace(&format!("UEF observer installed prev_present={}", prev.is_some()));
        }
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn flags_0x80_is_software_originate() {

        assert_eq!(exception_flag_names(0x80), "SOFTWARE_ORIGINATE");
        assert_eq!(exception_flag_names(0), "-");
        assert_eq!(exception_flag_names(0x81), "NONCONTINUABLE|SOFTWARE_ORIGINATE");
        assert!(exception_flag_names(0x100).contains("UNKNOWN_BITS=0x100"));
    }

    #[test]
    fn classes_for_measured_codes() {
        assert!(exception_class(0x8000_0003).starts_with("BREAKPOINT"));
        assert!(exception_class(0xE000_0001).starts_with("APP-DEFINED"));
        assert_eq!(exception_class(0xE06D_7363), "MSVC_CPP_THROW");
        assert!(is_fatalish(0x8000_0003));
        assert!(is_fatalish(0xC000_0005));
        assert!(!is_fatalish(0xE000_0001));
    }

    #[test]
    fn key_table_dedups_by_code_and_stack() {
        let mut t = KeyTable::new();
        assert_eq!(t.hit(0xE000_0001, 1, 0x10), Some(1));
        assert_eq!(t.hit(0xE000_0001, 1, 0x10), Some(2));
        assert_eq!(t.hit(0xE000_0001, 2, 0x10), Some(1));
        assert_eq!(t.hit(0x8000_0003, 1, 0x20), Some(1));
        assert_eq!(t.entries.len(), 3);
        assert!(t.summary(8).contains("distinct=3"));
    }

    #[test]
    fn key_table_full_is_reported_not_silent() {
        let mut t = KeyTable::new();
        for i in 0..MAX_KEYS as u32 {
            assert!(t.hit(0xE000_0001, i, 0).is_some());
        }
        assert_eq!(t.hit(0xE000_0001, 99_999, 0), None);
        assert_eq!(t.dropped, 1);
    }

    #[test]
    fn noisy_code_cannot_starve_the_breakpoint() {

        let mut t = KeyTable::new();
        for _ in 0..10_000 {
            t.hit(0xE000_0001, 7, 0x10);
        }
        let c = t.hit(0x8000_0003, 7, 0x20).unwrap();
        assert_eq!(level_for(0x8000_0003, c), Level::Full);
    }

    #[test]
    fn levels() {
        assert_eq!(level_for(0xE000_0001, 1), Level::Full);
        assert_eq!(level_for(0xE000_0001, 2), Level::Full);
        assert_eq!(level_for(0xE000_0001, 3), Level::Skip);
        assert_eq!(level_for(0xE000_0001, 10), Level::Repeat);
        assert_eq!(level_for(0xE000_0001, 100), Level::Repeat);
        assert_eq!(level_for(0x8000_0003, 8), Level::Full);
        assert_eq!(level_for(0x8000_0003, 9), Level::Skip);
    }

    #[test]
    fn throw_budget_shows_the_first_eight_then_powers_of_ten() {
        for c in 1..=8 {
            assert_eq!(throw_level(c), Level::Full, "count={c}");
        }
        assert_eq!(throw_level(9), Level::Skip);
        assert_eq!(throw_level(10), Level::Repeat);
        assert_eq!(throw_level(11), Level::Skip);
        assert_eq!(throw_level(100), Level::Repeat);
    }

    #[test]
    fn alloc_class_reads_the_measured_byte() {

        assert_eq!(alloc_class(0x21), (0, 1, 3));
        assert_eq!(alloc_class(0x27), (0, 3, 1));
        assert_eq!(alloc_class(0x0c), (1, 0, 3));
    }
}
