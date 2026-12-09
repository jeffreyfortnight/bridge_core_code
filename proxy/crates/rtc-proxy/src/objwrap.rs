
#![allow(non_snake_case, dead_code, unsafe_op_in_unsafe_fn)]

use core::ffi::c_void;
use core::mem::{offset_of, size_of};
use core::ptr::null_mut;
use std::cell::Cell;
use std::sync::{Mutex, Once, OnceLock};
use std::sync::atomic::{AtomicU32, AtomicU64, AtomicUsize, Ordering::Relaxed};

const MAX_SLOTS: usize = 160;
const S_OK: i32 = 0;
const E_NOTIMPL: i32 = 0x8000_4001u32 as i32;
const E_NOINTERFACE: i32 = 0x8000_4002u32 as i32;
const E_POINTER: i32 = 0x8000_4003u32 as i32;

const LIST_SYNC_TOP: usize = 0x418 / 8;
const LIST_SYNC_BOTTOM: usize = 0x420 / 8;

const LIST_RESET_X: usize = 0x458 / 8;

const MAGIC_BASE: u64 = 0x5254_4F42_4A57_0000;
const MAGIC_KIND_MASK: u64 = 0xFF;

#[derive(Clone, Copy, PartialEq, Eq, Debug)]
pub enum Kind {
    List = 0,
    Queue = 1,
    Fence = 2,
    Allocator = 3,
}

impl Kind {
    fn idx(self) -> usize {
        self as usize
    }
    fn name(self) -> &'static str {
        match self {
            Kind::List => "LIST",
            Kind::Queue => "QUEUE",
            Kind::Fence => "FENCE",
            Kind::Allocator => "ALLOCATOR",
        }
    }
}

const HEADER_PC_SLOTS: [usize; 4] = [28, 19, 11, 9];

static LIST_PC_MAP: [i16; MAX_SLOTS] = [
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15,
    16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 52, 53, 54, 55,
    28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43,
    44, 45, 46, 47, 48, 49, 50, 51, 56, 57, 58, -1, -1, 59, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, 60, 61, 62, 63, 64,
    65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, -1, -1, 77, 78,
    -1, 79, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
];

#[repr(C)]
#[derive(Clone, Copy, PartialEq, Eq, Debug)]
pub struct Guid {
    pub d1: u32,
    pub d2: u16,
    pub d3: u16,
    pub d4: [u8; 8],
}

const IID_UNKNOWN: Guid = Guid { d1: 0, d2: 0, d3: 0, d4: [0xC0, 0, 0, 0, 0, 0, 0, 0x46] };
pub const IID_PC_LIST: Guid = Guid {
    d1: 0x5b16_0d0f, d2: 0xac1b, d3: 0x4185, d4: [0x8b, 0xa8, 0xb3, 0xae, 0x42, 0xa5, 0xa4, 0x55],
};
pub const IID_PC_LIST7: Guid = Guid {
    d1: 0xdd17_1223, d2: 0x8b61, d3: 0x4769, d4: [0x90, 0xe3, 0x16, 0x0c, 0xcd, 0xe4, 0xe2, 0xc1],
};
pub const IID_PC_LIST6: Guid = Guid {
    d1: 0xc382_7890, d2: 0xe548, d3: 0x4cfa, d4: [0x96, 0xcf, 0x56, 0x89, 0xa9, 0x37, 0x0f, 0x80],
};
pub const IID_PC_LIST5: Guid = Guid {
    d1: 0x5505_0859, d2: 0x4024, d3: 0x474c, d4: [0x87, 0xf5, 0x64, 0x72, 0xea, 0xee, 0x44, 0xea],
};
pub const IID_PC_LIST4: Guid = Guid {
    d1: 0x8754_318e, d2: 0xd3a9, d3: 0x4541, d4: [0x98, 0xcf, 0x64, 0x5b, 0x50, 0xdc, 0x48, 0x74],
};
pub const IID_PC_LIST3: Guid = Guid {
    d1: 0x6fda_83a7, d2: 0xb84c, d3: 0x4e38, d4: [0x9a, 0xc8, 0xc7, 0xbd, 0x22, 0x01, 0x6b, 0x3d],
};
pub const IID_PC_LIST2: Guid = Guid {
    d1: 0x38c3_e585, d2: 0xff17, d3: 0x412c, d4: [0x91, 0x50, 0x4f, 0xc6, 0xf9, 0xd7, 0x2a, 0x28],
};
pub const IID_PC_LIST1: Guid = Guid {
    d1: 0x5531_03fb, d2: 0x1fe7, d3: 0x4557, d4: [0xbb, 0x38, 0x94, 0x6d, 0x7d, 0x0e, 0x7c, 0xa7],
};
pub const IID_PC_QUEUE: Guid = Guid {
    d1: 0x0ec8_70a6, d2: 0x5d7e, d3: 0x4c22, d4: [0x8c, 0xfc, 0x5b, 0xaa, 0xe0, 0x76, 0x16, 0xed],
};
pub const IID_PC_FENCE: Guid = Guid {
    d1: 0x0a75_3dcf, d2: 0xc4d8, d3: 0x4b91, d4: [0xad, 0xf6, 0xbe, 0x5a, 0x60, 0xd9, 0x5a, 0x76],
};
pub const IID_PC_ALLOCATOR: Guid = Guid {
    d1: 0x6102_dee4, d2: 0xaf59, d3: 0x4b09, d4: [0xb9, 0x99, 0xb4, 0x4d, 0x73, 0xf0, 0x9b, 0x24],
};
pub const IID_PC_DEVICE: Guid = Guid {
    d1: 0x1898_19f1, d2: 0x1db6, d3: 0x4b57, d4: [0xbe, 0x54, 0x18, 0x21, 0x33, 0x9b, 0x85, 0xf7],
};

pub static LIST_IIDS: [Guid; 8] = [
    IID_PC_LIST7, IID_PC_LIST6, IID_PC_LIST5, IID_PC_LIST4,
    IID_PC_LIST3, IID_PC_LIST2, IID_PC_LIST1, IID_PC_LIST,
];

fn accepted_guids(kind: Kind) -> &'static [Guid] {
    match kind {
        Kind::List => &LIST_IIDS,
        Kind::Queue => &[IID_PC_QUEUE],
        Kind::Fence => &[IID_PC_FENCE],
        Kind::Allocator => &[IID_PC_ALLOCATOR],
    }
}

#[link(name = "kernel32")]
unsafe extern "system" {
    fn VirtualQuery(addr: *const c_void, buf: *mut MemoryBasicInformation, len: usize) -> usize;
    fn OutputDebugStringA(s: *const u8);
    fn CreateEventW(a: *const c_void, b: i32, c: i32, n: *const u16) -> *mut c_void;
    fn WaitForSingleObject(h: *mut c_void, ms: u32) -> u32;
    fn CloseHandle(h: *mut c_void) -> i32;
}

#[repr(C)]
struct MemoryBasicInformation {
    base_address: *mut c_void,
    allocation_base: *mut c_void,
    allocation_protect: u32,
    _pad0: u32,
    region_size: usize,
    state: u32,
    protect: u32,
    ty: u32,
    _pad1: u32,
}
const _: () = assert!(size_of::<MemoryBasicInformation>() == 48);

const MEM_COMMIT: u32 = 0x1000;
const PAGE_NOACCESS: u32 = 0x01;
const PAGE_GUARD: u32 = 0x100;
const PAGE_EXECUTE: u32 = 0x10;
const PAGE_EXECUTE_READ: u32 = 0x20;
const PAGE_EXECUTE_READWRITE: u32 = 0x40;
const PAGE_EXECUTE_WRITECOPY: u32 = 0x80;

fn readable(addr: usize, len: usize) -> bool {
    if addr == 0 || len == 0 {
        return false;
    }
    let end = match addr.checked_add(len) {
        Some(e) => e,
        None => return false,
    };
    let mut mbi: MemoryBasicInformation = unsafe { core::mem::zeroed() };
    let got = unsafe { VirtualQuery(addr as *const c_void, &mut mbi, size_of::<MemoryBasicInformation>()) };
    got == size_of::<MemoryBasicInformation>()
        && mbi.state == MEM_COMMIT
        && mbi.protect & (PAGE_NOACCESS | PAGE_GUARD) == 0
        && end <= (mbi.base_address as usize).saturating_add(mbi.region_size)
}

unsafe fn is_executable(p: usize) -> bool {
    if p == 0 {
        return false;
    }
    let mut mbi: MemoryBasicInformation = core::mem::zeroed();
    let got = unsafe { VirtualQuery(p as *const c_void, &mut mbi, size_of::<MemoryBasicInformation>()) };
    if got == 0 || mbi.state != MEM_COMMIT {
        return false;
    }
    matches!(
        mbi.protect,
        PAGE_EXECUTE | PAGE_EXECUTE_READ | PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY
    )
}

pub unsafe fn measure_exec_vtable(real: *mut c_void) -> Option<usize> {
    if real.is_null() {
        return None;
    }
    let vt = *(real as *const *const usize);
    if vt.is_null() || !readable(vt as usize, MAX_SLOTS * 8) {
        return None;
    }
    let mut n = 0;
    for i in 0..MAX_SLOTS {
        let p = unsafe { *vt.add(i) };
        if !unsafe { is_executable(p) } {
            break;
        }
        n = i + 1;
    }
    (n >= 3).then_some(n)
}

static LOGGER: AtomicUsize = AtomicUsize::new(0);

pub fn set_logger(f: fn(&str)) {
    LOGGER.store(f as usize, Relaxed);
}

fn emit(s: &str) {
    let h = LOGGER.load(Relaxed);
    if h != 0 {
        let f: fn(&str) = unsafe { core::mem::transmute(h) };
        f(s);
    }
    let mut b = String::with_capacity(s.len() + 16);
    b.push_str("[objwrap] ");
    b.push_str(s);
    b.push('\n');
    b.push('\0');
    unsafe { OutputDebugStringA(b.as_ptr()) };
}

macro_rules! olog {
    ($($a:tt)*) => { emit(&format!($($a)*)) };
}

fn fmt_guid(g: &Guid) -> String {
    format!(
        "{:08x}-{:04x}-{:04x}-{:02x}{:02x}-{:02x}{:02x}{:02x}{:02x}{:02x}{:02x}",
        g.d1, g.d2, g.d3, g.d4[0], g.d4[1], g.d4[2], g.d4[3], g.d4[4], g.d4[5], g.d4[6], g.d4[7]
    )
}

fn list_trace() -> bool {
    static ON: std::sync::OnceLock<bool> = std::sync::OnceLock::new();
    *ON.get_or_init(|| std::env::var("RTC_DEV_LIST_TRACE").map(|v| v.trim() == "1").unwrap_or(false))
}

/// P-0059: console-shaped command list (`d3d12_xs.h`), default OFF. OFF keeps the old
/// 0x38-byte ObjWrap, which reproduces the `IMG+0x56b69` wall.
pub fn cmdlist_layout() -> bool {
    static ON: std::sync::OnceLock<bool> = std::sync::OnceLock::new();
    *ON.get_or_init(|| std::env::var("RTC_DEV_CMDLIST_LAYOUT").map(|v| v.trim() == "1").unwrap_or(false))
}


extern "system" fn log_call(slot: u32, a0: usize, a1: usize, a2: usize, a3: usize, kind: u32) {
    // J1: same DIAG ring as the device path, with the object kind encoded in the slot word.
    crate::devwrap::pc_ring_note(crate::devwrap::pc_ring_obj_slot(kind, slot), a0, a1, a2, a3);
    if let Some(k) = decode_kind(kind) {
        olog!(
            "OBJ {} slot={:#x} off={:#x} rcx={:#x} rdx={:#x} r8={:#x} r9={:#x}",
            k.name(), slot, slot as usize * 8, a0, a1, a2, a3
        );

        if k == Kind::List && list_trace() {
            crate::devwrap::diag_line(&format!(
                "list slot={:#x} off={:#x} rcx={a0:#x} rdx={a1:#x} r8={a2:#x} r9={a3:#x} ret={:#x}",
                slot,
                slot as usize * 8,
                LAST_RET.load(Relaxed)
            ));
        }
    }
}

unsafe extern "system" fn list_reset_x(
    this: *mut c_void,
    allocator: *mut c_void,
    initial: *mut c_void,
    flags: u32,
) -> i32 {
    if this.is_null() {
        return E_POINTER;
    }
    let wp = unsafe { book(this) };
    if wp.is_null() {
        return E_POINTER;
    }
    let w = unsafe { &*wp };
    if w.magic & !MAGIC_KIND_MASK != MAGIC_BASE || w.real.is_null() {
        return E_POINTER;
    }
    if flags != 0 {
        crate::devwrap::diag_line(&format!(
            "list ResetX flags={flags:#x} -> E_NOTIMPL (console-only reset flags)"
        ));
        return E_NOTIMPL;
    }
    let real_alloc = {

        let stored = aux(this);
        if stored != 0 { stored as *mut c_void } else { unwrap(allocator) }
    };
    let real_initial = unwrap(initial);
    let vt = *(w.real as *const *const usize);
    let reset: unsafe extern "system" fn(*mut c_void, *mut c_void, *mut c_void) -> i32 =
        core::mem::transmute(*vt.add(10));
    let hr = reset(w.real, real_alloc, real_initial);
    crate::devwrap::diag_line(&format!(
        "list ResetX allocator={allocator:p}->{real_alloc:p} initial={initial:p}->{real_initial:p} \
         flags={flags} -> hr={:#x}",
        hr as u32
    ));
    hr
}

extern "system" fn log_high(slot: u32, kind: u32, regs: *const usize, ret: usize) -> i32 {
    let Some(k) = decode_kind(kind) else { return E_NOTIMPL };
    let s = slot as usize;
    let r = unsafe { core::slice::from_raw_parts(regs, 4) };

    if k == Kind::Allocator && s == 0x9 {
        crate::devwrap::diag_line(&format!(
            "0x9 ALLOCATOR this={:#x} a1={:#x} a2={:#x} a3={:#x}",
            r[0], r[1], r[2], r[3]
        ));
    }

    if k == Kind::List && (s == 0x47 || s == 0x48) {
        crate::devwrap::diag_line(&format!(
            "0x{:x} BOP this={:#x} dst={:#x} value={:#x} flush={:#x} ret={:#x}",
            s, r[0], r[1], r[2], r[3], ret
        ));
    }
    if k == Kind::List && (s == LIST_SYNC_TOP || s == LIST_SYNC_BOTTOM) {
        olog!("OBJ {} slot={:#x} off={:#x} console sync marker -> S_OK (no-op)", k.name(), s, s * 8);
        S_OK
    } else {
        olog!("OBJ {} slot={:#x} off={:#x} past measured PC vtable -> E_NOTIMPL", k.name(), s, s * 8);
        // D3: a console-only queue method (e.g. 0x23 ExecuteCommandLists2X) must be visible in
        // the wall thread's ring, not only in the text log.
        if k == Kind::Queue {
            crate::devwrap::pso_thread::note(s, E_NOTIMPL, 0);
        }
        crate::devwrap::diag_line(&format!(
            "high_slot {} slot={:#x} off={:#x} -> E_NOTIMPL",
            k.name(),
            s,
            s * 8
        ));
        E_NOTIMPL
    }
}

fn decode_kind(v: u32) -> Option<Kind> {
    match v {
        0 => Some(Kind::List),
        1 => Some(Kind::Queue),
        2 => Some(Kind::Fence),
        3 => Some(Kind::Allocator),
        _ => None,
    }
}

unsafe extern "system" fn list_set_descriptor_heaps(
    this: *mut c_void,
    num: u32,
    heaps: *const *mut c_void,
) {
    if this.is_null() {
        return;
    }
    let wp = unsafe { book(this) };
    if wp.is_null() {
        return;
    }
    let w = unsafe { &*wp };
    if w.magic & !MAGIC_KIND_MASK != MAGIC_BASE || w.real.is_null() {
        return;
    }
    let vt = *(w.real as *const *const usize);
    let set: unsafe extern "system" fn(*mut c_void, u32, *const *mut c_void) =
        core::mem::transmute(*vt.add(28));
    if num == 0 {
        set(w.real, 0, null_mut());
        return;
    }
    const MAX_HEAPS: usize = 16;
    if heaps.is_null() || !readable(heaps as usize, num as usize * 8) || num as usize > MAX_HEAPS {
        crate::devwrap::diag_line(&format!(
            "list SetDescriptorHeaps num={num} heaps={:p} -> skipped (void, honest; max {MAX_HEAPS})",
            heaps
        ));
        return;
    }
    let mut real_heaps: [*mut c_void; MAX_HEAPS] = [null_mut(); MAX_HEAPS];
    let mut unwrapped = 0u32;
    for i in 0..num as usize {
        let h = *heaps.add(i);
        real_heaps[i] = crate::heapwrap::unwrap(h);
        if !real_heaps[i].eq(&h) {
            unwrapped += 1;
        }
    }
    set(w.real, num, real_heaps.as_ptr());
    crate::devwrap::diag_line(&format!(
        "list SetDescriptorHeaps num={num} unwrapped={unwrapped} -> PC28"
    ));
}

unsafe extern "system" fn list_execute_bundle(this: *mut c_void, bundle: *mut c_void) {
    if this.is_null() {
        return;
    }
    let wp = unsafe { book(this) };
    if wp.is_null() {
        return;
    }
    let w = unsafe { &*wp };
    if w.magic & !MAGIC_KIND_MASK != MAGIC_BASE || w.real.is_null() {
        return;
    }
    let real_bundle = unwrap(bundle);
    let vt = *(w.real as *const *const usize);
    let exec: unsafe extern "system" fn(*mut c_void, *mut c_void) =
        core::mem::transmute(*vt.add(27));
    exec(w.real, real_bundle);
    crate::devwrap::diag_line(&format!(
        "list ExecuteBundle bundle={:p}->{:p} -> PC27",
        bundle, real_bundle
    ));
}

static PENDING_BOP: Mutex<Vec<(usize, u64, bool)>> = Mutex::new(Vec::new());
static LAST_BOP_RET: AtomicUsize = AtomicUsize::new(0);

#[unsafe(naked)]
unsafe extern "system" fn bop32_entry() {
    core::arch::naked_asm!(
        "mov rax, [rsp]",
        "mov [rip + {r}], rax",
        "jmp {f}",
        r = sym LAST_BOP_RET,
        f = sym list_write32_bop,
    );
}
#[unsafe(naked)]
unsafe extern "system" fn bop64_entry() {
    core::arch::naked_asm!(
        "mov rax, [rsp]",
        "mov [rip + {r}], rax",
        "jmp {f}",
        r = sym LAST_BOP_RET,
        f = sym list_write64_bop,
    );
}

/// S5: deferred BOP writes drain only in the slot-0x0a submit path, which the
/// title does not use today (it submits via 0x23) — unbounded growth was a pure
/// leak. Cap + count drops; revisit the flush path at P1b/E2.
const BOP_CAP: usize = 4096;
static BOP_DROPPED: AtomicUsize = AtomicUsize::new(0);

fn bop_push(ent: (usize, u64, bool)) {
    let mut g = PENDING_BOP.lock().unwrap_or_else(|e| e.into_inner());
    if g.len() >= BOP_CAP {
        drop(g);
        if BOP_DROPPED.fetch_add(1, Relaxed) == 0 {
            crate::devwrap::diag_line(
                "list BOP pending cap reached; dropping further deferred writes (drain is the 0x0a submit path)",
            );
        }
        return;
    }
    g.push(ent);
}

unsafe extern "system" fn list_write32_bop(_this: *mut c_void, dst: u64, value: u32, flush: u32) -> i32 {
    if flush != 0 {
        crate::devwrap::diag_line(&format!("list Write32BOP flush={flush:#x} -> E_NOTIMPL (unmeasured)"));
        return E_NOTIMPL;
    }
    let init = if crate::devwrap::writable(dst as usize, 8) { unsafe { *(dst as *const u64) } } else { 0 };
    bop_push((dst as usize, value as u64, false));
    crate::devwrap::diag_line(&format!(
        "list Write32BOP dst={dst:#x} v={value:#x} init={init:#x} -> deferred S_OK ret={:#x}",
        LAST_BOP_RET.load(Relaxed)));
    S_OK
}

unsafe extern "system" fn list_write64_bop(_this: *mut c_void, dst: u64, value: u64, flush: u32) -> i32 {
    if flush != 0 {
        crate::devwrap::diag_line(&format!("list Write64BOP flush={flush:#x} -> E_NOTIMPL (unmeasured)"));
        return E_NOTIMPL;
    }
    let init = if crate::devwrap::writable(dst as usize, 8) { unsafe { *(dst as *const u64) } } else { 0 };
    bop_push((dst as usize, value, true));
    crate::devwrap::diag_line(&format!(
        "list Write64BOP dst={dst:#x} v={value:#x} init={init:#x} -> deferred S_OK ret={:#x}",
        LAST_BOP_RET.load(Relaxed)));
    S_OK
}

unsafe extern "system" fn queue_timestamp_frequency(this: *mut c_void, out: *mut u64) -> i32 {
    if this.is_null() || out.is_null() {
        return E_POINTER;
    }
    let wp = unsafe { book(this) };
    if wp.is_null() {
        return E_POINTER;
    }
    let w = unsafe { &*wp };
    if w.magic & !MAGIC_KIND_MASK != MAGIC_BASE || w.real.is_null() {
        return E_POINTER;
    }
    let vt = *(w.real as *const *const usize);
    let f: unsafe extern "system" fn(*mut c_void, *mut u64) -> i32 =
        core::mem::transmute(*vt.add(16));
    let mut value = 0u64;
    let hr = f(w.real, &mut value);
    if hr >= 0 {
        unsafe { *out = value };
    }
    crate::devwrap::diag_line(&format!(
        "queue slot=0x12 GetTimestampFrequency hr={:#x} value={value:#x} (PC slot 16)",
        hr as u32
    ));
    crate::devwrap::pso_thread::note(0x12, hr, value);
    hr
}

unsafe extern "system" fn queue_signal(this: *mut c_void, fence: *mut c_void, value: u64) -> i32 {
    unsafe { queue_signal_at(this, fence, value, 0x10) }
}

/// Console SignalX (slot 0x19, extra FlushFlags arg) and Signal2X (slot 0x22,
/// extra bottom/top-of-pipe sync params) — GDKX `d3d12_xs.h` queue function
/// table. The first three arguments match plain Signal; the X-only parameters
/// have no PC form and are ignored (extra x64 args are harmless). Plain PC
/// Signal is the honest translation, as in the reference's execute_x.
unsafe extern "system" fn queue_signal_x(this: *mut c_void, fence: *mut c_void, value: u64) -> i32 {
    unsafe { queue_signal_at(this, fence, value, 0x19) }
}

unsafe extern "system" fn queue_signal2_x(this: *mut c_void, fence: *mut c_void, value: u64) -> i32 {
    unsafe { queue_signal_at(this, fence, value, 0x22) }
}

fn signofwd_on() -> bool {
    static F: OnceLock<bool> = OnceLock::new();
    *F.get_or_init(|| std::env::var("RTC_DIAG_SIG_NOFWD").map(|v| v == "1").unwrap_or(false))
}

fn sig_clamp_on() -> bool {
    static F: OnceLock<bool> = OnceLock::new();
    *F.get_or_init(|| std::env::var("RTC_DEV_SIG_CLAMP").map(|v| v == "1").unwrap_or(false))
}

/// J9h A/B (RTC_DEV_SIG_CLAMP=1): forward max(title value, fence mirror) so the
/// PC fence never sees a regressed Signal value (title-side mirror already
/// clamps reads; PC-side forwarding was raw).
unsafe fn sig_clamped_value(fence: *mut c_void, value: u64) -> u64 {
    if !sig_clamp_on() {
        return value;
    }
    let wp = unsafe { book(fence) };
    if wp.is_null() {
        return value;
    }
    let w = unsafe { &*wp };
    if w.aux == 0 {
        return value;
    }
    let m = unsafe { (*(w.aux as *const AtomicU64)).load(std::sync::atomic::Ordering::Relaxed) };
    value.max(m)
}

unsafe fn queue_signal_at(this: *mut c_void, fence: *mut c_void, value: u64, slot: usize) -> i32 {
    let value = unsafe { sig_clamped_value(fence, value) };
    if signofwd_on() {
        crate::devwrap::gpu_ring::note_signal(value);
        return 0;
    }
    if this.is_null() {
        return E_POINTER;
    }
    let wp = unsafe { book(this) };
    if wp.is_null() {
        return E_POINTER;
    }
    let w = unsafe { &*wp };
    if w.magic & !MAGIC_KIND_MASK != MAGIC_BASE || w.real.is_null() {
        return E_POINTER;
    }
    let vt = *(w.real as *const *const usize);
    let f: unsafe extern "system" fn(*mut c_void, *mut c_void, u64) -> i32 =
        core::mem::transmute(*vt.add(14));
    let hr = f(w.real, unwrap(fence), value);

    crate::devwrap::diag_line(&format!(
        "queue slot={slot:#x} Signal fence={fence:p} value={value:#x} -> hr={:#x} (PC slot 14)",
        hr as u32
    ));
    crate::devwrap::pso_thread::note(slot, hr, value);
    crate::devwrap::gpu_ring::note_signal(value);
    hr
}

unsafe extern "system" fn queue_wait(this: *mut c_void, fence: *mut c_void, value: u64) -> i32 {
    unsafe { queue_wait_at(this, fence, value, 0x11) }
}

/// Console WaitX (slot 0x25, extra top-of-pipe sync param — ignored, no PC form).
unsafe extern "system" fn queue_wait_x(this: *mut c_void, fence: *mut c_void, value: u64) -> i32 {
    unsafe { queue_wait_at(this, fence, value, 0x25) }
}

unsafe fn queue_wait_at(this: *mut c_void, fence: *mut c_void, value: u64, slot: usize) -> i32 {
    if this.is_null() {
        return E_POINTER;
    }
    let wp = unsafe { book(this) };
    if wp.is_null() {
        return E_POINTER;
    }
    let w = unsafe { &*wp };
    if w.magic & !MAGIC_KIND_MASK != MAGIC_BASE || w.real.is_null() {
        return E_POINTER;
    }
    let vt = *(w.real as *const *const usize);
    let f: unsafe extern "system" fn(*mut c_void, *mut c_void, u64) -> i32 =
        core::mem::transmute(*vt.add(15));
    let hr = f(w.real, unwrap(fence), value);
    crate::devwrap::diag_line(&format!(
        "queue slot={slot:#x} Wait fence={fence:p} value={value:#x} -> hr={:#x} (PC slot 15)",
        hr as u32
    ));
    crate::devwrap::pso_thread::note(slot, hr, value);
    crate::devwrap::gpu_ring::note_wait(value);
    hr
}

unsafe extern "system" fn queue_marker_gpu(_this: *mut c_void) -> i32 {
    // Console 0x0e InsertGpuMarker: no PC equivalent, nothing to submit.
    crate::devwrap::pso_thread::note(0x0e, S_OK, 0);
    S_OK
}

unsafe extern "system" fn queue_marker_timing(_this: *mut c_void) -> i32 {
    // Console 0x0f InsertTimingMarker: no PC equivalent, nothing to submit.
    crate::devwrap::pso_thread::note(0x0f, S_OK, 0);
    S_OK
}

unsafe extern "system" fn queue_clock_calibration(
    this: *mut c_void,
    gpu: *mut u64,
    cpu: *mut u64,
) -> i32 {
    if this.is_null() {
        return E_POINTER;
    }
    let wp = unsafe { book(this) };
    if wp.is_null() {
        return E_POINTER;
    }
    let w = unsafe { &*wp };
    if w.magic & !MAGIC_KIND_MASK != MAGIC_BASE || w.real.is_null() {
        return E_POINTER;
    }
    let vt = *(w.real as *const *const usize);
    let f: unsafe extern "system" fn(*mut c_void, *mut u64, *mut u64) -> i32 =
        core::mem::transmute(*vt.add(17));
    let hr = f(w.real, gpu, cpu);
    crate::devwrap::pso_thread::note(0x13, hr, if gpu.is_null() { 0 } else { unsafe { *gpu } });
    hr
}

unsafe extern "system" fn queue_get_desc(this: *mut c_void, out: *mut u8) {
    if this.is_null() || out.is_null() {
        return;
    }
    let wp = unsafe { book(this) };
    if wp.is_null() {
        return;
    }
    let w = unsafe { &*wp };
    if w.magic & !MAGIC_KIND_MASK != MAGIC_BASE || w.real.is_null() {
        return;
    }
    let vt = *(w.real as *const *const usize);
    let f: unsafe extern "system" fn(*mut c_void, *mut u8) =
        core::mem::transmute(*vt.add(18));
    f(w.real, out);
    crate::devwrap::pso_thread::note(0x1c, S_OK, 0);
}

unsafe extern "system" fn fence_get_creation_flags(this: *mut c_void) -> u32 {
    if this.is_null() {
        return 0;
    }
    let wp = unsafe { book(this) };
    if wp.is_null() {
        return 0;
    }
    let w = unsafe { &*wp };
    if w.magic & !MAGIC_KIND_MASK != MAGIC_BASE || w.real.is_null() {
        return 0;
    }
    let vt = *(w.real as *const *const usize);
    let f: unsafe extern "system" fn(*mut c_void) -> u32 = core::mem::transmute(*vt.add(11));
    f(w.real)
}

static MIRROR_LOCK: Mutex<()> = Mutex::new(());
static MIRRORS: Mutex<Vec<(usize, usize)>> = Mutex::new(Vec::new());
static MIRROR_POLLER: Once = Once::new();

unsafe fn fence_addref(real: *mut c_void) {
    if real.is_null() {
        return;
    }
    let vt = *(real as *const *const usize);
    let f: unsafe extern "system" fn(*mut c_void) -> u32 = core::mem::transmute(*vt.add(1));
    f(real);
}
unsafe fn fence_completed(real: *mut c_void) -> u64 {
    let vt = *(real as *const *const usize);
    let f: unsafe extern "system" fn(*mut c_void) -> u64 = core::mem::transmute(*vt.add(8));
    f(real)
}
/// F2: DIAG-cold trace of the only value that triggers the title's abort. `real_completed` is a
/// read-only PC `GetCompletedValue` query, performed only on the rare `u64::MAX` write.
fn fence_trace_neg1(real: usize, value: u64, src: &str) {
    if value != u64::MAX || real == 0 || !crate::devwrap::fence_trace_enabled() {
        return;
    }
    let completed = unsafe { fence_completed(real as *mut c_void) };
    crate::devwrap::diag_line(&format!(
        "FENCE -1 WRITE src={src} real={real:#x} value={value:#x} real_completed={completed:#x} tid={}",
        crate::typed_common::current_tid()
    ));
}

/// G3: console fence values are monotonic and have no `-1` value. The title's PC fence can
/// return `u64::MAX` while stale (F2), and G2 proved that exact value is what branch A compares.
/// Reject the sentinel and any regression on EVERY mirror-write path, not just one store.
/// Default ON since S4 (2026-12-09): the clamp is the honest console contract; `=0` is the
/// A/B kill-switch (`-NoFenceMonotonic`). G3 measured branch-A hits -> 0 with the clamp on.
fn fence_mirror_monotonic_enabled() -> bool {
    static F: OnceLock<bool> = OnceLock::new();
    *F.get_or_init(|| {
        std::env::var("RTC_FENCE_MIRROR_MONOTONIC").ok().as_deref().map(str::trim) != Some("0")
    })
}

/// Pure part of the clamp, unit-testable offline. `None` means: do not write the mirror.
fn monotonic_next(cur: u64, value: u64) -> Option<u64> {
    if value == u64::MAX || value < cur {
        None
    } else {
        Some(value)
    }
}

/// Write through the optional monotonic clamp. Returns true when the mirror was updated.
fn fence_mirror_store(word: *const AtomicU64, value: u64) -> bool {
    let a = unsafe { &*word };
    if !fence_mirror_monotonic_enabled() {
        a.store(value, Relaxed);
        return true;
    }
    let mut cur = a.load(Relaxed);
    loop {
        match monotonic_next(cur, value) {
            None => return false,
            Some(next) => match a.compare_exchange_weak(cur, next, Relaxed, Relaxed) {
                Ok(_) => return true,
                Err(now) => cur = now,
            },
        }
    }
}

fn mirror_poller() {
    loop {
        std::thread::sleep(std::time::Duration::from_micros(500));
        let snapshot: Vec<(usize, usize)> =
            MIRRORS.lock().unwrap_or_else(|e| e.into_inner()).clone();
        for (real, word) in snapshot {
            if real == 0 || word == 0 {
                continue;
            }
            let value = unsafe { fence_completed(real as *mut c_void) };
            fence_trace_neg1(real, value, "poller");
            fence_mirror_store(word as *const AtomicU64, value);
        }
    }
}

unsafe extern "system" fn fence_get_gpu_address(this: *mut c_void) -> u64 {
    if this.is_null() {
        return 0;
    }
    let wp = unsafe { book(this) };
    if wp.is_null() {
        return 0;
    }
    let w = unsafe { &mut *wp };
    if w.magic & !MAGIC_KIND_MASK != MAGIC_BASE {
        return 0;
    }
    let _guard = MIRROR_LOCK.lock().unwrap_or_else(|e| e.into_inner());
    if w.aux == 0 {
        let mirror = Box::into_raw(Box::new(AtomicU64::new(0)));
        w.aux = mirror as u64;
        if !w.real.is_null() {
            // Seed from the PC fence's current value (through the monotonic clamp,
            // so a stale u64::MAX never enters the mirror even at creation).
            fence_mirror_store(mirror as *const AtomicU64, fence_completed(w.real));
            fence_addref(w.real);
            MIRRORS
                .lock()
                .unwrap_or_else(|e| e.into_inner())
                .push((w.real as usize, mirror as usize));
            MIRROR_POLLER.call_once(|| {
                std::thread::spawn(mirror_poller);
            });
        }
    }
    // G2: arm the one-shot cold DR0 only when this call comes from the title's verifier
    // (IMG+0x4fb0aef). The gate is checked inside; no flag => no DR and no per-call trace.
    crate::verify_ctx::on_fence_verify(w.aux as usize);
    w.aux
}

pub unsafe fn set_fence_mirror(this: *mut c_void, value: u64) {
    if this.is_null() {
        return;
    }
    let _guard = MIRROR_LOCK.lock().unwrap_or_else(|e| e.into_inner());
    let wp = unsafe { book(this) };
    if wp.is_null() {
        return;
    }
    let w = unsafe { &*wp };
    if w.magic & !MAGIC_KIND_MASK != MAGIC_BASE || w.aux == 0 {
        return;
    }
    if readable(w.aux as usize, 8) {
        fence_trace_neg1(w.real as usize, value, "signal");
        fence_mirror_store(w.aux as *const AtomicU64, value);
    }
}

unsafe extern "system" fn fence_signal(this: *mut c_void, value: u64) -> i32 {
    if this.is_null() {
        return E_POINTER;
    }
    let wp = unsafe { book(this) };
    if wp.is_null() {
        return E_POINTER;
    }
    let w = unsafe { &*wp };
    if w.magic & !MAGIC_KIND_MASK != MAGIC_BASE || w.real.is_null() {
        return E_POINTER;
    }
    let vt = *(w.real as *const *const usize);
    let f: unsafe extern "system" fn(*mut c_void, u64) -> i32 = core::mem::transmute(*vt.add(10));
    let value = unsafe { sig_clamped_value(this, value) };
    let hr = f(w.real, value);
    // Mirror only after a successful PC Signal (was: before, regardless of hr —
    // a failed signal left the mirror claiming a value the PC fence never reached).
    if hr >= 0 {
        set_fence_mirror(this, value);
    }
    crate::devwrap::diag_line(&format!(
        "fence slot=0xa Signal value={value:#x} -> hr={:#x} (PC slot 10)",
        hr as u32
    ));
    hr
}

unsafe extern "system" fn queue_execute_command_lists(
    this: *mut c_void,
    count: u32,
    lists: *const *mut c_void,
) {
    if this.is_null() {
        return;
    }
    let wp = unsafe { book(this) };
    if wp.is_null() {
        return;
    }
    let w = unsafe { &*wp };
    if w.magic & !MAGIC_KIND_MASK != MAGIC_BASE || w.real.is_null() {
        return;
    }
    let vt = *(w.real as *const *const usize);

    let mut real_lists: Vec<*mut c_void> = Vec::with_capacity(count as usize);
    if !lists.is_null() && readable(lists as usize, count as usize * 8) {
        for i in 0..count as usize {
            real_lists.push(unwrap(*lists.add(i)));
        }
    }
    let exec: unsafe extern "system" fn(*mut c_void, u32, *const *mut c_void, *const *mut c_void) =
        core::mem::transmute(*vt.add(10));
    exec(w.real, count, real_lists.as_ptr(), null_mut());
    // D3: record the submit in the per-thread ring (0x0a ExecuteCommandLists).
    crate::devwrap::pso_thread::note(0x0a, S_OK, count as u64);
    // H2: process-wide GPU ring for the device-loss watchdog (no-op unless RTC_DIAG_DEV_WATCH).
    crate::devwrap::gpu_ring::note_exec(
        count,
        real_lists.first().copied().unwrap_or(core::ptr::null_mut()) as usize,
    );
    // J3a: dedicated NON-coalescing submit ring so an EXEC is never evicted by SIG/WAIT bursts.
    crate::devwrap::exec_ring::note(
        count,
        real_lists.first().copied().unwrap_or(core::ptr::null_mut()) as usize,
    );

    let pending: Vec<(usize, u64, bool)> = {
        let mut queue = PENDING_BOP.lock().unwrap_or_else(|e| e.into_inner());
        queue.drain(..).collect()
    };
    if pending.is_empty() {
        return;
    }

    let get_dev: unsafe extern "system" fn(*mut c_void, *const Guid, *mut *mut c_void) -> i32 =
        core::mem::transmute(*vt.add(7));
    let mut dev: *mut c_void = null_mut();
    if get_dev(w.real, &IID_PC_DEVICE, &mut dev) < 0 || dev.is_null() {
        crate::devwrap::diag_line("BOP flush: GetDevice failed -> pending dropped (honest)");
        return;
    }
    let dvt = *(dev as *const *const usize);
    let mk_fence: unsafe extern "system" fn(*mut c_void, u64, u32, *const Guid, *mut *mut c_void) -> i32 =
        core::mem::transmute(*dvt.add(36));
    let mut fence: *mut c_void = null_mut();
    if mk_fence(dev, 0, 0, &IID_PC_FENCE, &mut fence) < 0 || fence.is_null() {
        release(dev);
        crate::devwrap::diag_line("BOP flush: CreateFence failed -> pending dropped (honest)");
        return;
    }
    let signal: unsafe extern "system" fn(*mut c_void, *mut c_void, u64) =
        core::mem::transmute(*vt.add(14));
    signal(w.real, fence, 1);
    let ev = CreateEventW(std::ptr::null(), 1, 0, std::ptr::null());
    let fvt = *(fence as *const *const usize);

    let set_ev: unsafe extern "system" fn(*mut c_void, u64, *mut c_void) -> i32 =
        core::mem::transmute(*fvt.add(9));
    let hr = set_ev(fence, 1, ev);
    let wait = if hr >= 0 && !ev.is_null() {
        WaitForSingleObject(ev, 5000)
    } else {
        0x102
    };
    if wait == 0 {
        for (dst, value, is64) in pending {
            if is64 && crate::devwrap::writable(dst, 8) {
                unsafe { *(dst as *mut u64) = value };
                crate::devwrap::diag_line(&format!("BOP flush64 cpu dst={dst:#x} v={value:#x}"));
            } else if !is64 && crate::devwrap::writable(dst, 4) {
                unsafe { *(dst as *mut u32) = value as u32 };
                crate::devwrap::diag_line(&format!("BOP flush32 cpu dst={dst:#x} v={value:#x}"));
            } else {
                crate::devwrap::diag_line(&format!("BOP flush dst={dst:#x} not writable -> skipped"));
            }
        }
    } else {

        crate::devwrap::diag_line(&format!(
            "BOP flush: fence wait={wait:#x} hr={hr:#x} -> NOT flushed (honest)"
        ));
    }
    release(fence);
    release(dev);
    if !ev.is_null() {
        CloseHandle(ev);
    }
}

unsafe fn release(p: *mut c_void) {
    if p.is_null() {
        return;
    }
    let vt = *(p as *const *const usize);
    let rel: unsafe extern "system" fn(*mut c_void) -> u32 = core::mem::transmute(*vt.add(2));
    rel(p);
}

static LAST_RET: AtomicUsize = AtomicUsize::new(0);

macro_rules! fwd_common {
    ($name:ident) => {
        fwd_common!($name, 0);
    };
    ($name:ident, $shift:expr) => {
        #[unsafe(naked)]
        unsafe extern "system" fn $name() {
            core::arch::naked_asm!(
                "sub rsp, 0xA8",
                "mov [rsp+0x30], rcx",
                "mov [rsp+0x38], rdx",
                "mov [rsp+0x40], r8",
                "mov [rsp+0x48], r9",
                "mov [rsp+0x50], r11",
                "mov [rsp+0x58], r10",
                "movups [rsp+0x60], xmm0",
                "movups [rsp+0x70], xmm1",
                "movups [rsp+0x80], xmm2",
                "movups [rsp+0x90], xmm3",
                "mov rax, [rsp+0xA8]",
                "mov [rip + {ret}], rax",
                "mov ecx, r11d",
                "mov rdx, [rsp+0x30]",
                "mov r8,  [rsp+0x38]",
                "mov r9,  [rsp+0x40]",
                "mov rax, [rsp+0x48]",
                "mov [rsp+0x20], rax",
                "mov rax, [rsp+0x58]",
                "mov [rsp+0x28], rax",
                "call {log}",
                "mov rcx, [rsp+0x30]",
                "mov rdx, [rsp+0x38]",
                "mov r8,  [rsp+0x40]",
                "mov r9,  [rsp+0x48]",
                "mov r11, [rsp+0x50]",
                "mov r10, [rsp+0x58]",
                "movups xmm0, [rsp+0x60]",
                "movups xmm1, [rsp+0x70]",
                "movups xmm2, [rsp+0x80]",
                "movups xmm3, [rsp+0x90]",
                "add rsp, 0xA8",
                "sub r11, {s}",
                "mov rcx, [rcx + 8]",
                "mov rax, [rcx]",
                "jmp qword ptr [rax + r11*8]",
                s = const $shift,
                ret = sym LAST_RET,
                log = sym log_call,
            );
        }
    };
}

fwd_common!(fwd_child);

#[unsafe(naked)]
unsafe extern "system" fn fwd_list_map() {
    core::arch::naked_asm!(
        "sub rsp, 0xA8",
        "mov [rsp+0x30], rcx",
        "mov [rsp+0x38], rdx",
        "mov [rsp+0x40], r8",
        "mov [rsp+0x48], r9",
        "mov [rsp+0x50], r11",
        "mov [rsp+0x58], r10",
        "movups [rsp+0x60], xmm0",
        "movups [rsp+0x70], xmm1",
        "movups [rsp+0x80], xmm2",
        "movups [rsp+0x90], xmm3",
        "mov rax, [rsp+0xA8]",
        "mov [rip + {ret}], rax",
        "mov ecx, r11d",
        "mov rdx, [rsp+0x30]",
        "mov r8,  [rsp+0x38]",
        "mov r9,  [rsp+0x40]",
        "mov rax, [rsp+0x48]",
        "mov [rsp+0x20], rax",
        "mov rax, [rsp+0x58]",
        "mov [rsp+0x28], rax",
        "call {log}",
        "mov rcx, [rsp+0x30]",
        "mov rdx, [rsp+0x38]",
        "mov r8,  [rsp+0x40]",
        "mov r9,  [rsp+0x48]",
        "mov r11, [rsp+0x50]",
        "mov r10, [rsp+0x58]",
        "movups xmm0, [rsp+0x60]",
        "movups xmm1, [rsp+0x70]",
        "movups xmm2, [rsp+0x80]",
        "movups xmm3, [rsp+0x90]",
        "add rsp, 0xA8",
        "lea rax, [rip + {map}]",
        "movsx r11, word ptr [rax + r11*2]",
        "mov rcx, [rcx + 8]",
        "mov rax, [rcx]",
        "jmp qword ptr [rax + r11*8]",
        ret = sym LAST_RET,
        log = sym log_call,
        map = sym LIST_PC_MAP,
    );
}

#[unsafe(naked)]
unsafe extern "system" fn fwd_list_console() {
    core::arch::naked_asm!(
        "sub rsp, 0xA8",
        "mov [rsp+0x30], rcx",
        "mov [rsp+0x38], rdx",
        "mov [rsp+0x40], r8",
        "mov [rsp+0x48], r9",
        "mov [rsp+0x50], r11",
        "mov [rsp+0x58], r10",
        "movups [rsp+0x60], xmm0",
        "movups [rsp+0x70], xmm1",
        "movups [rsp+0x80], xmm2",
        "movups [rsp+0x90], xmm3",
        "mov rax, [rsp+0xA8]",
        "mov [rip + {ret}], rax",
        "mov ecx, r11d",
        "mov rdx, [rsp+0x30]",
        "mov r8,  [rsp+0x38]",
        "mov r9,  [rsp+0x40]",
        "mov rax, [rsp+0x48]",
        "mov [rsp+0x20], rax",
        "mov rax, [rsp+0x58]",
        "mov [rsp+0x28], rax",
        "call {log}",
        "mov rcx, [rsp+0x30]",
        "mov rdx, [rsp+0x38]",
        "mov r8,  [rsp+0x40]",
        "mov r9,  [rsp+0x48]",
        "mov r11, [rsp+0x50]",
        "mov r10, [rsp+0x58]",
        "movups xmm0, [rsp+0x60]",
        "movups xmm1, [rsp+0x70]",
        "movups xmm2, [rsp+0x80]",
        "movups xmm3, [rsp+0x90]",
        "add rsp, 0xA8",
        "lea rax, [rip + {map}]",
        "movsx r11, word ptr [rax + r11*2]",
        "mov rcx, [rcx + {real}]",
        "mov rax, [rcx]",
        "jmp qword ptr [rax + r11*8]",
        ret = sym LAST_RET,
        log = sym log_call,
        map = sym LIST_PC_MAP,
        real = const LIST_REAL_OFF,
    );
}

#[unsafe(naked)]
unsafe extern "system" fn high_common() {
    core::arch::naked_asm!(
        "sub rsp, 0x48",
        "mov [rsp+0x20], rcx",
        "mov [rsp+0x28], rdx",
        "mov [rsp+0x30], r8",
        "mov [rsp+0x38], r9",
        "mov ecx, r11d",
        "mov edx, r10d",
        "lea r8, [rsp+0x20]",
        "mov r9, [rsp+0x48]",
        "call {log}",
        "add rsp, 0x48",
        "ret",
        log = sym log_high,
    );
}

type Stub = unsafe extern "system" fn();

macro_rules! stub_array {
    ($kind:expr; $common:ident; $($n:literal)*) => {
        [ $( {
            #[unsafe(naked)]
            unsafe extern "system" fn s() {
                core::arch::naked_asm!(
                    "mov r10d, {kind}",
                    "mov r11d, {n}",
                    "jmp {c}",
                    kind = const $kind,
                    n = const $n,
                    c = sym $common,
                )
            }
            s as Stub
        } ),* ]
    };
}

static FWD_LIST_MAP: [Stub; MAX_SLOTS] = stub_array!(0; fwd_list_map;
    0 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20 21
    22 23 24 25 26 27 28 29 30 31 32 33 34 35 36 37 38 39 40 41 42 43
    44 45 46 47 48 49 50 51 52 53 54 55 56 57 58 59 60 61 62 63
    64 65 66 67 68 69 70 71 72 73 74 75 76 77 78 79 80 81 82 83
    84 85 86 87 88 89 90 91 92 93 94 95 96 97 98 99 100 101 102 103
    104 105 106 107 108 109 110 111 112 113 114 115 116 117 118 119
    120 121 122 123 124 125 126 127 128 129 130 131 132 133 134 135
    136 137 138 139 140 141 142 143 144 145 146 147 148 149 150 151
    152 153 154 155 156 157 158 159);
static FWD_LIST_CONSOLE: [Stub; MAX_SLOTS] = stub_array!(0; fwd_list_console;
    0 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20 21
    22 23 24 25 26 27 28 29 30 31 32 33 34 35 36 37 38 39 40 41 42 43
    44 45 46 47 48 49 50 51 52 53 54 55 56 57 58 59 60 61 62 63
    64 65 66 67 68 69 70 71 72 73 74 75 76 77 78 79 80 81 82 83
    84 85 86 87 88 89 90 91 92 93 94 95 96 97 98 99 100 101 102 103
    104 105 106 107 108 109 110 111 112 113 114 115 116 117 118 119
    120 121 122 123 124 125 126 127 128 129 130 131 132 133 134 135
    136 137 138 139 140 141 142 143 144 145 146 147 148 149 150 151
    152 153 154 155 156 157 158 159);
static FWD_QUEUE: [Stub; MAX_SLOTS] = stub_array!(1; fwd_child;
    0 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20 21
    22 23 24 25 26 27 28 29 30 31 32 33 34 35 36 37 38 39 40 41 42 43
    44 45 46 47 48 49 50 51 52 53 54 55 56 57 58 59 60 61 62 63
    64 65 66 67 68 69 70 71 72 73 74 75 76 77 78 79 80 81 82 83
    84 85 86 87 88 89 90 91 92 93 94 95 96 97 98 99 100 101 102 103
    104 105 106 107 108 109 110 111 112 113 114 115 116 117 118 119
    120 121 122 123 124 125 126 127 128 129 130 131 132 133 134 135
    136 137 138 139 140 141 142 143 144 145 146 147 148 149 150 151
    152 153 154 155 156 157 158 159);
static FWD_FENCE: [Stub; MAX_SLOTS] = stub_array!(2; fwd_child;
    0 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20 21
    22 23 24 25 26 27 28 29 30 31 32 33 34 35 36 37 38 39 40 41 42 43
    44 45 46 47 48 49 50 51 52 53 54 55 56 57 58 59 60 61 62 63
    64 65 66 67 68 69 70 71 72 73 74 75 76 77 78 79 80 81 82 83
    84 85 86 87 88 89 90 91 92 93 94 95 96 97 98 99 100 101 102 103
    104 105 106 107 108 109 110 111 112 113 114 115 116 117 118 119
    120 121 122 123 124 125 126 127 128 129 130 131 132 133 134 135
    136 137 138 139 140 141 142 143 144 145 146 147 148 149 150 151
    152 153 154 155 156 157 158 159);
static FWD_ALLOCATOR: [Stub; MAX_SLOTS] = stub_array!(3; fwd_child;
    0 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20 21
    22 23 24 25 26 27 28 29 30 31 32 33 34 35 36 37 38 39 40 41 42 43
    44 45 46 47 48 49 50 51 52 53 54 55 56 57 58 59 60 61 62 63
    64 65 66 67 68 69 70 71 72 73 74 75 76 77 78 79 80 81 82 83
    84 85 86 87 88 89 90 91 92 93 94 95 96 97 98 99 100 101 102 103
    104 105 106 107 108 109 110 111 112 113 114 115 116 117 118 119
    120 121 122 123 124 125 126 127 128 129 130 131 132 133 134 135
    136 137 138 139 140 141 142 143 144 145 146 147 148 149 150 151
    152 153 154 155 156 157 158 159);

static HIGH_LIST: [Stub; MAX_SLOTS] = stub_array!(0; high_common;
    0 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20 21
    22 23 24 25 26 27 28 29 30 31 32 33 34 35 36 37 38 39 40 41 42 43
    44 45 46 47 48 49 50 51 52 53 54 55 56 57 58 59 60 61 62 63
    64 65 66 67 68 69 70 71 72 73 74 75 76 77 78 79 80 81 82 83
    84 85 86 87 88 89 90 91 92 93 94 95 96 97 98 99 100 101 102 103
    104 105 106 107 108 109 110 111 112 113 114 115 116 117 118 119
    120 121 122 123 124 125 126 127 128 129 130 131 132 133 134 135
    136 137 138 139 140 141 142 143 144 145 146 147 148 149 150 151
    152 153 154 155 156 157 158 159);
static HIGH_QUEUE: [Stub; MAX_SLOTS] = stub_array!(1; high_common;
    0 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20 21
    22 23 24 25 26 27 28 29 30 31 32 33 34 35 36 37 38 39 40 41 42 43
    44 45 46 47 48 49 50 51 52 53 54 55 56 57 58 59 60 61 62 63
    64 65 66 67 68 69 70 71 72 73 74 75 76 77 78 79 80 81 82 83
    84 85 86 87 88 89 90 91 92 93 94 95 96 97 98 99 100 101 102 103
    104 105 106 107 108 109 110 111 112 113 114 115 116 117 118 119
    120 121 122 123 124 125 126 127 128 129 130 131 132 133 134 135
    136 137 138 139 140 141 142 143 144 145 146 147 148 149 150 151
    152 153 154 155 156 157 158 159);
static HIGH_FENCE: [Stub; MAX_SLOTS] = stub_array!(2; high_common;
    0 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20 21
    22 23 24 25 26 27 28 29 30 31 32 33 34 35 36 37 38 39 40 41 42 43
    44 45 46 47 48 49 50 51 52 53 54 55 56 57 58 59 60 61 62 63
    64 65 66 67 68 69 70 71 72 73 74 75 76 77 78 79 80 81 82 83
    84 85 86 87 88 89 90 91 92 93 94 95 96 97 98 99 100 101 102 103
    104 105 106 107 108 109 110 111 112 113 114 115 116 117 118 119
    120 121 122 123 124 125 126 127 128 129 130 131 132 133 134 135
    136 137 138 139 140 141 142 143 144 145 146 147 148 149 150 151
    152 153 154 155 156 157 158 159);
static HIGH_ALLOCATOR: [Stub; MAX_SLOTS] = stub_array!(3; high_common;
    0 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20 21
    22 23 24 25 26 27 28 29 30 31 32 33 34 35 36 37 38 39 40 41 42 43
    44 45 46 47 48 49 50 51 52 53 54 55 56 57 58 59 60 61 62 63
    64 65 66 67 68 69 70 71 72 73 74 75 76 77 78 79 80 81 82 83
    84 85 86 87 88 89 90 91 92 93 94 95 96 97 98 99 100 101 102 103
    104 105 106 107 108 109 110 111 112 113 114 115 116 117 118 119
    120 121 122 123 124 125 126 127 128 129 130 131 132 133 134 135
    136 137 138 139 140 141 142 143 144 145 146 147 148 149 150 151
    152 153 154 155 156 157 158 159);

fn fwd_table(k: Kind) -> &'static [Stub; MAX_SLOTS] {
    match k {

        Kind::List => &FWD_LIST_MAP,
        Kind::Queue => &FWD_QUEUE,
        Kind::Fence => &FWD_FENCE,
        Kind::Allocator => &FWD_ALLOCATOR,
    }
}

fn high_table(k: Kind) -> &'static [Stub; MAX_SLOTS] {
    match k {
        Kind::List => &HIGH_LIST,
        Kind::Queue => &HIGH_QUEUE,
        Kind::Fence => &HIGH_FENCE,
        Kind::Allocator => &HIGH_ALLOCATOR,
    }
}

struct KindTables {
    vtbl: [AtomicUsize; MAX_SLOTS],
    pc_slots: AtomicUsize,
    once: Once,
}

static TABLES: [KindTables; 4] = [
    KindTables { vtbl: [const { AtomicUsize::new(0) }; MAX_SLOTS], pc_slots: AtomicUsize::new(0), once: Once::new() },
    KindTables { vtbl: [const { AtomicUsize::new(0) }; MAX_SLOTS], pc_slots: AtomicUsize::new(0), once: Once::new() },
    KindTables { vtbl: [const { AtomicUsize::new(0) }; MAX_SLOTS], pc_slots: AtomicUsize::new(0), once: Once::new() },
    KindTables { vtbl: [const { AtomicUsize::new(0) }; MAX_SLOTS], pc_slots: AtomicUsize::new(0), once: Once::new() },
];

fn getdev_log_on() -> bool {
    static F: OnceLock<bool> = OnceLock::new();
    *F.get_or_init(|| std::env::var("RTC_DIAG_GETDEV_LOG").map(|v| v == "1").unwrap_or(false))
}

/// J9h DIAG (RTC_DIAG_GETDEV_LOG=1): log-only GetDevice (slot 7) on wrapped
/// children. A title that caches the returned REAL device bypasses every
/// wrapper ring afterwards; this names the acquisition (kind, iid, thread time).
unsafe extern "system" fn getdev_log_fwd(this: *mut c_void, iid: *const Guid, out: *mut *mut c_void) -> i32 {
    let wp = unsafe { book(this) };
    if wp.is_null() || out.is_null() {
        return E_POINTER;
    }
    let w = unsafe { &*wp };
    if w.real.is_null() {
        return E_POINTER;
    }
    static GETDEVOBJ: std::sync::atomic::AtomicU32 = std::sync::atomic::AtomicU32::new(0);
    if GETDEVOBJ.fetch_add(1, Relaxed) < 64 {
        let kind = decode_kind((w.magic & MAGIC_KIND_MASK) as u32).unwrap_or(Kind::List);
        let iid_s = if iid.is_null() {
            "?".to_string()
        } else {
            fmt_guid(unsafe { &*iid })
        };
        crate::typed_common::trace_try(&format!(
            "GETDEVOBJ kind={} this={this:p} iid={iid_s} t_ms={}",
            kind.name(),
            crate::typed_common::tick_ms()
        ));
    }
    let vt = unsafe { *(w.real as *const *const usize) };
    let f: unsafe extern "system" fn(*mut c_void, *const Guid, *mut *mut c_void) -> i32 =
        unsafe { core::mem::transmute(*vt.add(7)) };
    unsafe { f(w.real, iid, out) }
}

fn rebuild(kind: Kind) {
    let t = &TABLES[kind.idx()];
    let pc = t.pc_slots.load(Relaxed);
    let fwd = fwd_table(kind);
    let hi = high_table(kind);
    for i in 0..MAX_SLOTS {
        let p = match i {
            0 => w_query_interface as usize,
            1 => w_add_ref as usize,
            2 => w_release as usize,
            7 if getdev_log_on() => getdev_log_fwd as usize,
            LIST_RESET_X if kind == Kind::List => list_reset_x as usize,

            0x20 if kind == Kind::List => list_set_descriptor_heaps as usize,
            0x1b if kind == Kind::List => list_execute_bundle as usize,

            0x47 if kind == Kind::List => bop32_entry as usize,
            0x48 if kind == Kind::List => bop64_entry as usize,
            0x0a if kind == Kind::Queue => queue_execute_command_lists as usize,

            0x0e if kind == Kind::Queue => queue_marker_gpu as usize,
            0x0f if kind == Kind::Queue => queue_marker_timing as usize,
            0x10 if kind == Kind::Queue => queue_signal as usize,
            0x11 if kind == Kind::Queue => queue_wait as usize,
            0x19 if kind == Kind::Queue => queue_signal_x as usize,
            0x22 if kind == Kind::Queue => queue_signal2_x as usize,
            0x25 if kind == Kind::Queue => queue_wait_x as usize,

            0x12 if kind == Kind::Queue => queue_timestamp_frequency as usize,
            0x13 if kind == Kind::Queue => queue_clock_calibration as usize,
            0x1c if kind == Kind::Queue => queue_get_desc as usize,

            0x0b if kind == Kind::Fence => fence_get_creation_flags as usize,
            0x0c if kind == Kind::Fence => fence_get_gpu_address as usize,
            0x0a if kind == Kind::Fence => fence_signal as usize,

            i if kind == Kind::List && LIST_PC_MAP[i] >= 0 => {
                (if cmdlist_layout() { FWD_LIST_CONSOLE[i] } else { FWD_LIST_MAP[i] }) as usize
            }
            i if i < pc => fwd[i] as usize,
            _ => hi[i] as usize,
        };
        t.vtbl[i].store(p, Relaxed);
    }
}

fn ensure(kind: Kind) {
    let t = &TABLES[kind.idx()];
    t.once.call_once(|| {
        t.pc_slots.store(HEADER_PC_SLOTS[kind.idx()], Relaxed);
        rebuild(kind);
    });
}

pub unsafe fn bind_from_header(kind: Kind, real: *mut c_void) -> usize {
    ensure(kind);
    let live_scan = unsafe { measure_exec_vtable(real) };
    let n = HEADER_PC_SLOTS[kind.idx()];
    let t = &TABLES[kind.idx()];
    t.pc_slots.store(n, Relaxed);
    rebuild(kind);
    olog!(
        "OBJ {} real={:p} vt={:#x} pc_slots={} source=SDK_HEADER live_scan={:?} (diagnostic only)",
        kind.name(),
        real,
        if real.is_null() { 0 } else { *(real as *const *const usize) as usize },
        n,
        live_scan
    );
    n
}

#[repr(C)]
struct ObjWrap {
    vtbl: *const usize,
    real: *mut c_void,
    refs: AtomicU32,
    freed: AtomicU32,
    magic: u64,

    asked_iid: Guid,

    aux: u64,
}

/// P-0059: console layout of `ID3D12GraphicsCommandList` from `d3d12_xs.h`
/// (`IGraphicsUnknown` + `ID3D12CommandList` + `D3D12XboxPutBuffer` + inline state),
/// with the wrapper bookkeeping moved behind it so the title never sees it.
/// `put` stays zero: every inline command takes the out-of-line table path.
#[repr(C)]
struct ListObj {
    vtbl: *const usize,           // +0x000 m_pFunction
    bits: u32,                    // +0x008 m_PrivateDataPresent/…
    cref: AtomicU32,              // +0x00c m_RefCount
    list_type: u32,               // +0x010 m_Type
    _pad0: u32,                   // +0x014
    put: [u64; 5],                // +0x018 m_Putter: current/limit/limit_draw/limit_api/unbiased
    reserved2: [u32; 64],         // +0x040
    cpu_state: [u8; 4],           // +0x140 shmem_dirty/pso_wave32/last_draw_indexed/predication_used
    gfx_root_headers: [u32; 128], // +0x144
    cmp_root_headers: [u32; 128], // +0x344
    pso_shadow: [u32; 8],         // +0x544
    newer: [u32; 256],            // +0x564..0x964 reserve for later headers
    _pad1: u32,                   // +0x964 align the bookkeeping for u64
    book: ObjWrap,                // +0x968
}

const LIST_BOOK_OFF: usize = 0x968;
const LIST_REAL_OFF: usize = LIST_BOOK_OFF + offset_of!(ObjWrap, real);
const _: () = assert!(offset_of!(ListObj, put) == 0x18);
const _: () = assert!(offset_of!(ListObj, reserved2) == 0x40);
const _: () = assert!(offset_of!(ListObj, cpu_state) == 0x140);
const _: () = assert!(offset_of!(ListObj, gfx_root_headers) == 0x144);
const _: () = assert!(offset_of!(ListObj, cmp_root_headers) == 0x344);
const _: () = assert!(offset_of!(ListObj, pso_shadow) == 0x544);
const _: () = assert!(offset_of!(ListObj, newer) == 0x564);
const _: () = assert!(offset_of!(ListObj, book) == LIST_BOOK_OFF);
const _: () = assert!(size_of::<ListObj>() == LIST_BOOK_OFF + size_of::<ObjWrap>());

/// Bookkeeping for either layout: the object itself for the old 0x38-byte wrapper,
/// the tail for the console list. Identity is the List table pointer, which only we store.
unsafe fn book(p: *mut c_void) -> *mut ObjWrap {
    if p.is_null() || !readable(p as usize, size_of::<ObjWrap>()) {
        return null_mut();
    }
    let w = p as *mut ObjWrap;
    // Old 0x38-byte layout first: every kind keeps MAGIC at +0x18. A console list has
    // put[0] = 0 there, so this cannot mistake one for the other.
    if unsafe { (*w).magic } & !MAGIC_KIND_MASK == MAGIC_BASE {
        return w;
    }
    let vt = unsafe { *(p as *const usize) };
    if vt == TABLES[Kind::List.idx()].vtbl.as_ptr() as usize
        && readable(p as usize, LIST_BOOK_OFF + size_of::<ObjWrap>())
    {
        let b = unsafe { (p as *mut u8).add(LIST_BOOK_OFF) as *mut ObjWrap };
        if unsafe { (*b).magic } & !MAGIC_KIND_MASK == MAGIC_BASE {
            return b;
        }
    }
    null_mut()
}

pub unsafe fn set_aux(p: *mut c_void, v: u64) {
    let w = unsafe { book(p) };
    if w.is_null() {
        return;
    }
    let w = unsafe { &mut *w };
    w.aux = v;
}

pub unsafe fn aux(p: *mut c_void) -> u64 {
    let w = unsafe { book(p) };
    if w.is_null() {
        return 0;
    }
    unsafe { (*w).aux }
}

pub const ZERO_GUID: Guid = Guid { d1: 0, d2: 0, d3: 0, d4: [0; 8] };

pub unsafe fn unwrap(p: *mut c_void) -> *mut c_void {
    let w = unsafe { book(p) };
    if w.is_null() {
        return p;
    }
    unsafe { (*w).real }
}

pub unsafe fn wrap(kind: Kind, real: *mut c_void) -> *mut c_void {
    wrap_with_iid(kind, real, ZERO_GUID)
}

pub unsafe fn wrap_with_iid(kind: Kind, real: *mut c_void, asked: Guid) -> *mut c_void {
    ensure(kind);
    let t = &TABLES[kind.idx()];
    let w = Box::into_raw(Box::new(ObjWrap {
        vtbl: t.vtbl.as_ptr() as *const usize,
        real,
        refs: AtomicU32::new(1),
        freed: AtomicU32::new(0),
        magic: MAGIC_BASE | kind.idx() as u64,
        asked_iid: asked,
        aux: 0,
    }));
    olog!("OBJ {} wrap={:p} real={:p} vtbl={:p} pc_slots={}", kind.name(), w, real, t.vtbl.as_ptr(), t.pc_slots.load(Relaxed));
    crate::vt_audit::register(w as usize, real as usize, kind.name());
    crate::vt_audit::audit(kind.name(), w as usize, t.vtbl.as_ptr() as *const usize, MAX_SLOTS);
    w as *mut c_void
}

/// P-0059: full console-shaped list object. `put` and every limit stay zero, so the
/// header's inline writers never fire and every command reaches our table as a call.
pub unsafe fn wrap_console_list(real: *mut c_void, asked: Guid, list_type: u32) -> *mut c_void {
    ensure(Kind::List);
    let t = &TABLES[Kind::List.idx()];
    let vtbl = t.vtbl.as_ptr() as *const usize;
    let mut obj: Box<ListObj> = unsafe { Box::new(core::mem::zeroed()) };
    obj.vtbl = vtbl;
    obj.cref = AtomicU32::new(1);
    obj.list_type = list_type;
    obj.book = ObjWrap {
        vtbl,
        real,
        refs: AtomicU32::new(1),
        freed: AtomicU32::new(0),
        magic: MAGIC_BASE | Kind::List as u64,
        asked_iid: asked,
        aux: 0,
    };
    let w = Box::into_raw(obj);
    olog!(
        "OBJ LIST wrap={:p} real={:p} vtbl={:p} pc_slots={} layout=console type={} put={:p} book={:p}",
        w,
        real,
        vtbl,
        t.pc_slots.load(Relaxed),
        list_type,
        w.cast::<u8>().wrapping_add(offset_of!(ListObj, put)),
        w.cast::<u8>().wrapping_add(LIST_BOOK_OFF),
    );
    crate::vt_audit::register(w as usize, real as usize, "LIST");
    crate::vt_audit::audit("LIST", w as usize, vtbl, MAX_SLOTS);
    w as *mut c_void
}

unsafe extern "system" fn w_query_interface(this: *mut c_void, riid: *const Guid, out: *mut *mut c_void) -> i32 {
    if out.is_null() || riid.is_null() {
        return E_POINTER;
    }
    *out = null_mut();
    let g = unsafe { *riid };

    let wp = unsafe { book(this) };
    if wp.is_null() {
        return E_POINTER;
    }
    let w = unsafe { &*wp };
    let kind = decode_kind((w.magic & MAGIC_KIND_MASK) as u32).unwrap_or(Kind::List);
    if g == IID_UNKNOWN || g == w.asked_iid || accepted_guids(kind).contains(&g) {
        w_add_ref(this);
        *out = this;
        olog!("OBJ {} QueryInterface iid={} -> wrapper", kind.name(), fmt_guid(&g));
        S_OK
    } else {
        olog!("OBJ {} QueryInterface iid={} -> E_NOINTERFACE", kind.name(), fmt_guid(&g));
        crate::devwrap::diag_line(&format!(
            "QI {} iid={} -> E_NOINTERFACE (asked at creation: {})",
            kind.name(),
            fmt_guid(&g),
            fmt_guid(&w.asked_iid)
        ));
        E_NOINTERFACE
    }
}

unsafe extern "system" fn w_add_ref(this: *mut c_void) -> u32 {
    let w = unsafe { book(this) };
    if w.is_null() {
        return 0;
    }
    unsafe { (*w).refs.fetch_add(1, Relaxed) + 1 }
}

/// E3: per-thread ring of recent `w_release` calls, armed only with `RTC_DIAG_DRAIN_CTX`
/// (DIAG-cold). Dumped from the VEH at the abort to correlate our frees with the title's ring.
#[derive(Clone, Copy)]
struct RelEnt {
    obj: usize,
    vt: usize,
    prev: u32,
    real: usize,
}
const REL_EMPTY: RelEnt = RelEnt { obj: 0, vt: 0, prev: 0, real: 0 };
thread_local! {
    static REL_RING: Cell<[RelEnt; 16]> = const { Cell::new([REL_EMPTY; 16]) };
    static REL_IDX: Cell<usize> = const { Cell::new(0) };
}

fn note_release(obj: usize, vt: usize, prev: u32, real: usize) {
    REL_IDX.with(|c| {
        let k = c.get();
        REL_RING.with(|r| {
            let mut a = r.get();
            a[k % 16] = RelEnt { obj, vt, prev, real };
            r.set(a);
        });
        c.set(k + 1);
    });
}

pub fn release_ring_dump() -> String {
    let a = REL_RING.with(|r| r.get());
    let mut v = Vec::new();
    for k in 0..16 {
        let e = a[k];
        if e.obj != 0 {
            v.push(format!(
                "[{k}] obj={:#x} vt={:#x} prev={} real={:#x}",
                e.obj, e.vt, e.prev, e.real
            ));
        }
    }
    if v.is_empty() { "-".to_string() } else { v.join(" ") }
}

unsafe extern "system" fn w_release(this: *mut c_void) -> u32 {
    let wp = unsafe { book(this) };
    if wp.is_null() {
        return 0;
    }
    let w = unsafe { &*wp };
    let prev = w.refs.fetch_sub(1, Relaxed);
    if crate::devwrap::drain_ctx_enabled() {
        note_release(this as usize, w.vtbl as usize, prev, w.real as usize);
    }
    if prev == 0 {
        w.refs.store(0, Relaxed);
        return 0;
    }
    let now = prev - 1;
    // S10 gated free: computed here, executed after the borrow of `w` ends.
    // 1 = plain ObjWrap box (book == this), 2 = console ListObj box.
    let mut do_free: u8 = 0;
    if now == 0 && w.freed.swap(1, Relaxed) == 0 {
        if crate::devwrap::obj_free_enabled() {
            do_free = if (wp as usize) == (this as usize) { 1 } else { 2 };
        }
        // Fence mirror prune (S4): drop the poller's entry and the mirror's own
        // AddRef on the real fence, or both leak for the process lifetime and the
        // poller keeps reading a dead fence. The mirror box itself is never freed
        // (the title may hold its CPU address via GetGpuAddressX and read it).
        let mut fence_mirror_removed = false;
        if (w.magic & MAGIC_KIND_MASK) == Kind::Fence as u64 && w.aux != 0 {
            let real_us = w.real as usize;
            let mirror_us = w.aux as usize;
            if let Ok(mut g) = MIRRORS.lock() {
                let before = g.len();
                g.retain(|&(r, m)| !(r == real_us && m == mirror_us));
                fence_mirror_removed = g.len() != before;
            }
        }

        if (w.magic & MAGIC_KIND_MASK) == Kind::List as u64 && w.aux != 0 {
            let ap = w.aux as *mut c_void;
            let avt = *(ap as *const *const usize);
            let arel: unsafe extern "system" fn(*mut c_void) -> u32 = core::mem::transmute(*avt.add(2));
            arel(ap);
        }
        let vt = *(w.real as *const *const usize);
        let rel: unsafe extern "system" fn(*mut c_void) -> u32 = core::mem::transmute(*vt.add(2));
        rel(w.real);
        if fence_mirror_removed {
            rel(w.real); // the mirror poller's own AddRef (fence_addref at creation)
        }
    }
    // S10: drop the wrapper box only on the gated path (A/B via -ObjFree).
    if do_free == 1 {
        unsafe { drop(Box::from_raw(wp as *mut ObjWrap)) };
    } else if do_free == 2 {
        unsafe { drop(Box::from_raw(this as *mut ListObj)) };
    }
    now
}

#[cfg(test)]
mod gcl_map_tests {
    use super::*;

    #[test]
    fn pc_list_slots_match_probe_p0044() {

        assert_eq!(LIST_RESET_X, 139);
        assert_eq!(LIST_PC_MAP[9], 9);
        assert_eq!(LIST_PC_MAP[10], 10);
    }

    #[test]
    fn base_prefix_is_identity() {

        for i in 0..=27 {
            assert_eq!(LIST_PC_MAP[i] as usize, i, "slot {i} must be 1:1");
        }
    }

    #[test]
    fn query_methods_are_reordered_not_shifted() {

        assert_eq!(LIST_PC_MAP[28], 52);
        assert_eq!(LIST_PC_MAP[29], 53);
        assert_eq!(LIST_PC_MAP[30], 54);
        assert_eq!(LIST_PC_MAP[31], 55);

        assert_eq!(LIST_PC_MAP[32], 28);
        assert_eq!(LIST_PC_MAP[55], 55 - 4);

        assert_eq!(LIST_PC_MAP[58], 58);

        assert_eq!(LIST_PC_MAP[61], 59);
    }

    #[test]
    fn p0042_wall_slots_are_console_only() {

        assert_eq!(LIST_PC_MAP[0x47], -1, "0x47 must be console-only");
        assert_eq!(LIST_PC_MAP[0x48], -1, "0x48 must be console-only");
    }

    #[test]
    fn console_only_and_sync_slots() {
        assert_eq!(LIST_PC_MAP[LIST_SYNC_TOP], -1);
        assert_eq!(LIST_PC_MAP[LIST_SYNC_BOTTOM], -1);
        assert_eq!(LIST_PC_MAP[LIST_RESET_X], -1);

        assert_eq!(LIST_PC_MAP[107], 60);
        assert_eq!(LIST_PC_MAP[123], 76);
        assert_eq!(LIST_PC_MAP[126], 77);
        assert_eq!(LIST_PC_MAP[129], 79);
        assert_eq!(LIST_PC_MAP[145], -1);
    }

    #[test]
    fn object_arg_slots_map_to_pc_but_route_to_unwrapping_wrappers() {

        assert_eq!(LIST_PC_MAP[0x20], 28);
        assert_eq!(LIST_PC_MAP[0x1b], 27);

    }

    #[test]
    fn fence_gpu_address_mirror_is_stable_and_updates() {
        use core::sync::atomic::AtomicU32;
        let mut w = ObjWrap {
            vtbl: core::ptr::null(),
            real: core::ptr::null_mut(),
            refs: AtomicU32::new(1),
            freed: AtomicU32::new(0),
            magic: MAGIC_BASE | Kind::Fence as u64,
            asked_iid: ZERO_GUID,
            aux: 0,
        };
        let p = &mut w as *mut ObjWrap as *mut c_void;
        let a = unsafe { fence_get_gpu_address(p) };
        assert!(a != 0, "GetGpuAddressX must return a non-null value-word address");
        assert_eq!(unsafe { fence_get_gpu_address(p) }, a, "address must be stable");
        assert_eq!(unsafe { *(a as *const u64) }, 0, "mirror starts at 0");
        unsafe { set_fence_mirror(p, 0x1234) };
        assert_eq!(unsafe { *(a as *const u64) }, 0x1234, "mirror tracks the signalled value");

        w.aux = 0;
        unsafe { set_fence_mirror(p, 0x9999) };
        assert_eq!(unsafe { *(a as *const u64) }, 0x1234);
    }
}

#[cfg(test)]
mod release_ring_tests {
    use super::*;

    #[test]
    fn release_ring_records_object_and_previous_refcount() {
        note_release(0x1111, 0x2222, 3, 0x3333);
        let s = release_ring_dump();
        assert!(s.contains("obj=0x1111"), "release ring must name the wrapper");
        assert!(s.contains("prev=3"), "release ring must keep the refcount before decrement");
        assert!(s.contains("real=0x3333"), "release ring must keep the real object");
    }
}

#[cfg(test)]
mod list_layout_tests {
    use super::*;

    static FAKE_REFS: AtomicU32 = AtomicU32::new(1);

    unsafe extern "system" fn fake_qi(_: *mut c_void, _: *const Guid, _: *mut *mut c_void) -> i32 {
        S_OK
    }
    unsafe extern "system" fn fake_addref(_: *mut c_void) -> u32 {
        FAKE_REFS.fetch_add(1, Relaxed) + 1
    }
    unsafe extern "system" fn fake_release(_: *mut c_void) -> u32 {
        FAKE_REFS.fetch_sub(1, Relaxed).saturating_sub(1)
    }
    fn fake() -> *mut c_void {
        let vtbl: &'static [usize; 3] = Box::leak(Box::new([
            fake_qi as usize,
            fake_addref as usize,
            fake_release as usize,
        ]));
        let obj: &'static mut [usize; 1] = Box::leak(Box::new([vtbl.as_ptr() as usize]));
        obj.as_mut_ptr() as *mut c_void
    }

    #[test]
    fn console_layout_matches_the_gdkx_header() {
        assert_eq!(offset_of!(ListObj, put), 0x18, "m_Putter.m_pCurrent");
        assert_eq!(offset_of!(ListObj, reserved2), 0x40);
        assert_eq!(offset_of!(ListObj, cpu_state), 0x140, "m_cpuState");
        assert_eq!(offset_of!(ListObj, gfx_root_headers), 0x144);
        assert_eq!(offset_of!(ListObj, cmp_root_headers), 0x344);
        assert_eq!(offset_of!(ListObj, pso_shadow), 0x544);
        assert_eq!(offset_of!(ListObj, newer), 0x564);
        assert_eq!(offset_of!(ListObj, book), 0x968);
        assert_eq!(size_of::<ListObj>(), 0x9a0);
    }

    #[test]
    fn console_list_zeroes_put_and_keeps_bookkeeping_in_the_tail() {
        let real = fake();
        let p = unsafe { wrap_console_list(real, IID_PC_LIST, 2) };
        assert!(!p.is_null());
        let head = unsafe { core::slice::from_raw_parts(p as *const u8, 0x40) };
        assert_eq!(&head[0x18..0x40], &[0u8; 0x28], "put and every limit must stay zero");
        assert_eq!(unsafe { *(p as *const usize) }, TABLES[0].vtbl.as_ptr() as usize);
        assert_eq!(unsafe { *(p.cast::<u8>().add(0x10) as *const u32) }, 2, "m_Type");
        assert_eq!(unsafe { *(p.cast::<u8>().add(0x0c) as *const u32) }, 1, "m_RefCount");
        assert_eq!(unsafe { unwrap(p) }, real);
        unsafe { set_aux(p, 0x1234) };
        assert_eq!(unsafe { aux(p) }, 0x1234);

        let mut out: *mut c_void = null_mut();
        assert_eq!(unsafe { w_query_interface(p, &IID_PC_LIST, &mut out) }, S_OK);
        assert_eq!(out, p, "list IIDs answer the same pointer");
        assert_eq!(unsafe { w_add_ref(p) }, 3, "tail refs, not m_RefCount");

        assert_eq!(unsafe { w_release(p) }, 2);
        assert_eq!(unsafe { w_release(p) }, 1);
        unsafe { set_aux(p, 0) };
        FAKE_REFS.store(1, Relaxed);
        assert_eq!(unsafe { w_release(p) }, 0);
        assert_eq!(FAKE_REFS.load(Relaxed), 0, "real Release must be called");
    }

    #[test]
    fn console_list_qi_rejects_foreign_iid() {
        let real = fake();
        let p = unsafe { wrap_console_list(real, IID_PC_LIST, 0) };
        let mut out: *mut c_void = null_mut();
        let foreign = Guid { d1: 0xdead_beef, d2: 1, d3: 2, d4: [3; 8] };
        assert_eq!(unsafe { w_query_interface(p, &foreign, &mut out) }, E_NOINTERFACE);
        assert!(out.is_null());
    }

    #[test]
    fn non_list_wrapper_keeps_the_old_layout() {
        let real = fake();
        let p = unsafe { wrap(Kind::Fence, real) };
        let magic = unsafe { *(p.cast::<u8>().add(0x18) as *const u64) };
        assert_eq!(magic, MAGIC_BASE | Kind::Fence as u64);
        assert_eq!(unsafe { unwrap(p) }, real);
        unsafe { set_aux(p, 7) };
        assert_eq!(unsafe { aux(p) }, 7);
    }

    #[test]
    fn a_foreign_pointer_is_returned_untouched() {
        let mut not_a_wrapper = 0u64;
        let p = &mut not_a_wrapper as *mut u64 as *mut c_void;
        assert_eq!(unsafe { unwrap(p) }, p);
        assert_eq!(unsafe { aux(p) }, 0);
        unsafe { set_aux(p, 1) };
        assert_eq!(not_a_wrapper, 0);
    }
}

#[cfg(test)]
mod fence_monotonic_tests {
    use super::*;

    #[test]
    fn sentinel_never_enters_the_mirror() {
        assert_eq!(monotonic_next(0, u64::MAX), None);
        assert_eq!(monotonic_next(0x356, u64::MAX), None);
    }

    #[test]
    fn mirror_never_regresses_but_can_advance() {
        assert_eq!(monotonic_next(0x356, 0), None);
        assert_eq!(monotonic_next(0x356, 0x355), None);
        assert_eq!(monotonic_next(0x356, 0x356), Some(0x356));
        assert_eq!(monotonic_next(0x356, 0x357), Some(0x357));
    }
}
