
#![allow(non_snake_case, non_upper_case_globals, dead_code)]
#![allow(unsafe_op_in_unsafe_fn)]

use core::ffi::c_void;
use core::ptr::null_mut;
use crate::objwrap::{self, Kind};
use crate::stop_ring::StopRing;
use crate::typed_common::hex;
use std::sync::{Mutex, Once, OnceLock};
use std::sync::atomic::{AtomicU32, AtomicU64, AtomicU8, AtomicUsize, Ordering::Relaxed};

const S_OK: i32 = 0;
const E_NOTIMPL: i32 = 0x8000_4001u32 as i32;
const E_INVALIDARG: i32 = 0x8007_0057u32 as i32;
const E_NOINTERFACE: i32 = 0x8000_4002u32 as i32;
const E_POINTER: i32 = 0x8000_4003u32 as i32;
const E_FAIL: i32 = 0x8000_4005u32 as i32;
const E_OUTOFMEMORY: i32 = 0x8007_000Eu32 as i32;

const SLOT_COUNT: usize = 160;
const PC_SLOTS: usize = 44;
const HI_N: usize = SLOT_COUNT - PC_SLOTS;
const FEATURE_LEVEL_12_0: u32 = 0xC000;
const LOAD_LIBRARY_SEARCH_SYSTEM32: u32 = 0x0000_0800;

const SRET_SLOTS: [usize; 2] = [25, 26];

#[repr(C)]
#[derive(Clone, Copy, PartialEq, Eq)]
pub struct Guid {
    pub d1: u32,
    pub d2: u16,
    pub d3: u16,
    pub d4: [u8; 8],
}

const IID_UNKNOWN: Guid = Guid { d1: 0, d2: 0, d3: 0, d4: [0xC0, 0, 0, 0, 0, 0, 0, 0x46] };

const IID_PC_DEV: Guid = Guid {
    d1: 0x1898_19f1,
    d2: 0x1db6,
    d3: 0x4b57,
    d4: [0xbe, 0x54, 0x18, 0x21, 0x33, 0x9b, 0x85, 0xf7],
};

const IID_XBOX_DEV: Guid = Guid {
    d1: 0x5405_c344,
    d2: 0xd457,
    d3: 0x444e,
    d4: [0xb4, 0xdd, 0x23, 0x66, 0xe4, 0x5a, 0xee, 0x39],
};

const IID_IDXGI_DEVICE: Guid = Guid {
    d1: 0x54ec_77fa,
    d2: 0x1377,
    d3: 0x44e6,
    d4: [0x8c, 0x32, 0x88, 0xfd, 0x5f, 0x44, 0xc8, 0x4c],
};

#[repr(C)]
#[derive(Clone, Copy, PartialEq, Eq, Debug)]
struct HeapProps {
    ty: u32,
    cpu_page: u32,
    pool: u32,
    creation_node_mask: u32,
    visible_node_mask: u32,
}
const _: () = assert!(core::mem::size_of::<HeapProps>() == 20);
const SENTINEL: HeapProps = HeapProps {
    ty: 0xAAAA_AAAA,
    cpu_page: 0xAAAA_AAAA,
    pool: 0xAAAA_AAAA,
    creation_node_mask: 0xAAAA_AAAA,
    visible_node_mask: 0xAAAA_AAAA,
};

/// P-0040/A4: the console device function table, in header order (`tools/table_map.py`).
/// Base table 83 slots (0..82). Slots 83..138 come from the same header's Device1..Device11
/// extensions and ARE named there now: 86 (`0x56`) = `CreatePipelineState`,
/// 87 = `OpenExistingHeapFromAddress`, 133 (`0x85`) = `CreatePlacedResourceX1`. This array keeps
/// only the base prefix; a slot past 82 is logged by number with the extension name in the text.
const NAMES: [&str; 83] = [
    "QueryInterface", "AddRef", "Release", "GetPrivateData", "SetPrivateData",
    "SetPrivateDataInterface", "SetName", "GetNodeCount", "CreateCommandQueue",
    "CreateCommandAllocator", "CreateGraphicsPipelineState", "CreateComputePipelineState",
    "CreateCommandList", "CheckFeatureSupport", "CreateDescriptorHeap",
    "GetDescriptorHandleIncrementSize", "CreateRootSignature", "CreateConstantBufferView",
    "CreateShaderResourceView", "CreateUnorderedAccessView", "CreateRenderTargetView",
    "CreateDepthStencilView", "CreateSampler", "CopyDescriptors", "CopyDescriptorsSimple",
    "GetResourceAllocationInfo", "GetCustomHeapProperties", "CreateCommittedResource", "CreateHeap",
    "CreatePlacedResource", "CreateReservedResource", "CreateSharedHandle", "OpenSharedHandle",
    "OpenSharedHandleByName", "MakeResident", "Evict", "CreateFence", "GetDeviceRemovedReason",
    "GetCopyableFootprints", "CreateQueryHeap", "SetStablePowerState", "CreateCommandSignature",
    "GetResourceTiling", "GetAdapterLuid", "CreatePlacedResourceX",
    "CreateComponentPlacedResourceX", "CreatePlacedShaderResourceViewX",
    "CreatePlacedUnorderedAccessViewX", "CreateCommandQueueX", "SetDriverHintX",
    "SetHangCallbacksX", "ReportGpuHangX", "SetDebugFlagsX", "GetDebugFlagsX", "SetDebugCallbackX",
    "CreateDerivedGraphicsPipelineStateX", "SerializeGraphicsPipelineStateX",
    "DeserializeGraphicsPipelineStateX", "EnableManualGraphicsTLBInvalidationX",
    "GetDefaultMSAAParametersX", "CreateGraphicsPipelineStateX", "CreateSamplerX",
    "CreateComputePipelineStateX", "CreateDerivedComputePipelineStateX",
    "RegisterCustomFenceLocationX", "UnregisterCustomFenceLocationX",
    "SerializeComputePipelineStateX", "DeserializeComputePipelineStateX",
    "GetGpuHardwareConfigurationX", "SetDebugErrorFilterX", "CreatePlacedRawShaderResourceViewX",
    "CreatePlacedRawUnorderedAccessViewX", "SetGpuMemoryPriorityX", "CreateCommandListX",
    "RegisterPagePoolX", "UnregisterPagePoolX", "CreateCommittedResourceX",
    "CreateComponentPlacedResourceX1", "SetFrameIntervalX", "ScheduleFrameEventX",
    "WaitFrameEventX", "GetFrameStatisticsX", "CreateCounterSetX",
];

#[link(name = "kernel32")]
unsafe extern "system" {
    fn LoadLibraryExW(name: *const u16, file: *mut c_void, flags: u32) -> *mut c_void;
    fn GetProcAddress(module: *mut c_void, name: *const u8) -> *mut c_void;
    fn OutputDebugStringA(s: *const u8);
    fn VirtualQuery(addr: *const c_void, info: *mut MemoryBasicInformation, len: usize) -> usize;
    fn VirtualAlloc(addr: *mut c_void, size: usize, ty: u32, protect: u32) -> *mut c_void;
    fn GetModuleHandleW(name: *const u16) -> *mut c_void;
}

const UTF16_D3D12XS: [u16; 13] = [
    b'd' as u16, b'3' as u16, b'd' as u16, b'1' as u16, b'2' as u16, b'_' as u16,
    b'x' as u16, b's' as u16, b'.' as u16, b'd' as u16, b'l' as u16, b'l' as u16, 0,
];

const UTF16_D3D12CORE: [u16; 14] = [
    b'D' as u16, b'3' as u16, b'D' as u16, b'1' as u16, b'2' as u16, b'C' as u16, b'o' as u16,
    b'r' as u16, b'e' as u16, b'.' as u16, b'd' as u16, b'l' as u16, b'l' as u16, 0,
];

#[repr(C)]
#[derive(Clone, Copy, Default)]
struct MemoryBasicInformation {
    base_address: usize,
    allocation_base: usize,
    allocation_protect: u32,
    partition_id: u16,
    region_size: usize,
    state: u32,
    protect: u32,
    ty: u32,
}
const _: () = assert!(core::mem::size_of::<MemoryBasicInformation>() == 48);
const MEM_COMMIT: u32 = 0x1000;
const MEM_RESERVE: u32 = 0x2000;
const MEM_IMAGE: u32 = 0x0100_0000;
const PAGE_READWRITE: u32 = 0x04;
const HEAP_WINDOW: usize = 0x1_0000; // D3D12 address heaps are 64 KiB aligned

static LOGGER: AtomicUsize = AtomicUsize::new(0);
static CALLS: AtomicUsize = AtomicUsize::new(0);
static NIMPL_CALLS: AtomicUsize = AtomicUsize::new(0);
static SLOT_RING: OnceLock<Mutex<StopRing>> = OnceLock::new();

pub fn set_logger(f: fn(&str)) {
    LOGGER.store(f as usize, Relaxed);
}

/// Trace directory, resolved + created once (was env+create_dir per line).
fn trace_dir_cached() -> Option<&'static str> {
    static DIR: OnceLock<Option<String>> = OnceLock::new();
    DIR.get_or_init(|| {
        let d = std::env::var("RTC_PROXY_TRACE_DIR")
            .ok()
            .filter(|d| !d.is_empty())
            .or_else(|| std::env::var("LOCALAPPDATA").ok().map(|d| format!("{d}\\rtc\\logs")));
        if let Some(dir) = &d {
            let _ = std::fs::create_dir_all(dir);
        }
        d
    })
    .as_deref()
}

fn emit(s: &str) {
    if !crate::runtime::trace_enabled() {
        return;
    }
    let h = LOGGER.load(Relaxed);
    if h != 0 {
        let f: fn(&str) = unsafe { core::mem::transmute(h) };
        f(s);
    } else if let Some(dir) = trace_dir_cached() {
        if let Ok(mut f) = std::fs::OpenOptions::new()
            .create(true)
            .append(true)
            .open(format!("{dir}\\devwrap-{}.log", crate::runtime::MODULE))
        {
            use std::io::Write as _;
            let _ = writeln!(f, "{s}");
        }
    }
    let mut b = String::with_capacity(s.len() + 16);
    b.push_str("[devwrap] ");
    b.push_str(s);
    b.push('\n');
    b.push('\0');
    unsafe { OutputDebugStringA(b.as_ptr()) };
}

pub fn log(msg: &str) {
    emit(msg);
}

macro_rules! dlog {
    ($($a:tt)*) => {
        if crate::runtime::trace_enabled() {
            emit(&format!($($a)*))
        }
    };
}

// B2: per-thread last-8 ring of create-family device calls, dumped ONCE from the VEH at the wall
// int3. P-0061 measured only the GLOBAL last call and refuted the slot-86 chain on that basis;
// same-thread causality needs a per-thread record. Cost per call: one TLS store (no file I/O), and
// only when RTC_DIAG_PSO_THREAD=1. DIAG, default OFF.
//
// The tracked set is {10, 11, 57, 62, 67, 86} (pipeline family, per the brief) PLUS {25, 108, 127,
// 133} (resource family) because B1 MEASURED that this chain calls the resource slots, not the PSO
// ones: IMG+0x193de10 -> 133/127, IMG+0xabfad0 -> 108.
pub mod pso_thread {
    use core::cell::Cell;
    use std::sync::OnceLock;

    pub const N: usize = 8;
    /// Marker for "this call has not produced an answer yet" (the ring only records outcomes).
    pub const PENDING: i32 = 0x7fff_ffff;

    fn on() -> bool {
        static ON: OnceLock<bool> = OnceLock::new();
        *ON.get_or_init(|| {
            std::env::var("RTC_DIAG_PSO_THREAD").map(|v| v.trim() == "1").unwrap_or(false)
        })
    }

    /// D3: the ring is a DIAG-hot facility; wrappers that would otherwise not exist ask this
    /// before installing themselves, so the production vtable keeps the plain forward stub.
    pub fn enabled() -> bool {
        on()
    }

    #[derive(Clone, Copy)]
    pub struct Ent {
        pub slot: u16,
        pub hr: u32,
        pub t_ms: u64,
        pub out_val: u64,
    }
    const ZERO: Ent = Ent { slot: 0, hr: 0, t_ms: 0, out_val: 0 };

    thread_local! {
        static RING: Cell<[Ent; N]> = const { Cell::new([ZERO; N]) };
        static IDX: Cell<u64> = const { Cell::new(0) };
    }

    pub fn note(slot: usize, hr: i32, out_val: u64) {
        if !on() {
            return;
        }
        let e = Ent {
            slot: slot as u16,
            hr: hr as u32,
            t_ms: crate::typed_common::tick_ms(),
            out_val,
        };
        RING.with(|r| {
            IDX.with(|i| {
                let k = i.get();
                let mut a = r.get();
                a[(k as usize) % N] = e;
                i.set(k.wrapping_add(1));
                r.set(a);
            })
        });
    }

    /// Oldest-first dump of the CURRENT thread's ring (call it from the wall thread only).
    pub fn dump_here() -> String {
        RING.with(|r| {
            IDX.with(|i| {
                let a = r.get();
                let total = i.get();
                let n = (total as usize).min(N);
                if n == 0 {
                    return "(empty)".to_string();
                }
                let start = (total as usize).wrapping_sub(n) % N;
                let mut s = String::new();
                for k in 0..n {
                    let e = a[(start + k) % N];
                    s.push_str(&format!(
                        " [{}/{}] slot={:#x} hr={:#x} out={:#x} t_ms={}",
                        k + 1,
                        n,
                        e.slot,
                        e.hr,
                        e.out_val,
                        e.t_ms
                    ));
                }
                s
            })
        })
    }
}

/// H2: process-wide ring of the last GPU-relevant events, sampled by the device-loss watchdog.
/// DIAG-cold: nothing is recorded unless `RTC_DIAG_DEV_WATCH=1`. No file I/O on the GPU path.
pub mod gpu_ring {
    use std::sync::atomic::{AtomicUsize, Ordering::Relaxed};
    use std::sync::{Mutex, OnceLock};

    pub const N: usize = 16;
    #[derive(Clone, Copy)]
    struct Ent {
        tag: u8, // 1=EXEC, 2=SIG, 3=WAIT, 4=FALLBACK, 5=SUBST
        t_ms: u64,
        tid: u32,
        a: u64,
        b: u64,
    }
    const ZERO: Ent = Ent { tag: 0, t_ms: 0, tid: 0, a: 0, b: 0 };
    static RING: Mutex<[Ent; N]> = Mutex::new([ZERO; N]);
    static IDX: AtomicUsize = AtomicUsize::new(0);

    pub fn on() -> bool {
        static F: OnceLock<bool> = OnceLock::new();
        *F.get_or_init(|| {
            matches!(std::env::var("RTC_DIAG_DEV_WATCH").ok().as_deref(), Some("1"))
        })
    }

    fn push(tag: u8, a: u64, b: u64) {
        if !on() {
            return;
        }
        let tid = crate::typed_common::current_tid();
        let e = Ent { tag, t_ms: crate::typed_common::tick_ms(), tid, a, b };
        if let Ok(mut g) = RING.lock() {
            // Fence signals are frequent; coalesce a burst into one summary entry so EXEC and
            // fallback/PSO events are not pushed out of the 16-slot window before a loss.
            let total = IDX.load(Relaxed);
            if (tag == 2 || tag == 3 || tag == 5) && total != 0 {
                let last = &mut g[(total - 1) % N];
                if last.tag == tag && last.tid == tid {
                    // For SUBST, `a` becomes the newest PSO pointer and `b` is the burst count.
                    last.a = a;
                    last.b = last.b.saturating_add(1);
                    last.t_ms = e.t_ms;
                    return;
                }
            }
            let k = IDX.fetch_add(1, Relaxed) % N;
            g[k] = e;
        }
    }

    pub fn note_exec(count: u32, first_list: usize) {
        push(1, count as u64, first_list as u64);
    }
    pub fn note_signal(value: u64) {
        push(2, value, 0);
    }
    pub fn note_wait(value: u64) {
        push(3, value, 0);
    }
    pub fn note_fallback(res: usize, gpu_va: u64) {
        push(4, res as u64, gpu_va);
    }
    pub fn note_subst(pso: usize, _size: usize) {
        push(5, pso as u64, 1);
    }

    pub fn dump() -> String {
        let Ok(g) = RING.try_lock() else { return "(busy)".to_string() };
        let total = IDX.load(Relaxed);
        let n = total.min(N);
        if n == 0 {
            return "(empty)".to_string();
        }
        let start = total.saturating_sub(n) % N;
        let mut s = String::new();
        for k in 0..n {
            let e = g[(start + k) % N];
            let name = match e.tag {
                1 => "EXEC",
                2 => "SIG",
                3 => "WAIT",
                4 => "FALLBACK",
                5 => "SUBST",
                _ => "?",
            };
            s.push_str(&format!(
                " [{name} t_ms={} tid={} a={:#x} b={:#x}]",
                e.t_ms, e.tid, e.a, e.b
            ));
        }
        s
    }
}

/// J3a: dedicated process-wide ring of forwarded PC submits. The shared GPU ring above
/// coalesces SIG/WAIT/SUBST and has only 16 slots, so an EXEC can be evicted before DEVLOST.
/// This ring stores every submit with a monotonic sequence at the same DIAG-cold gate.
/// No file I/O on the GPU path; the only new hot-path work is one ring write per submit.
pub mod exec_ring {
    use std::sync::atomic::{AtomicU64, Ordering::Relaxed};
    use std::sync::Mutex;

    pub const N: usize = 64;
    #[derive(Clone, Copy)]
    struct E {
        seq: u64,
        t_ms: u64,
        tid: u32,
        count: u32,
        first_list: usize,
    }
    const Z: E = E { seq: 0, t_ms: 0, tid: 0, count: 0, first_list: 0 };
    static R: Mutex<[E; N]> = Mutex::new([Z; N]);
    static SEQ: AtomicU64 = AtomicU64::new(0);

    fn record(count: u32, first_list: usize, t_ms: u64, tid: u32) {
        let seq = SEQ.fetch_add(1, Relaxed);
        let e = E { seq, t_ms, tid, count, first_list };
        if let Ok(mut g) = R.lock() {
            g[seq as usize % N] = e;
        }
    }

    pub fn note(count: u32, first_list: usize) {
        if !super::gpu_ring::on() {
            return;
        }
        record(
            count,
            first_list,
            crate::typed_common::tick_ms(),
            crate::typed_common::current_tid(),
        );
    }

    pub fn dump() -> String {
        let Ok(g) = R.try_lock() else { return "(busy)".to_string() };
        let total = SEQ.load(Relaxed);
        if total == 0 {
            return "(empty)".to_string();
        }
        let n = total.min(N as u64);
        let start = total - n;
        let mut s = format!("total={total}");
        for k in start..total {
            let e = g[k as usize % N];
            s.push_str(&format!(
                " [EXEC#{} t_ms={} tid={} count={} list={:#x}]",
                e.seq, e.t_ms, e.tid, e.count, e.first_list
            ));
        }
        s
    }

    #[cfg(test)]
    mod tests {
        use super::*;

        #[test]
        fn keeps_last_n_submits_in_monotonic_order() {
            let base = SEQ.load(Relaxed);
            for i in 0..(N as u64 + 3) {
                record(1, 0x1000 + i as usize, 100 + i, 7);
            }
            let s = dump();
            let entries: Vec<&str> = s.split("[EXEC#").skip(1).collect();
            assert_eq!(entries.len(), N);
            assert!(entries[0].starts_with(&format!("{} ", base + 3)));
            assert!(entries[N - 1].starts_with(&format!("{} ", base + N as u64 + 2)));
            assert!(s.contains(&format!("total={}", base + N as u64 + 3)));
        }
    }
}

/// B2: called from `diag_veh` at the wall int3 (gfx_x only).
pub fn pso_thread_dump() -> String {
    pso_thread::dump_here()
}

/// B2: the create-family slots whose outcome is worth recording per thread.
pub fn pso_thread_tracked(slot: usize) -> bool {
    matches!(slot, 10 | 11 | 25 | 57 | 62 | 67 | 86 | 108 | 127 | 133)
}

fn fmt_guid(g: &Guid) -> String {
    format!(
        "{{{:08x}-{:04x}-{:04x}-{:02x}{:02x}-{:02x}{:02x}{:02x}{:02x}{:02x}{:02x}}}",
        g.d1, g.d2, g.d3, g.d4[0], g.d4[1], g.d4[2], g.d4[3], g.d4[4], g.d4[5], g.d4[6], g.d4[7]
    )
}

unsafe fn guid_at(p: usize) -> Option<String> {
    if p == 0 || !readable(p, 16) {
        return None;
    }
    Some(fmt_guid(&*(p as *const Guid)))
}

fn riid_index(slot: usize) -> Option<usize> {
    match slot {
        8 | 9 | 14 => Some(2),
        36 => Some(3),
        _ => None,
    }
}

extern "system" fn log_call(slot: u32, a0: usize, a1: usize, a2: usize, a3: usize) {
    let s = slot as usize;
    // J1: atomics-only ring note (DIAG, default OFF); never changes this call's result.
    pc_ring_note(slot, a0, a1, a2, a3);
    let n = CALLS.fetch_add(1, Relaxed) + 1;
    let name = NAMES.get(s).copied().unwrap_or("?");
    let w = WRAPPER.load(Relaxed);
    if SRET_SLOTS.contains(&s) {
        dlog!(
            "DEV slot={:#x} off={:#x} {} (#{}) SRET rcx={:#x} rdx={:#x} r8={:#x} r9={:#x} | rcx_is_wrapper={} rdx_is_wrapper={}",
            s, s * 8, name, n, a0, a1, a2, a3, a0 == w, a1 == w
        );
    } else {
        dlog!(
            "DEV slot={:#x} off={:#x} {} (#{}) rcx={:#x} rdx={:#x} r8={:#x} r9={:#x} | rcx_is_wrapper={}",
            s, s * 8, name, n, a0, a1, a2, a3, a0 == w
        );
        if let Some(i) = riid_index(s) {
            let p = [a0, a1, a2, a3][i];
            if let Some(g) = unsafe { guid_at(p) } {
                dlog!("DEV slot={:#x} riid={}", s, g);
            }
        }
    }
}

fn flag_is_on(v: Option<&str>) -> bool {
    v == Some("1")
}

fn env_flag(names: &[&str]) -> bool {
    names.iter().any(|n| flag_is_on(std::env::var(n).ok().as_deref()))
}

/// P-0061 DIAG (default OFF): keep a small lock-free ring of PSO-creation-family
/// returns so the VEH can print them ONCE at the title's int3. A per-call log line
/// was measured to perturb timing (82 723 lines moved the wall), so the hot path
/// writes only atomics. No return value or out-parameter is changed here.
pub fn diag_pso_create() -> bool {
    static FLAG: OnceLock<bool> = OnceLock::new();
    *FLAG.get_or_init(|| env_flag(&["RTC_DIAG_PSO_CREATE"]))
}

const PSO_RING_LEN: usize = 8;
const PSO_WORDS: usize = 4; // slot, hr, out_arg, out_value

struct PsoDiagRing {
    words: Box<[AtomicUsize]>,
    seq: AtomicUsize,
}

static PSO_DIAG: OnceLock<PsoDiagRing> = OnceLock::new();
static PSO86_CALLS: AtomicUsize = AtomicUsize::new(0);
static PSO57_CALLS: AtomicUsize = AtomicUsize::new(0);

fn pso_diag_ring() -> &'static PsoDiagRing {
    PSO_DIAG.get_or_init(|| PsoDiagRing {
        words: (0..PSO_RING_LEN * PSO_WORDS)
            .map(|_| AtomicUsize::new(0))
            .collect(),
        seq: AtomicUsize::new(0),
    })
}

fn pso_diag_note(slot: usize, hr: u32, out_arg: u64, out_val: u64) {
    let r = pso_diag_ring();
    let n = r.seq.fetch_add(1, Relaxed);
    let base = (n % PSO_RING_LEN) * PSO_WORDS;
    r.words[base].store(slot, Relaxed);
    r.words[base + 1].store(hr as usize, Relaxed);
    r.words[base + 2].store(out_arg as usize, Relaxed);
    r.words[base + 3].store(out_val as usize, Relaxed);
    if slot == 86 {
        PSO86_CALLS.fetch_add(1, Relaxed);
    } else if slot == 57 {
        PSO57_CALLS.fetch_add(1, Relaxed);
    }
}

/// Called once from the VEH at `IMG+0x5707b8c` with the diagnostic flag on.
pub fn diag_dump_pso_ring() -> String {
    let Some(r) = PSO_DIAG.get() else {
        return "PSO DIAG no calls recorded".to_string();
    };
    let seq = r.seq.load(Relaxed);
    let mut s = format!(
        "PSO DIAG count={seq} slot86={} slot57={} recent(last first):",
        PSO86_CALLS.load(Relaxed),
        PSO57_CALLS.load(Relaxed)
    );
    for k in 0..PSO_RING_LEN {
        let base = ((seq + PSO_RING_LEN - 1 - k) % PSO_RING_LEN) * PSO_WORDS;
        s.push_str(&format!(
            " [slot={} hr={:#x} out_arg={:#x} out={:#x}]",
            r.words[base].load(Relaxed),
            r.words[base + 1].load(Relaxed) as u32,
            r.words[base + 2].load(Relaxed),
            r.words[base + 3].load(Relaxed)
        ));
    }
    s
}

/// J1: DIAG-hot (default OFF, NEVER in the production stack). Lock-free ring of the last
/// 1024 PC device calls, written with atomics only inside `log_call`; no I/O, no return or
/// out-parameter is touched. Dumped ONCE at `DEVLOST` and at the wall, so the hot-path cost
/// is a few atomic stores. The existing `log_call` dlog! already dominates that cost.
pub fn pc_ring_enabled() -> bool {
    static F: OnceLock<bool> = OnceLock::new();
    *F.get_or_init(|| env_flag(&["RTC_DIAG_PC_RING"]))
}

const PC_RING_LEN: usize = 8192;
const PC_CREATE_RING_LEN: usize = 512;
const PC_DESC_BYTES: usize = 64;
const PC_WORDS: usize = 7; // encoded slot, a0, a1, a2, a3, t_ms, ret (J6: HRESULT, sentinel = pending)
const PC_RET_PENDING: usize = 0xFFFF_FFFF;
const OBJ_SLOT_FLAG: usize = 0x8000_0000;

struct PcRing {
    words: Box<[AtomicUsize]>,
    seq: AtomicUsize,
}

static PC_RING: OnceLock<PcRing> = OnceLock::new();
static PC_CREATE_RING: OnceLock<PcRing> = OnceLock::new();
/// J9g diagnostic: devwatch poller freezes both rings on the first device-loss
/// flip so the dump tail is the calls just before removal, not the post-loss flood.
static PC_RING_FROZEN: std::sync::atomic::AtomicBool = std::sync::atomic::AtomicBool::new(false);

fn pc_ring_new(len: usize) -> PcRing {
    PcRing {
        words: (0..len * PC_WORDS)
            .map(|_| AtomicUsize::new(0))
            .collect::<Vec<_>>()
            .into_boxed_slice(),
        seq: AtomicUsize::new(0),
    }
}

fn pc_ring() -> &'static PcRing {
    PC_RING.get_or_init(|| pc_ring_new(PC_RING_LEN))
}

fn pc_create_ring() -> &'static PcRing {
    PC_CREATE_RING.get_or_init(|| pc_ring_new(PC_CREATE_RING_LEN))
}

static PC_CREATE_DESC: OnceLock<Box<[AtomicU8]>> = OnceLock::new();

fn pc_create_desc() -> &'static Box<[AtomicU8]> {
    PC_CREATE_DESC.get_or_init(|| {
        (0..PC_CREATE_RING_LEN * PC_DESC_BYTES)
            .map(|_| AtomicU8::new(0))
            .collect::<Vec<_>>()
            .into_boxed_slice()
    })
}

/// `objwrap` uses the high bit to distinguish object-kind slots from device slots.
pub fn pc_ring_obj_slot(kind: u32, slot: u32) -> u32 {
    (OBJ_SLOT_FLAG | (((kind as usize) & 0xff) << 16) | ((slot as usize) & 0xffff)) as u32
}

fn pc_ring_label(raw: usize) -> String {
    if raw & OBJ_SLOT_FLAG != 0 {
        format!("OBJ{}({:#x})", (raw >> 16) & 0xff, raw & 0xffff)
    } else {
        format!("DEV({:#x})", raw)
    }
}

fn pc_ring_write(r: &PcRing, len: usize, slot: u32, a0: usize, a1: usize, a2: usize, a3: usize) -> usize {
    let k = r.seq.fetch_add(1, Relaxed) % len;
    if PC_RING_FROZEN.load(Relaxed) {
        return k;
    }
    let b = k * PC_WORDS;
    let words = [slot as usize, a0, a1, a2, a3, crate::typed_common::tick_ms() as usize, PC_RET_PENDING];
    for (i, w) in words.iter().enumerate() {
        r.words[b + i].store(*w, Relaxed);
    }
    k
}

/// J6 checked-create ledger (reference §4.5 analogue): successful resource
/// creates add their `alloc_info` size here; dumped with the create ring at
/// DEVLOST. Gated by the same pc_ring flag — zero cost when the ring is off.
static LEDGER_OK_BYTES: std::sync::atomic::AtomicU64 = std::sync::atomic::AtomicU64::new(0);
static LEDGER_OK_COUNT: std::sync::atomic::AtomicU64 = std::sync::atomic::AtomicU64::new(0);

fn ledger_note_success(desc: *const u8) {
    if !pc_ring_enabled() {
        return;
    }
    if let Some(d) = unsafe { crate::alloc_info::ResourceDesc::read(desc) } {
        if let Some(info) = crate::alloc_info::for_desc(&d) {
            if info.size != crate::alloc_info::FAILED.size {
                LEDGER_OK_BYTES.fetch_add(info.size, Relaxed);
                LEDGER_OK_COUNT.fetch_add(1, Relaxed);
            }
        }
    }
}

/// Fill the HRESULT word of a create-ring entry (override wrappers, J6).
fn pc_ring_fill_ret(k: usize, hr: i32) {
    if k == usize::MAX {
        return;
    }
    if let Some(r) = PC_CREATE_RING.get() {
        r.words[k * PC_WORDS + 6].store(hr as u32 as usize, Relaxed);
    }
}

/// Returns the create-ring index for `pc_ring_fill_ret`, or `usize::MAX` when
/// the ring is off / the slot is not a desc-carrying create.
/// J8: buffer-SRV views ending past ~4 GiB remove the device on the inbox
/// runtime (reference byteviews.rs MEASURED; our ds2048/byteview probes
/// confirmed the boundary end<=0xFFFFFFC0 on this machine). Capture-only
/// here: count + last-hit snapshot, dumped with the create ring.
static UAV_BUF_COUNT: AtomicUsize = AtomicUsize::new(0);
static SRVBUF_RING: [AtomicU32; 32 * 8] = [const { AtomicU32::new(0) }; 32 * 8];
static SRVBUF_RING_SEQ: AtomicUsize = AtomicUsize::new(0);
static SRV_BUF_NUM0_BIGSIZE: AtomicU64 = AtomicU64::new(0);
static SRV_BUF_NUM0: AtomicUsize = AtomicUsize::new(0);
static SRV_BUF_NUM0_MAXFE: AtomicU64 = AtomicU64::new(0);
static SRV_BUF_COUNT: AtomicUsize = AtomicUsize::new(0);
static SRV_TEX_COUNT: AtomicUsize = AtomicUsize::new(0);
static SRV4G_COUNT: AtomicUsize = AtomicUsize::new(0);
static SRV4G_MAX_END: AtomicU64 = AtomicU64::new(0);
static SRV4G_LAST: [AtomicU32; 10] = [const { AtomicU32::new(0) }; 10];

static UAVDESC_SEEN: AtomicUsize = AtomicUsize::new(0);
static UAVDESC_READFAIL: AtomicUsize = AtomicUsize::new(0);
static UAVDESC_RING: [AtomicU32; 32 * 13] = [const { AtomicU32::new(0) }; 32 * 13];
static UAVDESC_SEQ: AtomicUsize = AtomicUsize::new(0);

fn srv4g_note(slot: u32, a1: usize, a2: usize) {
    if slot != 0x13 && slot != 0x12 {
        return;
    }
    if slot == 0x13 {
        UAVDESC_SEEN.fetch_add(1, Relaxed);
        if a2 == 0 || !readable(a2, 48) {
            UAVDESC_READFAIL.fetch_add(1, Relaxed);
        }
    }
    if slot == 0x13 && a2 != 0 && readable(a2, 48) {
        let k = UAVDESC_SEQ.fetch_add(1, Relaxed) % 32;
        let b = k * 13;
        for i in 0..12 {
            UAVDESC_RING[b + i].store(unsafe { *((a2 + i * 4) as *const u32) }, Relaxed);
        }
        UAVDESC_RING[b + 12].store(crate::typed_common::tick_ms() as u32, Relaxed);
    }
    let need = if slot == 0x13 { 44 } else { 40 };
    if a2 == 0 || !readable(a2, need) {
        return;
    }
    let w = |off: usize| unsafe { *((a2 + off) as *const u32) };
    let (fmt, dim) = (w(0), w(4));
    if dim == 1 {
        if slot == 0x13 {
            UAV_BUF_COUNT.fetch_add(1, Relaxed);
        } else {
            SRV_BUF_COUNT.fetch_add(1, Relaxed);
        }
    } else {
        if slot == 0x12 {
            SRV_TEX_COUNT.fetch_add(1, Relaxed);
        }
        return;
    }
    let fe = unsafe { *((a2 + 16) as *const u64) };
    let (num, stride) = (w(24), w(28));
    if slot == 0x12 {
        // J8: ring of the last 32 buffer-SRV descs (fmt, fe_lo, fe_hi, num, stride, flags, t).
        let k = SRVBUF_RING_SEQ.fetch_add(1, Relaxed) % 32;
        let b = k * 8;
        SRVBUF_RING[b].store(fmt, Relaxed);
        SRVBUF_RING[b + 1].store(fe as u32, Relaxed);
        SRVBUF_RING[b + 2].store((fe >> 32) as u32, Relaxed);
        SRVBUF_RING[b + 3].store(num, Relaxed);
        SRVBUF_RING[b + 4].store(stride, Relaxed);
        SRVBUF_RING[b + 5].store(w(32), Relaxed);
        SRVBUF_RING[b + 6].store(crate::typed_common::tick_ms() as u32, Relaxed);
        SRVBUF_RING[b + 7].store(a1 as u32, Relaxed);
    }
    let elem: u64 = if stride != 0 {
        stride as u64
    } else {
        match crate::alloc_info::texel_block_ex(fmt, true) {
            Some((b, bw, bh)) if bw * bh > 0 => b / (bw * bh),
            _ => return,
        }
    };
    if elem == 0 {
        return;
    }
    if num == 0 {
        // NumElements=0 means "to end of buffer" — effective end is the
        // resource size, which a view past 4 GiB would exceed on big buffers.
        SRV_BUF_NUM0.fetch_add(1, Relaxed);
        SRV_BUF_NUM0_MAXFE.fetch_max(fe, Relaxed);
        crate::typed_common::trace_try(&format!(
            "SRVBUF0 fmt={fmt} stride={stride} fe={fe} res={a1:#x} t_ms={}",
            crate::typed_common::tick_ms()
        ));
        // Resource size via PC GetDesc (slot 10, repo-measured core numbering:
        // Map=8, Unmap=9, GetDesc=10, GetGPUVA=11). Width @16 = byte size.
        if a1 != 0 && readable(a1, 8) {
            let vt = unsafe { *(a1 as *const *const usize) };
            if !vt.is_null() && readable(vt as usize, 11 * 8) {
                let gd: unsafe extern "system" fn(*mut c_void, *mut u8) =
                    unsafe { core::mem::transmute(*vt.add(10)) };
                let mut dbuf = [0u8; 56];
                unsafe { gd(a1 as *mut c_void, dbuf.as_mut_ptr()) };
                let size = u64::from_le_bytes(dbuf[16..24].try_into().unwrap());
                crate::typed_common::trace_try(&format!(
                    "SRVBUF0 fmt={fmt} stride={stride} fe={fe} size={size:#x} res={a1:#x} t_ms={}",
                    crate::typed_common::tick_ms()
                ));
                if size > 0xFFFF_FFC0 {
                    SRV4G_COUNT.fetch_add(1, Relaxed);
                    SRV4G_MAX_END.fetch_max(size, Relaxed);
                    for i in 0..10 {
                        SRV4G_LAST[i].store(w(i * 4), Relaxed);
                    }
                    SRV_BUF_NUM0_BIGSIZE.store(size, Relaxed);
                }
            }
        }
        return;
    }
    let end = (fe as u128 + num as u128) * elem as u128;
    if end > 0xFFFF_FFC0 {
        SRV4G_COUNT.fetch_add(1, Relaxed);
        let e = end.min(u64::MAX as u128) as u64;
        SRV4G_MAX_END.fetch_max(e, Relaxed);
        for i in 0..10 {
            SRV4G_LAST[i].store(w(i * 4), Relaxed);
        }
    }
}

pub fn pc_ring_note(slot: u32, a0: usize, a1: usize, a2: usize, a3: usize) -> usize {
    if !pc_ring_enabled() {
        return usize::MAX;
    }
    srv4g_note(slot, a1, a2);
    pc_ring_write(pc_ring(), PC_RING_LEN, slot, a0, a1, a2, a3);
    // A view flood (0x12/0x13) pushes 1000+ entries within one millisecond and can evict
    // every resource create from the 1024 ring. Keep creates in their own small ring.
    if let Some((i, len)) = pc_ring_desc_at(slot as usize) {
        let k = pc_ring_write(pc_create_ring(), PC_CREATE_RING_LEN, slot, a0, a1, a2, a3);
        // The title's desc pointer is stack memory and is overwritten long before DEVLOST.
        // Copy the bytes at CALL time; a dump-time read returned all zeros (MEASURED j1-pcring4).
        let p = [a0, a1, a2, a3][i];
        let ok = readable(p, len);
        let snap = pc_create_desc();
        let base = k * PC_DESC_BYTES;
        for j in 0..PC_DESC_BYTES {
            let v = if ok && j < len {
                unsafe { *((p + j) as *const u8) }
            } else {
                0
            };
            snap[base + j].store(v, Relaxed);
        }
        return k;
    }
    usize::MAX
}

/// Known desc pointer positions in the four forwarded registers (MEASURED slot contracts).
fn pc_ring_desc_at(slot: usize) -> Option<(usize, usize)> {
    match slot {
        0x1b | 0x7f => Some((3, 56)), // CreateCommittedResource / CreateCommittedResource3
        0x1c => Some((1, 20)),        // CreateHeap
        0x0e => Some((1, 24)),        // CreateDescriptorHeap
        0x85 => Some((2, 56)),        // CreatePlacedResourceX1
        0x12 => Some((2, 40)),        // CreateShaderResourceView (J8: snapshot for 4GiB-rule diagnosis)
        0x13 => Some((2, 48)),        // CreateUnorderedAccessView (J8: snapshot)
        _ => None,
    }
}

/// Cold dump: last `n` entries (newest last) plus a read-only desc hex for create-family calls.
pub fn pc_ring_dump(n: usize) -> String {
    let Some(r) = PC_RING.get() else {
        return "no calls recorded".to_string();
    };
    let total = r.seq.load(Relaxed);
    let start = total.saturating_sub(n.min(PC_RING_LEN));
    let mut s = format!("count={total} last[{start}..{total}]:");
    for k in start..total {
        let b = (k % PC_RING_LEN) * PC_WORDS;
        let raw = r.words[b].load(Relaxed);
        let w = [
            r.words[b + 1].load(Relaxed),
            r.words[b + 2].load(Relaxed),
            r.words[b + 3].load(Relaxed),
            r.words[b + 4].load(Relaxed),
        ];
        let t = r.words[b + 5].load(Relaxed);
        s.push_str(&format!(
            " [{} a0={:#x} a1={:#x} a2={:#x} a3={:#x} t={}]",
            pc_ring_label(raw), w[0], w[1], w[2], w[3], t
        ));
        let slot = raw & 0xffff;
        if raw & OBJ_SLOT_FLAG == 0 {
            if let Some((i, len)) = pc_ring_desc_at(slot) {
                let p = w[i];
                if readable(p, len) {
                    s.push_str(&format!(" desc={}", hex(unsafe {
                        core::slice::from_raw_parts(p as *const u8, len)
                    })));
                }
            }
        }
    }
    s
}

/// Dedicated create-family ring: a 0x12/0x13 view flood cannot evict these entries.
pub fn pc_create_ring_dump() -> String {
    let Some(r) = PC_CREATE_RING.get() else {
        return "no creates recorded".to_string();
    };
    let total = r.seq.load(Relaxed);
    let start = total.saturating_sub(PC_CREATE_RING_LEN);
    let mut s = format!("count={total} last[{start}..{total}]:");
    for k in start..total {
        let b = (k % PC_CREATE_RING_LEN) * PC_WORDS;
        let raw = r.words[b].load(Relaxed);
        let slot = raw & 0xffff;
        let w = [
            r.words[b + 1].load(Relaxed),
            r.words[b + 2].load(Relaxed),
            r.words[b + 3].load(Relaxed),
            r.words[b + 4].load(Relaxed),
        ];
        let t = r.words[b + 5].load(Relaxed);
        let ret = r.words[b + 6].load(Relaxed);
        let ret_s = if ret == PC_RET_PENDING {
            "pending".to_string()
        } else {
            format!("{ret:#x}")
        };
        s.push_str(&format!(
            " [{} a0={:#x} a1={:#x} a2={:#x} a3={:#x} t={} ret={}]",
            pc_ring_label(raw), w[0], w[1], w[2], w[3], t, ret_s
        ));
        if let Some((_, len)) = pc_ring_desc_at(slot) {
            let snap = pc_create_desc();
            let base = (k % PC_CREATE_RING_LEN) * PC_DESC_BYTES;
            let bytes: Vec<u8> = (0..len).map(|j| snap[base + j].load(Relaxed)).collect();
            s.push_str(&format!(" desc={}", hex(&bytes)));
        }
    }
    {
        // J8: last buffer-SRV descs (fmt, fe, num, stride, flags, t) oldest first.
        let total = SRVBUF_RING_SEQ.load(Relaxed);
        let start = total.saturating_sub(32);
        let mut entries: Vec<String> = Vec::new();
        for k in start..total {
            let b = (k % 32) * 8;
            let g = |i: usize| SRVBUF_RING[b + i].load(Relaxed);
            let fe = g(1) as u64 | ((g(2) as u64) << 32);
            entries.push(format!(
                "(fmt={} fe={} num={} stride={} flags={:#x} t={})",
                g(0),
                fe,
                g(3),
                g(4),
                g(5),
                g(6)
            ));
        }
        s.push_str(&format!(" srvbuf_last=[{}]", entries.join(" ")));
    }
    {
        let total = UAVDESC_SEQ.load(Relaxed);
        let start = total.saturating_sub(32);
        let mut entries: Vec<String> = Vec::new();
        for k in start..total {
            let b = (k % 32) * 13;
            let words: Vec<String> = (0..12).map(|i| format!("{:x}", UAVDESC_RING[b + i].load(Relaxed))).collect();
            entries.push(format!("{}@{}", words.join(","), UAVDESC_RING[b + 12].load(Relaxed)));
        }
        s.push_str(&format!(
            " uavdescs=[{}] uav_seen={} uav_readfail={}",
            entries.join(" "),
            UAVDESC_SEEN.load(Relaxed),
            UAVDESC_READFAIL.load(Relaxed)
        ));
    }
    s.push_str(&format!(
        " ledger_ok_count={} ledger_ok_bytes={:#x} srv_buf={} srv_tex={} uav_buf={} srv_buf_num0={} srv_buf_num0_bigsize={:#x} srv4g_count={} srv4g_max_end={:#x} srv4g_last_desc={:x?}",
        LEDGER_OK_COUNT.load(Relaxed),
        LEDGER_OK_BYTES.load(Relaxed),
        SRV_BUF_COUNT.load(Relaxed),
        SRV_TEX_COUNT.load(Relaxed),
        UAV_BUF_COUNT.load(Relaxed),
        SRV_BUF_NUM0.load(Relaxed),
        SRV_BUF_NUM0_BIGSIZE.load(Relaxed),
        SRV4G_COUNT.load(Relaxed),
        SRV4G_MAX_END.load(Relaxed),
        SRV4G_LAST.iter().map(|a| a.load(Relaxed)).collect::<Vec<_>>()
    ));
    s
}

#[cfg(test)]
mod pc_ring_tests {
    use super::{
        pc_create_ring, pc_ring_desc_at, pc_ring_fill_ret, pc_ring_label, pc_ring_new, pc_ring_obj_slot,
        pc_ring_write, PC_CREATE_RING_LEN, PC_RET_PENDING, PC_WORDS, OBJ_SLOT_FLAG,
    };

    #[test]
    fn create_ring_ret_starts_pending_and_fills() {
        let r = pc_create_ring();
        let k = pc_ring_write(r, PC_CREATE_RING_LEN, 0x85, 1, 2, 3, 4);
        assert_eq!(r.words[k * PC_WORDS + 6].load(std::sync::atomic::Ordering::Relaxed), PC_RET_PENDING);
        pc_ring_fill_ret(k, 0x8007_0057u32 as i32);
        assert_eq!(
            r.words[k * PC_WORDS + 6].load(std::sync::atomic::Ordering::Relaxed),
            0x8007_0057usize
        );
        pc_ring_fill_ret(usize::MAX, 0); // no-op, must not panic
        let _ = pc_ring_new(4);
    }

    #[test]
    fn object_slots_are_distinguished_from_device_slots() {
        let enc = pc_ring_obj_slot(2, 0x12) as usize;
        assert_ne!(enc & OBJ_SLOT_FLAG, 0);
        assert_eq!(pc_ring_label(enc), "OBJ2(0x12)");
        assert_eq!(pc_ring_label(0x85), "DEV(0x85)");
    }

    #[test]
    fn create_desc_argument_positions_match_the_forwarded_registers() {
        assert_eq!(pc_ring_desc_at(0x1b), Some((3, 56)));
        assert_eq!(pc_ring_desc_at(0x1c), Some((1, 20)));
        assert_eq!(pc_ring_desc_at(0x85), Some((2, 56)));
        assert_eq!(pc_ring_desc_at(0x0a), None);
    }
}

/// E2: DIAG-cold, read-only dump of the title's deferred-release state at `IMG+0x2474606`.
/// `RTC_DIAG_DRAIN_CTX` gates it; it fires once from the VEH and never calls a title method.
pub fn drain_ctx_enabled() -> bool {
    static F: OnceLock<bool> = OnceLock::new();
    *F.get_or_init(|| env_flag(&["RTC_DIAG_DRAIN_CTX"]))
}

/// F2: DIAG-cold, default OFF. Logs only a `u64::MAX` write into a fence mirror.
pub fn fence_trace_enabled() -> bool {
    static F: OnceLock<bool> = OnceLock::new();
    *F.get_or_init(|| env_flag(&["RTC_DIAG_FENCE_TRACE"]))
}

unsafe fn drain_rd64(a: usize) -> u64 {
    if readable(a, 8) {
        unsafe { *(a as *const u64) }
    } else {
        u64::MAX
    }
}

/// E2/E3: name the ring object, the E1 tagged bucket/verified object, the slot-12 result in `rdi`
/// and our own recent releases on this thread. READ ONLY вЂ” no slot call, no image write.
pub unsafe fn dump_drain_ctx(img: usize, tid: u32, slot12_result: usize) {
    use crate::typed_common::trace_try;
    let rd = |a: usize| unsafe { drain_rd64(a) };
    let owner = |p: u64| -> String {
        if p == 0 || p == u64::MAX { "-".to_string() }
        else { crate::diag_veh::module_basename(p as usize) }
    };
    let ridx = rd(img + 0x75ddb74) as u32;
    let widx = rd(img + 0x75ddb78) as u32;
    trace_try(&format!("DRAIN tid={tid} ring ridx={ridx} widx={widx}"));
    for k in 0..2 {
        let obj = rd(img + 0x75ddb60 + k * 8);
        if obj == 0 || obj == u64::MAX {
            continue;
        }
        let vt = rd(obj as usize);
        let s12 = if vt == u64::MAX { u64::MAX } else { rd(vt as usize + 0x60) };
        trace_try(&format!(
            "DRAIN ring[{k}] obj={obj:#x} vt={vt:#x} owner={} slot12fn={s12:#x} slot12_owner={}",
            owner(vt), owner(s12)
        ));
        // E1: the helper verifies [bucket[tag]+0x10], not the ring pointer itself.
        let tag = ((obj >> 0x38) & 7) as usize;
        let bucket = rd(img + 0x68929d0 + tag * 8);
        let verified = if bucket == 0 || bucket == u64::MAX { 0 } else { rd(bucket as usize + 0x10) };
        let vvt = if verified == 0 { 0 } else { rd(verified as usize) };
        let vs12 = if vvt == 0 || vvt == u64::MAX { u64::MAX } else { rd(vvt as usize + 0x60) };
        trace_try(&format!(
            "DRAIN ring[{k}] tag={tag:#x} bucket={bucket:#x} verified={verified:#x} \
             verified_vt={vvt:#x} owner={} verified_slot12={vs12:#x} slot12_owner={}",
            owner(vvt), owner(vs12)
        ));
        if k == 0 && verified != 0 && verified != u64::MAX {
            let base = unsafe { GetModuleHandleW(UTF16_D3D12XS.as_ptr()) } as usize;
            let rva = if base != 0 { vs12.wrapping_sub(base as u64) } else { u64::MAX };
            // ObjWrap bookkeeping: vtbl +0, real +8, refs +0x10, freed +0x14, magic +0x18, aux +0x30.
            let magic = rd(verified as usize + 0x18);
            let real = rd(verified as usize + 0x08);
            let aux = rd(verified as usize + 0x30);
            let real_vt = if real == 0 || real == u64::MAX { 0 } else { rd(real as usize) };
            trace_try(&format!(
                "F2 verified={verified:#x} module_base={base:#x} slot12_rva={rva:#x} \
                 magic={magic:#x} kind={} real={real:#x} real_vt={real_vt:#x} real_owner={} \
                 aux={aux:#x} mirror={:#x}",
                magic & 0xFF,
                owner(real_vt),
                if aux == 0 || aux == u64::MAX { u64::MAX } else { rd(aux as usize) }
            ));
        }
        let words: Vec<String> = [0usize, 0x08, 0x10, 0x18, 0x20]
            .iter()
            .map(|off| format!("+{off:#x}={:#x}", rd(obj as usize + off)))
            .collect();
        trace_try(&format!("DRAIN ring[{k}] obj_words:{}", words.join(" ")));
    }
    if slot12_result != 0 && slot12_result != usize::MAX {
        trace_try(&format!(
            "DRAIN slot12_result rdi={slot12_result:#x} owner={} [rdi]={:#x} [rdi+8]={:#x} [rdi+0x10]={:#x}",
            owner(slot12_result as u64),
            rd(slot12_result),
            rd(slot12_result + 8),
            rd(slot12_result + 0x10)
        ));
    }
    let tidx = (rd(img + 0x75d5b50) as u32) & 0xfff;
    let tobj = rd(img + 0x75d5b60 + tidx as usize * 8);
    trace_try(&format!(
        "DRAIN table idx={tidx:#x} obj={tobj:#x} owner={}",
        owner(if tobj == 0 { 0 } else { rd(tobj as usize) })
    ));
    trace_try(&format!("DRAIN releases:[{}]", crate::objwrap::release_ring_dump()));
}

/// P-0028: log the EFFECTIVE RTC_ environment at device creation, so the actual flag
/// stack (not the REPORTED one) is on record before the first crash.
fn dump_effective_flags() {
    let mut v: Vec<(String, String)> = std::env::vars()
        .filter(|(k, _)| k.starts_with("RTC_"))
        .collect();
    v.sort();
    let mut hash: u64 = 0xcbf2_9ce4_8422_2325;
    for (k, val) in &v {
        for b in k.bytes().chain(val.bytes()) {
            hash ^= b as u64;
            hash = hash.wrapping_mul(0x100000001b3);
        }
        dlog!("CFG {k}={val}");
    }
    dlog!("CFG fingerprint={hash:#x} count={}", v.len());
}

fn slot85_impl_enabled() -> bool {
    static FLAG: OnceLock<bool> = OnceLock::new();
    *FLAG.get_or_init(|| env_flag(&["RTC_DEV_SLOT85_IMPL"]))
}

fn desc_heap_abi() -> bool {
    static FLAG: OnceLock<bool> = OnceLock::new();
    *FLAG.get_or_init(|| env_flag(&["RTC_DESC_HEAP_ABI"]))
}

extern "system" fn high_slot_hit(slot: u32, regs: *const u64, frame: *const u64) -> i32 {
    let i = slot as usize;
    let n = NIMPL_CALLS.fetch_add(1, Relaxed) + 1;
    let r = unsafe { core::slice::from_raw_parts(regs, 4) };
    let s = unsafe { core::slice::from_raw_parts(frame.add(5), 4) };
    let ret = unsafe { *frame };
    let ring = {
        let m = SLOT_RING.get_or_init(|| Mutex::new(StopRing::new()));
        let mut guard = m.lock().unwrap_or_else(|e| e.into_inner());
        guard.note(i as u16, E_NOTIMPL)
    };
    dlog!(
        "DEV slot={:#x} off={:#x} (#{}) rcx={:#x} rdx={:#x} r8={:#x} r9={:#x} \
         stk0={:#x} stk1={:#x} stk2={:#x} stk3={:#x} ret={:#x} ring={:?} -> E_NOTIMPL (honest failure)",
        i, i * 8, n, r[0], r[1], r[2], r[3], s[0], s[1], s[2], s[3], ret, ring
    );
    if diag_pso_create() && matches!(i, 10 | 57 | 62 | 67 | 86) {
        // Header-derived out-parameter: CreatePipelineState and Deserialize* pass
        // ppPipelineState in r9 (r[3]); the console create-family methods use the
        // same trailing out-pointer convention. Log the pointer AND the value;
        // the old `out_stale` line below reads r8 (the IID), not the out-parameter.
        let out_arg = r[3];
        let out_val = if out_arg != 0 && readable(out_arg as usize, 8) {
            unsafe { *(out_arg as *const u64) }
        } else {
            u64::MAX
        };
        pso_diag_note(i, E_NOTIMPL as u32, out_arg, out_val);
    }

    if i == 0x3e {
        compute_pso_probe(n, r[0], r[1], r[2], r[3], s[0], s[1]);
    }

    if i == 0x56 && r[2] != 0 && readable(r[2] as usize, 8) {
        let stale = unsafe { *(r[2] as *const usize) };
        dlog!("DEV slot=0x2b0 out_stale={stale:#x}");
    }
    if i == 0x39 {
        // Console contract (larp unknown_pipeline): on failure write *out = null so
        // the title falls back to a creation method it implements. Leaving it
        // uninitialised feeds the title a stale pointer.
        if r[3] != 0 && readable(r[3] as usize, 8) {
            unsafe { *(r[3] as *mut usize) = 0 };
        }
        pso_deserialize_probe(r[0], r[1], r[2], r[3]);
    }
    // Console GetDescriptorHandleIncrementSize (0xf): NOT forwarded. P-0035 MEASURED that the
    // title never calls the increment getter, and P-0036 REFUTED the "heap base mismatch" fix that
    // forwarding was built for. The console increments themselves (32/16/128, GDKX d3d12_xs.h +
    // REPORTED reference) stay in `console_increment` because the placement check uses them.
    if pso_thread_tracked(i) {
        // B2: this branch hands out no object at all; record the honest outcome per thread.
        pso_thread::note(i, E_NOTIMPL, 0);
    }
    crate::null_ring::note(i as u32, E_NOTIMPL, 0);
    E_NOTIMPL
}

/// P-0036: console descriptor increments. Source: GDKX `d3d12_xs.h` descriptor types plus the
/// REPORTED console values (32 for CBV_SRV_UAV, 16 for sampler, 128 for RTV/DSV). Unknown kinds
/// are an honest 0, never a guess.
pub(crate) fn console_increment(kind: u32) -> Option<u32> {
    match kind {
        0 => Some(32),
        1 => Some(16),
        2 | 3 => Some(128),
        _ => None,
    }
}

fn fnv1a(data: &[u8]) -> u64 {
    let mut h: u64 = 0xcbf2_9ce4_8422_2325;
    for &b in data {
        h ^= b as u64;
        h = h.wrapping_mul(0x0000_0100_0000_01b3);
    }
    h
}

// DIAG (RTC_PSO_DUMP, default OFF): dump the console PSO-deserialize blob so the
// DXIL-vs-microcode question can be answered offline. slot 0x39 =
// DeserializeGraphicsPipelineStateX(pDevice, pDeserializeState, riid, ppState).
fn pso_probe_log(line: &str) {
    if let Some(dir) = trace_dir() {
        let _ = std::fs::create_dir_all(&dir);
        if let Ok(mut f) = std::fs::OpenOptions::new()
            .create(true)
            .append(true)
            .open(format!("{dir}\\pso_probe.log"))
        {
            use std::io::Write as _;
            let _ = writeln!(f, "{line}");
        }
    }
}

fn pso_deserialize_probe(_p_device: u64, state: u64, riid: u64, out: u64) {
    static ON: OnceLock<bool> = OnceLock::new();
    if !*ON.get_or_init(|| env_flag(&["RTC_PSO_DUMP"])) {
        return;
    }
    static COUNT: std::sync::atomic::AtomicUsize = std::sync::atomic::AtomicUsize::new(0);
    let n = COUNT.fetch_add(1, std::sync::atomic::Ordering::Relaxed) + 1;
    const HDR: usize = 0x28;
    const SH: usize = 0x20;
    const NSH: usize = 7;
    let total = HDR + SH * NSH;
    if state == 0 || !readable(state as usize, total) {
        pso_probe_log(&format!("#{n} state={state:#x} unreadable"));
        return;
    }
    let bytes = unsafe { core::slice::from_raw_parts(state as *const u8, total) };
    let rd = |off: usize| -> u64 { u64::from_le_bytes(bytes[off..off + 8].try_into().unwrap()) };
    let root = rd(0);
    let packet = rd(8);
    let packet_size = rd(0x10);
    let meta = rd(0x18);
    let meta_size = rd(0x20);
    let names = ["PS", "VS", "GS", "ES", "HS", "LS", "FS"];
    pso_probe_log(&format!(
        "#{n} root={root:#x} packet={packet:#x}/{packet_size:#x} meta={meta:#x}/{meta_size:#x} out={out:#x} riid={riid:#x}"
    ));
    for i in 0..NSH {
        let off = HDR + i * SH;
        let gp = rd(off);
        let gp_size = rd(off + 8);
        let sm = rd(off + 0x10);
        let sm_size = rd(off + 0x18);
        let head = if gp != 0 && readable(gp as usize, 16) {
            hex(&unsafe { core::slice::from_raw_parts(gp as *const u8, 16) })
        } else {
            format!("<unreadable({gp:#x})>")
        };
        let hash = if gp != 0 && gp_size != 0 && readable(gp as usize, gp_size as usize) {
            fnv1a(&unsafe { core::slice::from_raw_parts(gp as *const u8, gp_size as usize) })
        } else {
            0
        };
        pso_probe_log(&format!(
            "  {} gp={gp:#x}/{gp_size:#x} meta={sm:#x}/{sm_size:#x} head={head} fnv={hash:#x}",
            names[i]
        ));
        if n == 1 {
            if let Some(dir) = trace_dir() {
                let _ = std::fs::create_dir_all(&dir);
                if gp != 0 && gp_size != 0 && readable(gp as usize, gp_size as usize) {
                    let _ = std::fs::write(
                        format!("{dir}\\pso_{}_gp.bin", names[i]),
                        unsafe { core::slice::from_raw_parts(gp as *const u8, gp_size as usize) },
                    );
                }
                if sm != 0 && sm_size != 0 && readable(sm as usize, sm_size as usize) {
                    let _ = std::fs::write(
                        format!("{dir}\\pso_{}_meta.bin", names[i]),
                        unsafe { core::slice::from_raw_parts(sm as *const u8, sm_size as usize) },
                    );
                }
            }
        }
    }
    if n == 1 {
        if let Some(dir) = trace_dir() {
            let _ = std::fs::create_dir_all(&dir);
            if packet != 0 && packet_size != 0 && readable(packet as usize, packet_size as usize) {
                let _ = std::fs::write(
                    format!("{dir}\\pso_packet.bin"),
                    unsafe { core::slice::from_raw_parts(packet as *const u8, packet_size as usize) },
                );
            }
            if meta != 0 && meta_size != 0 && readable(meta as usize, meta_size as usize) {
                let _ = std::fs::write(
                    format!("{dir}\\pso_meta.bin"),
                    unsafe { core::slice::from_raw_parts(meta as *const u8, meta_size as usize) },
                );
            }
        }
    }
}

fn compute_pso_probe(n: usize, this: u64, desc: u64, ext_count: u64, ext: u64, iid: u64, out: u64) {
    static ON: OnceLock<bool> = OnceLock::new();
    if !*ON.get_or_init(|| env_flag(&["RTC_DEV_COMPUTE_PSO_DUMP"])) {
        return;
    }
    const N: usize = 0x40;
    let desc_hex = if readable(desc as usize, N) {
        hex(&unsafe { core::slice::from_raw_parts(desc as *const u8, N) })
    } else {
        format!("<unreadable({desc:#x})>")
    };
    let iid_txt = if readable(iid as usize, 16) {
        fmt_guid(unsafe { &*(iid as *const Guid) })
    } else {
        format!("unreadable({iid:#x})")
    };
    let ext_hex = if ext != 0 && readable(ext as usize, N) {
        hex(&unsafe { core::slice::from_raw_parts(ext as *const u8, N) })
    } else {
        format!("{ext:#x}")
    };
    dlog!(
        "DEV slot=0x1f0 CreateComputePipelineStateX (#{n}) this={this:#x} desc={desc:#x} \
         ext_count={ext_count} ext={ext:#x} iid={iid_txt} out={out:#x} | desc_bytes={desc_hex} \
         ext_bytes={ext_hex} note=\"console compute PSO; PC form UNKNOWN, translation not implemented\""
    );
}

macro_rules! fwd_common {
    ($name:ident; $($tail:literal),+) => {
        #[unsafe(naked)]
        unsafe extern "system" fn $name() {
            core::arch::naked_asm!(
                "sub rsp, 0xA8",
                "mov [rsp+0x30], rcx",
                "mov [rsp+0x38], rdx",
                "mov [rsp+0x40], r8",
                "mov [rsp+0x48], r9",
                "mov [rsp+0x50], r11",
                "movups [rsp+0x60], xmm0",
                "movups [rsp+0x70], xmm1",
                "movups [rsp+0x80], xmm2",
                "movups [rsp+0x90], xmm3",
                "mov ecx, r11d",
                "mov rdx, [rsp+0x30]",
                "mov r8,  [rsp+0x38]",
                "mov r9,  [rsp+0x40]",
                "mov rax, [rsp+0x48]",
                "mov [rsp+0x20], rax",
                "call {log}",
                "mov rcx, [rsp+0x30]",
                "mov rdx, [rsp+0x38]",
                "mov r8,  [rsp+0x40]",
                "mov r9,  [rsp+0x48]",
                "mov r11, [rsp+0x50]",
                "movups xmm0, [rsp+0x60]",
                "movups xmm1, [rsp+0x70]",
                "movups xmm2, [rsp+0x80]",
                "movups xmm3, [rsp+0x90]",
                "add rsp, 0xA8",
                $($tail),+,
                log = sym log_call,
            );
        }
    };
}

fwd_common!(
    fwd_this_rcx;
    "mov rcx, [rcx + 8]",
    "mov rax, [rcx]",
    "jmp qword ptr [rax + r11*8]"
);

fwd_common!(
    fwd_sret;
    "mov rax, [rdx + 8]",
    "mov rdx, rcx",
    "mov rcx, rax",
    "mov rax, [rax]",
    "jmp qword ptr [rax + r11*8]"
);

#[unsafe(naked)]
unsafe extern "system" fn nimpl_common() {
    core::arch::naked_asm!(
        "sub rsp, 0x58",
        "mov qword ptr [rsp+0x20], rcx",
        "mov qword ptr [rsp+0x28], rdx",
        "mov qword ptr [rsp+0x30], r8",
        "mov qword ptr [rsp+0x38], r9",
        "mov ecx, r11d",
        "lea rdx, [rsp+0x20]",
        "lea r8, [rsp+0x58]",
        "call {hit}",
        "add rsp, 0x58",
        "ret",
        hit = sym high_slot_hit,
    );
}

type Stub = unsafe extern "system" fn();

macro_rules! stub_array {
    ($common:ident; $($n:literal)*) => {
        [ $( {
            #[unsafe(naked)]
            unsafe extern "system" fn s() {
                core::arch::naked_asm!(
                    "mov r11d, {n}",
                    "jmp {c}",
                    n = const $n,
                    c = sym $common,
                )
            }
            s as Stub
        } ),* ]
    };
}

static STUB_LO: [Stub; PC_SLOTS] = stub_array!(fwd_this_rcx;
    0 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20 21
    22 23 24 25 26 27 28 29 30 31 32 33 34 35 36 37 38 39 40 41 42 43);

static STUB_SRET: [Stub; 2] = stub_array!(fwd_sret; 25 26);

static STUB_HI: [Stub; HI_N] = stub_array!(nimpl_common;
    44 45 46 47 48 49 50 51 52 53 54 55 56 57 58 59 60 61 62 63
    64 65 66 67 68 69 70 71 72 73 74 75 76 77 78 79 80 81 82 83
    84 85 86 87 88 89 90 91 92 93 94 95 96 97 98 99 100 101 102 103
    104 105 106 107 108 109 110 111 112 113 114 115 116 117 118 119
    120 121 122 123 124 125 126 127 128 129 130 131 132 133 134 135
    136 137 138 139 140 141 142 143 144 145 146 147 148 149 150 151
    152 153 154 155 156 157 158 159);

#[repr(C)]
struct DevWrap {
    vtbl: *const usize,
    real: *mut c_void,
    refs: AtomicU32,
    freed: AtomicU32,
}

static VTBL: [AtomicUsize; SLOT_COUNT] = [const { AtomicUsize::new(0) }; SLOT_COUNT];
static VTBL_ONCE: Once = Once::new();
static WRAPPER: AtomicUsize = AtomicUsize::new(0);

fn vtbl_ptr() -> *const usize {
    VTBL.as_ptr() as *const usize
}

// D3: view creates are plain PC forwards today, so nothing records them. When the per-thread
// ring is armed these thin wrappers forward with the SAME arguments (the forward stub does not
// translate them either) and note the slot; the production vtable keeps the naked stub, so an
// ordinary run pays nothing. Console slot numbers == PC slot numbers for 17/18/19 (d3d12.h).
fn nullsrv_skip() -> bool {
    static F: OnceLock<bool> = OnceLock::new();
    *F.get_or_init(|| std::env::var("RTC_DEV_NULLSRV_SKIP").map(|v| v == "1").unwrap_or(false))
}

/// J9h: depth-format SRV translation is the production default (kill-switch =0).
/// MEASURED offline (tools/scratch/q1_probes.rs): CreateShaderResourceView with a
/// depth format {40,45,55,118,119,120,121} or typeless-depth {39,19,44} removes
/// the device instantly on this NVIDIA driver (null or real resource, any cast),
/// while the same desc rewritten to R32_FLOAT (41) is accepted on typeless and
/// typed depth resources. Null-resource depth SRVs are not forwarded (a zero
/// descriptor is the PC null SRV).
fn depth_srv_on() -> bool {
    static F: OnceLock<bool> = OnceLock::new();
    *F.get_or_init(|| std::env::var("RTC_DEV_DEPTH_SRV").map(|v| v.trim() != "0").unwrap_or(true))
}

const DEPTH_SRV_FMTS: &[u32] = &[40, 45, 55, 118, 119, 120, 121, 39, 19, 44];

fn bufsrv0_skip() -> bool {
    static F: OnceLock<bool> = OnceLock::new();
    *F.get_or_init(|| std::env::var("RTC_DEV_BUFSRV0_SKIP").map(|v| v == "1").unwrap_or(false))
}

/// J9h A/B (RTC_DEV_MARK133_SKIP=1): refuse slot-133 placements whose caller is
/// checker-A's epilogue (return IMG+0x193e2db). Discriminator: if the post-J9g
/// 0x887A0001 flip comes from the marker-phase placements, refusing them moves
/// the wall (back to the null-out dispatch); if it persists, placements are innocent.
fn mark133_skip() -> bool {
    static F: OnceLock<bool> = OnceLock::new();
    *F.get_or_init(|| std::env::var("RTC_DEV_MARK133_SKIP").map(|v| v == "1").unwrap_or(false))
}

fn all_committed_on() -> bool {
    static F: OnceLock<bool> = OnceLock::new();
    *F.get_or_init(|| crate::devwrap::env_flag(&["RTC_DEV_ALL_COMMITTED"]))
}

/// J9h A/B (RTC_DEV_BURST_COMMIT=1, RTC_DEV_BURST_FROM=<n>): redirect slot-133
/// placements with call number > FROM to the committed path. PcRing MEASURED:
/// a deterministic burst of exactly 642 slot-133 calls ends 610-625 ms before
/// every flip (4/4 stacks). If the wall moves/vanishes -> the burst placements
/// (section/address heaps) are the remover; if unchanged -> placements exonerated.
fn burst_commit_from() -> u64 {
    static F: OnceLock<u64> = OnceLock::new();
    *F.get_or_init(|| {
        if crate::devwrap::env_flag(&["RTC_DEV_BURST_COMMIT"]) {
            std::env::var("RTC_DEV_BURST_FROM").ok().and_then(|v| v.parse().ok()).unwrap_or(3900)
        } else {
            u64::MAX
        }
    })
}

/// J9g A/B (RTC_DEV_VIEW_SKIP=1): do not forward RTV/DSV creation to PC.
/// Discriminator for the post-J9g device loss: if the burst of forwarded
/// view creates is what removes the device, skipping them moves the wall.
fn view_skip() -> bool {
    static F: OnceLock<bool> = OnceLock::new();
    *F.get_or_init(|| std::env::var("RTC_DEV_VIEW_SKIP").map(|v| v == "1").unwrap_or(false))
}

unsafe extern "system" fn dev_create_rtv_skip(
    _this: *mut c_void,
    _res: *mut c_void,
    _desc: *const c_void,
    dest: usize,
) {
    pso_thread::note(20, S_OK, dest as u64);
}

unsafe extern "system" fn dev_create_dsv_skip(
    _this: *mut c_void,
    _res: *mut c_void,
    _desc: *const c_void,
    dest: usize,
) {
    pso_thread::note(21, S_OK, dest as u64);
}

/// J9h DIAG: descriptor-heap capacity accounting (pso-thread overrides only).
/// Records (heap, type, num, cpu_base, inc) at CreateDescriptorHeap; view
/// overrides check dest handles against the recorded ranges (first 16 misses).
static HEAPCAP: Mutex<Vec<(usize, u32, u32, usize, usize)>> = Mutex::new(Vec::new());
static VIEWCAP_LOGGED: AtomicU32 = AtomicU32::new(0);

fn viewcap_check(kind: &str, dest: usize) {
    if dest == 0 {
        return;
    }
    let g = match HEAPCAP.lock() {
        Ok(g) => g,
        Err(_) => return,
    };
    for &(_heap, _ty, num, base, inc) in g.iter() {
        if inc != 0 && dest >= base && dest < base + (num as usize) * inc {
            return;
        }
    }
    if VIEWCAP_LOGGED.fetch_add(1, Relaxed) < 16 {
        let near = g
            .iter()
            .take(4)
            .map(|(h, ty, num, b, i)| format!("heap={h:#x} ty={ty} num={num} base={b:#x} inc={i}"))
            .collect::<Vec<_>>()
            .join(";");
        crate::typed_common::trace_try(&format!(
            "VIEWCAP kind={kind} dest={dest:#x} outside recorded heaps [{near}] t_ms={}",
            crate::typed_common::tick_ms()
        ));
    }
}

unsafe extern "system" fn dev_create_desc_heap(
    this: *mut c_void,
    desc: *const c_void,
    iid: *const Guid,
    out: *mut *mut c_void,
) -> i32 {
    let w = unsafe { &*(this as *const DevWrap) };
    if w.real.is_null() || desc.is_null() || out.is_null() {
        return E_INVALIDARG;
    }
    let vt = unsafe { *(w.real as *const *const usize) };
    let f: unsafe extern "system" fn(*mut c_void, *const c_void, *const Guid, *mut *mut c_void) -> i32 =
        unsafe { core::mem::transmute(*vt.add(14)) };
    let hr = unsafe { f(w.real, desc, iid, out) };
    if hr >= 0 && !(*out).is_null() && readable(desc as usize, 16) {
        let ty = unsafe { core::ptr::read_unaligned(desc as *const u32) };
        let num = unsafe { core::ptr::read_unaligned((desc as usize + 4) as *const u32) };
        let heap = *out;
        // GetCPUDescriptorHandleForHeapStart: D3D12Core out-param convention (slot 9).
        let hvt = unsafe { *(heap as *const *const usize) };
        let get_cpu: unsafe extern "system" fn(*mut c_void, *mut u64) -> *mut c_void =
            unsafe { core::mem::transmute(*hvt.add(9)) };
        let mut base: u64 = 0;
        unsafe { get_cpu(heap, &mut base) };
        let get_inc: unsafe extern "system" fn(*mut c_void, u32) -> u32 =
            unsafe { core::mem::transmute(*vt.add(15)) };
        let inc = unsafe { get_inc(w.real, ty) } as usize;
        let mut recorded = false;
        if let Ok(mut g) = HEAPCAP.lock() {
            if g.len() < 128 {
                g.push((heap as usize, ty, num, base as usize, inc));
                recorded = true;
            }
        }
        if recorded {
            crate::typed_common::trace_try(&format!(
                "HEAPCAP heap={heap:p} ty={ty} num={num} base={base:#x} inc={inc} t_ms={}",
                crate::typed_common::tick_ms()
            ));
        }
    }
    hr
}

unsafe extern "system" fn dev_create_cbv(this: *mut c_void, desc: *const c_void, dest: usize) {
    let w = unsafe { &*(this as *const DevWrap) };
    if w.real.is_null() {
        return;
    }
    viewcap_check("CBV", dest);
    let vt = unsafe { *(w.real as *const *const usize) };
    let f: unsafe extern "system" fn(*mut c_void, *const c_void, usize) =
        unsafe { core::mem::transmute(*vt.add(17)) };
    unsafe { f(w.real, desc, dest) };
    pso_thread::note(17, S_OK, dest as u64);
}

/// J9g DIAG (inside the pso-thread SRV override only): log SRV descs whose
/// dimension/mip-slice disagree with the target resource (capped at 16 lines).
/// The post-J9g 0x887A0001 flip lands in an SRV-create phase (frozen ring);
/// forwarded verbatim, a mismatched desc is the prime suspect.
static SRV_ANOM: AtomicU32 = AtomicU32::new(0);
static RTV_ANOM: AtomicU32 = AtomicU32::new(0);
static DSV_ANOM: AtomicU32 = AtomicU32::new(0);

fn anom_counter(kind: &str) -> &AtomicU32 {
    match kind {
        "RTV" => &RTV_ANOM,
        "DSV" => &DSV_ANOM,
        _ => &SRV_ANOM,
    }
}

/// DXGI typeless groups (SDK dxgiformat.h): view format and resource format are
/// compatible when equal, when the view format is UNKNOWN (0), or when both sit
/// in the same typeless group (incl. UNORM/SRGB pairs).
fn fmt_compat(view: u32, res: u32) -> bool {
    if view == 0 || view == res {
        return true;
    }
    const GROUPS: &[&[u32]] = &[
        &[1, 2, 3, 4],
        &[5, 6, 7, 8],
        &[9, 10, 11, 12, 13, 14],
        &[15, 16, 17, 18],
        &[19, 20, 21, 22],
        &[23, 24, 25],
        &[27, 28, 29, 30, 31, 32],
        &[33, 34, 35, 36, 37, 38],
        &[39, 40, 41, 42, 43],
        &[44, 45, 46, 47],
        &[48, 49, 50, 51, 52],
        &[53, 54, 55, 56, 57, 58, 59],
        &[60, 61, 62, 63, 64],
        &[70, 71, 72],
        &[73, 74, 75],
        &[76, 77, 78],
        &[79, 80, 81],
        &[82, 83, 84],
        &[90, 87, 91],
        &[92, 88, 93],
        &[94, 95, 96],
        &[97, 98, 99],
    ];
    GROUPS.iter().any(|g| g.contains(&view) && g.contains(&res))
}

/// J9h: generalized view-desc anomaly check (SRV/RTV/DSV overrides, diag runs
/// only): dimension, mip-slice and format compatibility vs the resource desc.
unsafe fn view_anomaly_check(kind: &str, res: *mut c_void, desc: *const c_void, dest: usize, mip_off: usize) {
    if desc.is_null() || !readable(desc as usize, 32) {
        return;
    }
    if res.is_null() {
        // J9h: null-resource SRV desc dump (kept from the J9g null-SRV hunt; the
        // skip A/B refuted null SRVs as the remover, the dump stays diagnostic).
        if kind == "SRV" && SRV_ANOM.fetch_add(1, Relaxed) < 16 && readable(desc as usize, 48) {
            let mut hex = String::new();
            for i in 0..12 {
                let q = unsafe { core::ptr::read_unaligned((desc as usize + i * 4) as *const u32) };
                hex += &format!(" {q:#x}");
            }
            crate::typed_common::trace_try(&format!(
                "SRVANOM nullres dest={dest:#x} desc=[{hex} ] t_ms={}",
                crate::typed_common::tick_ms()
            ));
        }
        return;
    }
    let dw = |o: usize| unsafe { core::ptr::read_unaligned((desc as usize + o) as *const u32) };
    let (fmt, dim, mip) = (dw(0), dw(4), dw(mip_off));
    if dim == 0 {
        return; // UNKNOWN: inherits the resource
    }
    let rvt = unsafe { *(res as *const *const usize) };
    if rvt.is_null() {
        return;
    }
    let get_desc: unsafe extern "system" fn(*mut c_void, *mut u8) =
        unsafe { core::mem::transmute(*rvt.add(10)) };
    let mut rd = [0u8; 72];
    unsafe { get_desc(res, rd.as_mut_ptr()) };
    let ru32 = |o: usize| u32::from_le_bytes(rd[o..o + 4].try_into().unwrap());
    // RESOURCE_DESC: Dimension, Alignment u64, Width u64, Height, Depth u16, MipLevels u16, Format
    let (rdim, rmips, rfmt, rflags) = (ru32(0), (ru32(28) >> 16) & 0xffff, ru32(32), ru32(48));
    // SRV/RTV dims: BUFFER1 1D2 1DARR3 2D4 2DARR5 2DMS6 2DMSARR7 3D8 CUBE9 CUBEARR10.
    // DSV dims: TEXTURE1D1 1DARRAY2 TEXTURE2D3 2DARRAY4 2DMS5 2DMSARRAY6 (no BUFFER).
    let dim_ok = match (kind, dim) {
        (_, 1) => rdim == 1,
        (_, 2) => rdim == 2,
        ("DSV", 3) => rdim == 3,
        (_, 3) => rdim == 2,
        (_, 4..=7) => rdim == 3,
        (_, 8) => rdim == 4,
        (_, 9 | 10) => kind != "DSV" && rdim == 3,
        _ => false,
    };
    let mip_ok = dim < 2 || rdim < 2 || mip < rmips;
    let fmt_ok = fmt_compat(fmt, rfmt);
    // J9h: array-slice bounds (FirstArraySlice/FirstWSlice + count vs resource depth).
    let rdepth = ru32(28) & 0xffff;
    let (first, count) = match (kind, dim) {
        ("SRV", 3) | ("SRV", 5) | ("SRV", 8) | ("SRV", 10) => (dw(24), dw(28)),
        ("RTV", 3) | ("RTV", 5) | ("RTV", 8) => (dw(12), dw(16)),
        ("DSV", 2) | ("DSV", 4) => (dw(16), dw(20)),
        _ => (0, 1),
    };
    let arr_ok = count == 0 || first.saturating_add(count) <= rdepth.max(1);
    if dim_ok && mip_ok && fmt_ok && arr_ok {
        return;
    }
    // J9h: format-only mismatches get their own budget so the NumElements=0
    // buffer class cannot starve them out in the marker phase.
    static FMT_ANOM: AtomicU32 = AtomicU32::new(0);
    if dim_ok && mip_ok && FMT_ANOM.fetch_add(1, Relaxed) >= 64 {
        return;
    }
    if !(dim_ok && mip_ok) && anom_counter(kind).fetch_add(1, Relaxed) >= 64 {
        return;
    }
    let mut hex = String::new();
    if readable(desc as usize, 48) {
        for i in 0..12 {
            let q = unsafe { core::ptr::read_unaligned((desc as usize + i * 4) as *const u32) };
            hex += &format!(" {q:#x}");
        }
    }
    crate::typed_common::trace_try(&format!(
        "VIEWANOM kind={kind} res={res:p} dest={dest:#x} vfmt={fmt:#x} vdim={dim} mip={mip} rdim={rdim} rmips={rmips} rfmt={rfmt:#x} rflags={rflags:#x} rdepth={rdepth} arr_first={first} arr_count={count} dim_ok={dim_ok} mip_ok={mip_ok} fmt_ok={fmt_ok} arr_ok={arr_ok} desc=[{hex} ] t_ms={}",
        crate::typed_common::tick_ms()
    ));
}

unsafe extern "system" fn dev_create_srv(
    this: *mut c_void,
    res: *mut c_void,
    desc: *const c_void,
    dest: usize,
) {
    let w = unsafe { &*(this as *const DevWrap) };
    if w.real.is_null() {
        return;
    }
    // SRV union is 8-aligned (BUFFER_SRV.FirstElement is UINT64): mip fields @16+
    unsafe { view_anomaly_check("SRV", res, desc, dest, 16) };
    viewcap_check("SRV", dest);
    // J9g A/B (RTC_DEV_NULLSRV_SKIP=1): do not forward null-resource SRV creates.
    // The 0x887A0001 flip lands in the same ms as a run of null SRVs (depth-class
    // formats 115/119/120 captured); a skipped null SRV leaves a zero descriptor,
    // which is the PC form of a null SRV.
    if nullsrv_skip() && res.is_null() {
        pso_thread::note(18, S_OK, dest as u64);
        return;
    }
    // J9h A/B (RTC_DEV_BUFSRV0_SKIP=1): do not forward BUFFER SRVs with
    // NumElements==0 (all VIEWANOM SRV hits share it; console accepts it as
    // whole-buffer, PC validity is the question under test).
    if bufsrv0_skip()
        && !res.is_null()
        && !desc.is_null()
        && readable(desc as usize, 24)
    {
        let dim = unsafe { core::ptr::read_unaligned((desc as usize + 4) as *const u32) };
        let num = unsafe { core::ptr::read_unaligned((desc as usize + 20) as *const u32) };
        if dim == 1 && num == 0 {
            pso_thread::note(18, S_OK, dest as u64);
            return;
        }
    }
    // J9h: depth-format SRVs remove the device on this driver (measured offline:
    // every depth fmt incl. typed-on-typed and typeless). Rewrite to R32_FLOAT
    // only on 32-bit depth resources (fmt 39/40, probe-safe); skip forwarding
    // for other depth resources and for null-resource depth SRVs (zero
    // descriptor = PC null SRV).
    let mut desc_copy: [u32; 10] = [0; 10];
    let mut use_desc = desc;
    if depth_srv_on() && !desc.is_null() && readable(desc as usize, 40) {
        let srvfmt = unsafe { core::ptr::read_unaligned(desc as *const u32) };
        if DEPTH_SRV_FMTS.contains(&srvfmt) {
            if res.is_null() {
                pso_thread::note(18, S_OK, dest as u64);
                return;
            }
            let rfmt = unsafe {
                let rvt = *(res as *const *const usize);
                if rvt.is_null() {
                    0
                } else {
                    let get_desc: unsafe extern "system" fn(*mut c_void, *mut u8) =
                        core::mem::transmute(*rvt.add(10));
                    let mut rd = [0u8; 72];
                    get_desc(res, rd.as_mut_ptr());
                    (rd[32] as u32)
                        | ((rd[33] as u32) << 8)
                        | ((rd[34] as u32) << 16)
                        | ((rd[35] as u32) << 24)
                }
            };
            if rfmt == 39 || rfmt == 40 {
                unsafe { core::ptr::copy_nonoverlapping(desc as *const u32, desc_copy.as_mut_ptr(), 10) };
                desc_copy[0] = 41; // R32_FLOAT
                use_desc = desc_copy.as_ptr() as *const c_void;
                subst_log(&format!("depth SRV fmt={srvfmt} res={rfmt} -> R32_FLOAT dest={dest:#x}"));
            } else {
                subst_log(&format!("depth SRV fmt={srvfmt} res={rfmt} -> skipped (driver removal class)"));
                pso_thread::note(18, S_OK, dest as u64);
                return;
            }
        }
    }
    let vt = unsafe { *(w.real as *const *const usize) };
    let f: unsafe extern "system" fn(*mut c_void, *mut c_void, *const c_void, usize) =
        unsafe { core::mem::transmute(*vt.add(18)) };
    unsafe { f(w.real, res, use_desc, dest) };
    pso_thread::note(18, S_OK, dest as u64);
}

unsafe extern "system" fn dev_create_rtv(
    this: *mut c_void,
    res: *mut c_void,
    desc: *const c_void,
    dest: usize,
) {
    let w = unsafe { &*(this as *const DevWrap) };
    if w.real.is_null() {
        return;
    }
    unsafe { view_anomaly_check("RTV", res, desc, dest, 8) };
    viewcap_check("RTV", dest);
    let vt = unsafe { *(w.real as *const *const usize) };
    let f: unsafe extern "system" fn(*mut c_void, *mut c_void, *const c_void, usize) =
        unsafe { core::mem::transmute(*vt.add(20)) };
    unsafe { f(w.real, res, desc, dest) };
    pso_thread::note(20, S_OK, dest as u64);
}

unsafe extern "system" fn dev_create_dsv(
    this: *mut c_void,
    res: *mut c_void,
    desc: *const c_void,
    dest: usize,
) {
    let w = unsafe { &*(this as *const DevWrap) };
    if w.real.is_null() {
        return;
    }
    // DSV desc: Format, ViewDimension, Flags, union{MipSlice@12,...}
    unsafe { view_anomaly_check("DSV", res, desc, dest, 12) };
    viewcap_check("DSV", dest);
    let vt = unsafe { *(w.real as *const *const usize) };
    let f: unsafe extern "system" fn(*mut c_void, *mut c_void, *const c_void, usize) =
        unsafe { core::mem::transmute(*vt.add(21)) };
    unsafe { f(w.real, res, desc, dest) };
    pso_thread::note(21, S_OK, dest as u64);
}

unsafe extern "system" fn dev_create_uav(
    this: *mut c_void,
    res: *mut c_void,
    counter: *mut c_void,
    desc: *const c_void,
    dest: usize,
) {
    let w = unsafe { &*(this as *const DevWrap) };
    if w.real.is_null() {
        return;
    }
    let vt = unsafe { *(w.real as *const *const usize) };
    let f: unsafe extern "system" fn(*mut c_void, *mut c_void, *mut c_void, *const c_void, usize) =
        unsafe { core::mem::transmute(*vt.add(19)) };
    unsafe { f(w.real, res, counter, desc, dest) };
    pso_thread::note(19, S_OK, dest as u64);
}

fn ensure_vtbl() {
    VTBL_ONCE.call_once(|| {
        for i in 0..SLOT_COUNT {
            let p: usize = match i {
                0 => w_query_interface as usize,
                1 => w_add_ref as usize,
                2 => w_release as usize,
                25 => STUB_SRET[0] as usize,
                26 => STUB_SRET[1] as usize,
                14 if pso_thread::enabled() => dev_create_desc_heap as usize,
                17 if pso_thread::enabled() => dev_create_cbv as usize,
                18 if pso_thread::enabled() || nullsrv_skip() || bufsrv0_skip() || depth_srv_on() => dev_create_srv as usize,
                19 if pso_thread::enabled() => dev_create_uav as usize,
                20 if view_skip() => dev_create_rtv_skip as usize,
                21 if view_skip() => dev_create_dsv_skip as usize,
                20 if pso_thread::enabled() => dev_create_rtv as usize,
                21 if pso_thread::enabled() => dev_create_dsv as usize,
                i if i < PC_SLOTS => STUB_LO[i] as usize,
                i => STUB_HI[i - PC_SLOTS] as usize,
            };
            VTBL[i].store(p, Relaxed);
        }
    });
}

pub fn set_override(slot: usize, f: usize) {
    ensure_vtbl();
    if slot < SLOT_COUNT {
        VTBL[slot].store(f, Relaxed);
    }
}

unsafe extern "system" fn w_query_interface(
    this: *mut c_void,
    riid: *const Guid,
    out: *mut *mut c_void,
) -> i32 {
    if out.is_null() {
        return E_POINTER;
    }
    *out = null_mut();
    if riid.is_null() {
        return E_POINTER;
    }
    let g = *riid;
    if g == IID_UNKNOWN || g == IID_PC_DEV || g == IID_XBOX_DEV {
        w_add_ref(this);
        *out = this;
        dlog!("DEV QueryInterface iid={} -> wrapper", fmt_guid(&g));
        S_OK
    } else if g == IID_IDXGI_DEVICE {

        let w = &*(this as *const DevWrap);
        let vt = *(w.real as *const *const usize);
        let qi: unsafe extern "system" fn(*mut c_void, *const Guid, *mut *mut c_void) -> i32 =
            core::mem::transmute(*vt);
        let hr = unsafe { qi(w.real, &IID_IDXGI_DEVICE as *const Guid, out) };
        dlog!(
            "DEV QueryInterface iid={} -> real IDXGIDevice hr={:#x} out={:p}",
            fmt_guid(&g), hr as u32, unsafe { *out }
        );
        hr
    } else {

        dlog!("DEV QueryInterface iid={} -> E_NOINTERFACE", fmt_guid(&g));
        E_NOINTERFACE
    }
}

unsafe extern "system" fn w_add_ref(this: *mut c_void) -> u32 {
    (*(this as *const DevWrap)).refs.fetch_add(1, Relaxed) + 1
}

unsafe extern "system" fn w_release(this: *mut c_void) -> u32 {
    let w = &*(this as *const DevWrap);
    let prev = w.refs.fetch_sub(1, Relaxed);
    if prev == 0 {
        w.refs.store(0, Relaxed);
        return 0;
    }
    let now = prev - 1;
    if now == 0 && w.freed.swap(1, Relaxed) == 0 {

        let vt = *(w.real as *const *const usize);
        let rel: unsafe extern "system" fn(*mut c_void) -> u32 = core::mem::transmute(*vt.add(2));
        rel(w.real);
    }
    now
}

type CreateFn = unsafe extern "system" fn(*mut c_void, u32, *const Guid, *mut *mut c_void) -> i32;

static REAL_CREATE: AtomicUsize = AtomicUsize::new(0);

const IID_PC_DEBUG: Guid = Guid {
    d1: 0x3444_88b7,
    d2: 0x6846,
    d3: 0x474b,
    d4: [0xb9, 0x89, 0xf0, 0x27, 0x44, 0x82, 0x45, 0xe0],
};
const IID_PC_INFOQUEUE: Guid = Guid {
    d1: 0x0742_a90b,
    d2: 0xc387,
    d3: 0x483f,
    d4: [0xb9, 0x46, 0x30, 0xa7, 0xe4, 0xe6, 0x14, 0x58],
};

fn debug_layer_enabled() -> bool {
    matches!(std::env::var("RTC_D3D12_DEBUG").ok().as_deref(), Some("1" | "2"))
}

fn debug_breaks_cleared() -> bool {
    matches!(std::env::var("RTC_D3D12_DEBUG").ok().as_deref(), Some("2"))
}

unsafe fn enable_debug_layer() {
    let name: Vec<u16> = "d3d12.dll\0".encode_utf16().collect();
    let h = LoadLibraryExW(name.as_ptr(), null_mut(), LOAD_LIBRARY_SEARCH_SYSTEM32);
    if h.is_null() {
        dlog!("debug layer: LoadLibraryExW(d3d12.dll) failed");
        return;
    }
    let p = GetProcAddress(h, b"D3D12GetDebugInterface\0".as_ptr());
    if p.is_null() {
        dlog!("debug layer: D3D12GetDebugInterface not found");
        return;
    }
    let get: unsafe extern "system" fn(*const Guid, *mut *mut c_void) -> i32 =
        core::mem::transmute(p);
    let mut dbg: *mut c_void = null_mut();
    let hr = get(&IID_PC_DEBUG, &mut dbg);
    if hr < 0 || dbg.is_null() {
        dlog!("debug layer: D3D12GetDebugInterface hr={:#x} -> unavailable", hr as u32);
        return;
    }
    let vt = *(dbg as *const *const usize);
    let enable: unsafe extern "system" fn(*mut c_void) = core::mem::transmute(*vt.add(3));
    enable(dbg);

    if env_flag(&["RTC_D3D12_GBV"]) {
        let mut dbg1: *mut c_void = null_mut();
        let qi: unsafe extern "system" fn(*mut c_void, *const Guid, *mut *mut c_void) -> i32 =
            core::mem::transmute(*vt);

        let iid = Guid {
            d1: 0xaffa_a4ca,
            d2: 0x63fe,
            d3: 0x4d8e,
            d4: [0xb8, 0xad, 0x15, 0x90, 0x00, 0xaf, 0x43, 0x04],
        };
        if qi(dbg, &iid, &mut dbg1) >= 0 && !dbg1.is_null() {
            let v1 = *(dbg1 as *const *const usize);
            let gbv: unsafe extern "system" fn(*mut c_void, i32) = core::mem::transmute(*v1.add(4));
            gbv(dbg1, 1);
            release_com(dbg1);
            dlog!("debug layer: GPU-based validation enabled");
        } else {
            dlog!("debug layer: ID3D12Debug1 unavailable");
        }
    }
    release_com(dbg);
    dlog!("debug layer enabled; info queue messages are logged on a failed placement");
}

unsafe fn log_info_queue(device: *mut c_void, tag: &str) {
    let vt = *(device as *const *const usize);
    let qi: QiFn = core::mem::transmute(*vt);
    let mut q: *mut c_void = null_mut();
    let hr = qi(device, &IID_PC_INFOQUEUE, &mut q);
    if hr < 0 || q.is_null() {
        subst_log(&format!("infoq {tag} unavailable hr={:#x}", hr as u32));
        return;
    }
    let qvt = *(q as *const *const usize);
    let count: unsafe extern "system" fn(*mut c_void) -> u64 = core::mem::transmute(*qvt.add(8));
    let get: unsafe extern "system" fn(*mut c_void, u64, *mut u8, *mut usize) -> i32 =
        core::mem::transmute(*qvt.add(5));
    let total = count(q);
    subst_log(&format!("infoq {tag} {total} message(s), last 8:"));
    let mut i = total.saturating_sub(8);
    while i < total {
        let mut size = 0usize;
        get(q, i, null_mut(), &mut size);
        if size > 0 {
            let mut buf = vec![0u8; size];
            if get(q, i, buf.as_mut_ptr(), &mut size) >= 0 {

                let p_desc = *(buf.as_ptr().add(16) as *const *const u8);
                let len = *(buf.as_ptr().add(24) as *const usize);
                if !p_desc.is_null() && len > 1 {
                    let text = core::slice::from_raw_parts(p_desc, len - 1);
                    subst_log(&format!("infoq {tag} [{}] {}", i, String::from_utf8_lossy(text)));
                }
            }
        }
        i += 1;
    }
    release_com(q);
}

/// I1: `D3D12_MESSAGE` header (GDKX `d3d12_xs.h:29661-29668`, same PC layout):
/// Category u32@0, Severity u32@4, ID u32@8, padding u32@12,
/// pDescription *const u8@16, DescriptionByteLength SIZE_T@24.
/// Parsing bytes (not raw struct reads) keeps the offsets unit-testable offline.
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
struct InfoqHeader {
    severity: u32,
    id: u32,
    category: u32,
    desc_ptr: usize,
    desc_len: usize,
}

fn parse_infoq_header(buf: &[u8]) -> Option<InfoqHeader> {
    let rd32 = |off: usize| -> Option<u32> {
        Some(u32::from_le_bytes(buf.get(off..off + 4)?.try_into().ok()?))
    };
    let ptr = usize::from_le_bytes(buf.get(16..24)?.try_into().ok()?);
    let len = usize::from_le_bytes(buf.get(24..32)?.try_into().ok()?);
    Some(InfoqHeader {
        category: rd32(0)?,
        severity: rd32(4)?,
        id: rd32(8)?,
        desc_ptr: ptr,
        desc_len: len,
    })
}

#[cfg(test)]
mod infoq_header_tests {
    use super::parse_infoq_header;

    #[test]
    fn fields_follow_the_header_layout() {
        let mut b = [0u8; 32];
        b[0..4].copy_from_slice(&7u32.to_le_bytes());   // Category
        b[4..8].copy_from_slice(&1u32.to_le_bytes());   // Severity = ERROR
        b[8..12].copy_from_slice(&0x1234u32.to_le_bytes()); // ID
        b[16..24].copy_from_slice(&0x1122_3344_5566_7788u64.to_le_bytes());
        b[24..32].copy_from_slice(&42u64.to_le_bytes());
        let h = parse_infoq_header(&b).unwrap();
        assert_eq!(h.category, 7);
        assert_eq!(h.severity, 1);
        assert_eq!(h.id, 0x1234);
        assert_eq!(h.desc_ptr, 0x1122_3344_5566_7788);
        assert_eq!(h.desc_len, 42);
    }

    #[test]
    fn truncated_header_is_rejected() {
        assert!(parse_infoq_header(&[0u8; 31]).is_none());
    }
}

/// I1 (DIAG-cold, default OFF): continuously drain the D3D12 info queue while the
/// H2 device-loss watchdog is armed. With the debug layer on and breaks cleared
/// (`RTC_D3D12_DEBUG=2`), an invalid CPU-side call emits ERROR/CORRUPTION *at the
/// call*, before device removal. The first `INFOQ sev<=1` line therefore names the
/// root by message text; timing only orders it against `DEVLOST`, it is not the verdict.
/// Vtable slots are the ones already measured by `log_info_queue`: GetMessage=5,
/// ClearStoredMessages=4, GetNumStoredMessages=8 (same live PC interface).
pub unsafe fn drain_infoq_errors(device: *mut c_void) {
    if device.is_null() || !debug_breaks_cleared() || !gpu_ring::on() {
        return;
    }
    const MAX_SIZE: usize = 0x1_0000;
    const MAX_SCAN: u64 = 4096;
    const MAX_PER_POLL: usize = 32;
    const MAX_TOTAL: usize = 512;
    static PRINTED: AtomicUsize = AtomicUsize::new(0);

    let vt = *(device as *const *const usize);
    let qi: QiFn = core::mem::transmute(*vt);
    let mut q: *mut c_void = null_mut();
    if qi(device, &IID_PC_INFOQUEUE, &mut q) < 0 || q.is_null() {
        return;
    }
    let qvt = *(q as *const *const usize);
    let count: unsafe extern "system" fn(*mut c_void) -> u64 = core::mem::transmute(*qvt.add(8));
    let get: unsafe extern "system" fn(*mut c_void, u64, *mut u8, *mut usize) -> i32 =
        core::mem::transmute(*qvt.add(5));
    let clear: unsafe extern "system" fn(*mut c_void) = core::mem::transmute(*qvt.add(4));

    let total = count(q).min(MAX_SCAN);
    let mut i = 0u64;
    let mut shown = 0usize;
    while i < total && shown < MAX_PER_POLL {
        let mut size = 0usize;
        if get(q, i, null_mut(), &mut size) >= 0 && size >= 32 && size <= MAX_SIZE {
            let mut buf = vec![0u8; size];
            let mut got = size;
            if get(q, i, buf.as_mut_ptr(), &mut got) >= 0 && got >= 32 {
                if let Some(h) = parse_infoq_header(&buf[..got.min(buf.len())]) {
                    // D3D12_MESSAGE_SEVERITY: CORRUPTION=0, ERROR=1, WARNING=2, INFO=3.
                    if h.severity <= 1 {
                        let text = if h.desc_len > 1
                            && h.desc_len <= MAX_SIZE
                            && readable(h.desc_ptr, h.desc_len)
                        {
                            let bytes = unsafe {
                                core::slice::from_raw_parts(
                                    h.desc_ptr as *const u8,
                                    h.desc_len - 1, // NUL terminator
                                )
                            };
                            String::from_utf8_lossy(bytes)
                                .chars()
                                .map(|c| if c == '\n' || c == '\r' { ' ' } else { c })
                                .collect::<String>()
                        } else {
                            format!("<desc ptr={:#x} len={:#x}>", h.desc_ptr, h.desc_len)
                        };
                        let n = PRINTED.fetch_add(1, Relaxed) + 1;
                        if n <= MAX_TOTAL {
                            crate::typed_common::trace_try(&format!(
                                "INFOQ t_ms={} sev={} cat={} id={:#x} seq={} {}",
                                crate::typed_common::tick_ms(),
                                h.severity,
                                h.category,
                                h.id,
                                n,
                                text
                            ));
                            shown += 1;
                        }
                    }
                }
            }
        }
        i += 1;
    }
    clear(q); // ClearStoredMessages: keep the queue bounded between polls.
    release_com(q);
}

#[allow(dead_code)]
pub(crate) fn real_create_addr() -> Option<usize> {
    unsafe { real_create() }.map(|f| f as usize)
}

unsafe fn real_create() -> Option<CreateFn> {
    let c = REAL_CREATE.load(Relaxed);
    if c != 0 {
        return Some(core::mem::transmute(c));
    }

    let name: Vec<u16> = "d3d12.dll\0".encode_utf16().collect();
    let h = LoadLibraryExW(name.as_ptr(), null_mut(), LOAD_LIBRARY_SEARCH_SYSTEM32);
    if h.is_null() {
        dlog!("LoadLibraryExW(d3d12.dll, SYSTEM32) failed");
        return None;
    }
    let p = GetProcAddress(h, b"D3D12CreateDevice\0".as_ptr());
    if p.is_null() {
        dlog!("GetProcAddress(D3D12CreateDevice) failed");
        return None;
    }
    REAL_CREATE.store(p as usize, Relaxed);
    Some(core::mem::transmute(p))
}

/// J9h DIAG (RTC_DIAG_REALDEV_HOOK=1): vtable-clone hook on the REAL device
/// (slots 7 GetDeviceRemovedReason, 8 CreateCommandQueue) and on queues the
/// title creates through the real device (slots 10 Execute, 14 Signal,
/// 15 Wait). PcRing MEASURED the title's checkpoint CreateCommandQueue never
/// traverses DevWrap (no DEV(0x8) in 8192 entries) — it holds the real device
/// (IDXGI GetDevice bypass) and its submits are invisible to every ring.
/// Atomics ring only (no per-call I/O), dumped once at DEVLOST.
fn realdev_hook_enabled() -> bool {
    static F: OnceLock<bool> = OnceLock::new();
    *F.get_or_init(|| std::env::var("RTC_DIAG_REALDEV_HOOK").map(|v| v == "1").unwrap_or(false))
}

const REALDEV_RING_LEN: usize = 16384;
static REALDEV_SEQ: AtomicUsize = AtomicUsize::new(0);
static REALDEV_KIND: [AtomicU32; REALDEV_RING_LEN] = [const { AtomicU32::new(0) }; REALDEV_RING_LEN];
static REALDEV_T: [AtomicU64; REALDEV_RING_LEN] = [const { AtomicU64::new(0) }; REALDEV_RING_LEN];
static REALDEV_TID: [AtomicU32; REALDEV_RING_LEN] = [const { AtomicU32::new(0) }; REALDEV_RING_LEN];
static REALDEV_A: [AtomicU64; REALDEV_RING_LEN] = [const { AtomicU64::new(0) }; REALDEV_RING_LEN];
static REALDEV_B: [AtomicU64; REALDEV_RING_LEN] = [const { AtomicU64::new(0) }; REALDEV_RING_LEN];
static REALDEV_HR: [AtomicU64; REALDEV_RING_LEN] = [const { AtomicU64::new(0) }; REALDEV_RING_LEN];
static REALDEV_ORIG_DEV_VTBL: AtomicUsize = AtomicUsize::new(0);
static REALDEV_ORIG_Q_VTBL: AtomicUsize = AtomicUsize::new(0);

static REALDEV_KINDCOUNT: [AtomicU32; 256] = [const { AtomicU32::new(0) }; 256];

pub(crate) fn realdev_note(kind: u32, a: u64, b: u64, hr: i32) {
    if !realdev_hook_enabled() || PC_RING_FROZEN.load(Relaxed) {
        return;
    }
    if (kind as usize) < 256 {
        REALDEV_KINDCOUNT[kind as usize].fetch_add(1, Relaxed);
    }
    let k = REALDEV_SEQ.fetch_add(1, Relaxed) % REALDEV_RING_LEN;
    REALDEV_KIND[k].store(kind, Relaxed);
    REALDEV_T[k].store(crate::typed_common::tick_ms(), Relaxed);
    REALDEV_TID[k].store(crate::typed_common::current_tid(), Relaxed);
    REALDEV_A[k].store(a, Relaxed);
    REALDEV_B[k].store(b, Relaxed);
    REALDEV_HR[k].store(hr as u32 as u64, Relaxed);
}

fn realdev_kind_counts() -> String {
    let mut s = String::from("REALDEVCOUNTS");
    for (k, c) in REALDEV_KINDCOUNT.iter().enumerate() {
        let v = c.load(Relaxed);
        if v != 0 {
            s.push_str(&format!(" k{k}={v}"));
        }
    }
    s
}

fn realdev_ring_dump() -> String {
    let total = REALDEV_SEQ.load(Relaxed);
    let n = total.min(RECTALDEV_RING_N);
    let start = total - n;
    let mut s = format!("REALDEVRING count={total} last[{start}..{total}]:");
    for k in start..total {
        let i = k % REALDEV_RING_LEN;
        s.push_str(&format!(
            " [k{} t={} tid={} a={:#x} b={:#x} hr={:#x}]",
            REALDEV_KIND[i].load(Relaxed),
            REALDEV_T[i].load(Relaxed),
            REALDEV_TID[i].load(Relaxed),
            REALDEV_A[i].load(Relaxed),
            REALDEV_B[i].load(Relaxed),
            REALDEV_HR[i].load(Relaxed)
        ));
    }
    s
}

const RECTALDEV_RING_N: usize = 8192;

unsafe extern "system" fn realdev_reason_tramp(this: *mut c_void) -> i32 {
    let orig_vtbl = REALDEV_ORIG_DEV_VTBL.load(Relaxed);
    let f: unsafe extern "system" fn(*mut c_void) -> i32 =
        unsafe { core::mem::transmute(*(orig_vtbl as *const usize).add(7)) };
    let hr = unsafe { f(this) };
    realdev_note(1, 0, 0, hr);
    hr
}

unsafe extern "system" fn realdev_create_queue_tramp(
    this: *mut c_void,
    desc: *const c_void,
    iid: *const Guid,
    out: *mut *mut c_void,
) -> i32 {
    // J9h DIAG sink (RTC_DIAG_QCREATE_SINK_AFTER=N): after N genuine creates,
    // fail further ones with E_FAIL (non-fatal class) WITHOUT forwarding.
    // Discriminates latch-at-sync (checkpoint create finalizes deferred
    // INVALID_CALL) from timer latch; also proves/disproves clone traversal.
    static QCOUNT: AtomicU32 = AtomicU32::new(0);
    static SINK_AFTER: OnceLock<i64> = OnceLock::new();
    let sink_after = *SINK_AFTER.get_or_init(|| {
        std::env::var("RTC_DIAG_QCREATE_SINK_AFTER")
            .ok()
            .and_then(|v| v.parse().ok())
            .unwrap_or(-1)
    });
    let n = QCOUNT.fetch_add(1, Relaxed);
    if sink_after >= 0 && (n as i64) > sink_after {
        realdev_note(2, 0, desc as u64, E_FAIL);
        return E_FAIL;
    }
    let orig_vtbl = REALDEV_ORIG_DEV_VTBL.load(Relaxed);
    let f: unsafe extern "system" fn(*mut c_void, *const c_void, *const Guid, *mut *mut c_void) -> i32 =
        unsafe { core::mem::transmute(*(orig_vtbl as *const usize).add(8)) };
    let hr = unsafe { f(this, desc, iid, out) };
    let q = if hr >= 0 && !out.is_null() { unsafe { *out } } else { core::ptr::null_mut() };
    realdev_note(2, q as u64, desc as u64, hr);
    if !q.is_null() {
        unsafe { realdev_hook_queue(q) };
    }
    hr
}

unsafe fn realdev_hook_queue(q: *mut c_void) {
    static CLONES: Mutex<Vec<usize>> = Mutex::new(Vec::new());
    if REALDEV_ORIG_Q_VTBL.load(Relaxed) == 0 {
        REALDEV_ORIG_Q_VTBL.store(*(q as *const usize), Relaxed);
    }
    let cur = *(q as *const usize);
    {
        let g = CLONES.lock().unwrap_or_else(|e| e.into_inner());
        if g.contains(&cur) {
            return;
        }
    }
    if !readable(cur, 64 * 8) {
        return;
    }
    let mut clone: Box<[usize; 64]> = Box::new([0; 64]);
    unsafe { core::ptr::copy_nonoverlapping(cur as *const usize, clone.as_mut_ptr(), 64) };
    clone[10] = realdev_exec_tramp as usize;
    clone[14] = realdev_signal_tramp as usize;
    clone[15] = realdev_wait_tramp as usize;
    let ptr = Box::into_raw(clone) as usize;
    CLONES.lock().unwrap_or_else(|e| e.into_inner()).push(ptr);
    *(q as *mut usize) = ptr;
}

unsafe extern "system" fn realdev_exec_tramp(this: *mut c_void, count: u32, lists: *const *mut c_void) {
    let orig_vtbl = REALDEV_ORIG_Q_VTBL.load(Relaxed);
    let f: unsafe extern "system" fn(*mut c_void, u32, *const *mut c_void) =
        unsafe { core::mem::transmute(*(orig_vtbl as *const usize).add(10)) };
    unsafe { f(this, count, lists) };
    let first = if lists.is_null() { 0 } else { (unsafe { *lists }) as u64 };
    realdev_note(3, count as u64, first, 0);
}

unsafe extern "system" fn realdev_signal_tramp(this: *mut c_void, fence: *mut c_void, value: u64) -> i32 {
    let orig_vtbl = REALDEV_ORIG_Q_VTBL.load(Relaxed);
    let f: unsafe extern "system" fn(*mut c_void, *mut c_void, u64) -> i32 =
        unsafe { core::mem::transmute(*(orig_vtbl as *const usize).add(14)) };
    let hr = unsafe { f(this, fence, value) };
    realdev_note(4, value, fence as u64, hr);
    hr
}

unsafe extern "system" fn realdev_wait_tramp(this: *mut c_void, fence: *mut c_void, value: u64) -> i32 {
    let orig_vtbl = REALDEV_ORIG_Q_VTBL.load(Relaxed);
    let f: unsafe extern "system" fn(*mut c_void, *mut c_void, u64) -> i32 =
        unsafe { core::mem::transmute(*(orig_vtbl as *const usize).add(15)) };
    let hr = unsafe { f(this, fence, value) };
    realdev_note(5, value, fence as u64, hr);
    hr
}

macro_rules! realdev_gen {
    ($name:ident, $slot:expr) => {
        unsafe extern "system" fn $name(
            this: *mut c_void,
            a1: usize,
            a2: usize,
            a3: usize,
            a4: usize,
            a5: usize,
            a6: usize,
            a7: usize,
        ) -> usize {
            let orig_vtbl = REALDEV_ORIG_DEV_VTBL.load(Relaxed);
            let f: unsafe extern "system" fn(*mut c_void, usize, usize, usize, usize, usize, usize, usize) -> usize =
                unsafe { core::mem::transmute(*(orig_vtbl as *const usize).add($slot)) };
            let r = unsafe { f(this, a1, a2, a3, a4, a5, a6, a7) };
            realdev_note(100 + $slot as u32, a1 as u64, a2 as u64, r as i32);
            r
        }
    };
}
realdev_gen!(realdev_gen9, 9);
realdev_gen!(realdev_gen10, 10);
realdev_gen!(realdev_gen11, 11);
realdev_gen!(realdev_gen12, 12);
realdev_gen!(realdev_gen13, 13);
realdev_gen!(realdev_gen14, 14);
realdev_gen!(realdev_gen15, 15);
realdev_gen!(realdev_gen16, 16);
realdev_gen!(realdev_gen17, 17);
/// Slot 18 (CreateShaderResourceView) on the real device: capture desc
/// format/dimension into the ring hr field (fmt | dim<<16) — the title's
/// PC-backend creates views directly on the real device, bypassing the
/// wrapper depth-SRV gate (MEASURED rdallA: k118 dominates the tail).
unsafe extern "system" fn realdev_gen18(
    this: *mut c_void,
    a1: usize,
    a2: usize,
    a3: usize,
    a4: usize,
    a5: usize,
    a6: usize,
    a7: usize,
) -> usize {
    let orig_vtbl = REALDEV_ORIG_DEV_VTBL.load(Relaxed);
    let f: unsafe extern "system" fn(*mut c_void, usize, usize, usize, usize, usize, usize, usize) -> usize =
        unsafe { core::mem::transmute(*(orig_vtbl as *const usize).add(18)) };
    let r = unsafe { f(this, a1, a2, a3, a4, a5, a6, a7) };
    let (fmt, dim) = if a2 != 0 && readable(a2, 8) {
        (
            unsafe { *(a2 as *const u32) },
            unsafe { *((a2 + 4) as *const u32) },
        )
    } else {
        (0, 0)
    };
    realdev_note(118, a1 as u64, a2 as u64, (fmt | (dim << 16)) as i32);
    r
}
realdev_gen!(realdev_gen19, 19);
realdev_gen!(realdev_gen20, 20);
realdev_gen!(realdev_gen21, 21);
realdev_gen!(realdev_gen22, 22);
realdev_gen!(realdev_gen23, 23);
realdev_gen!(realdev_gen24, 24);
realdev_gen!(realdev_gen25, 25);
realdev_gen!(realdev_gen26, 26);
realdev_gen!(realdev_gen27, 27);
realdev_gen!(realdev_gen28, 28);
realdev_gen!(realdev_gen29, 29);
realdev_gen!(realdev_gen30, 30);
realdev_gen!(realdev_gen31, 31);
realdev_gen!(realdev_gen32, 32);
realdev_gen!(realdev_gen33, 33);
realdev_gen!(realdev_gen34, 34);
realdev_gen!(realdev_gen35, 35);
realdev_gen!(realdev_gen36, 36);
realdev_gen!(realdev_gen37, 37);
realdev_gen!(realdev_gen38, 38);
realdev_gen!(realdev_gen39, 39);
realdev_gen!(realdev_gen40, 40);
realdev_gen!(realdev_gen41, 41);
realdev_gen!(realdev_gen42, 42);
realdev_gen!(realdev_gen43, 43);
realdev_gen!(realdev_gen44, 44);

fn realdev_gen_fns() -> [usize; 36] {
    [
        realdev_gen9 as usize, realdev_gen10 as usize, realdev_gen11 as usize, realdev_gen12 as usize,
        realdev_gen13 as usize, realdev_gen14 as usize, realdev_gen15 as usize, realdev_gen16 as usize,
        realdev_gen17 as usize, realdev_gen18 as usize, realdev_gen19 as usize, realdev_gen20 as usize,
        realdev_gen21 as usize, realdev_gen22 as usize, realdev_gen23 as usize, realdev_gen24 as usize,
        realdev_gen25 as usize, realdev_gen26 as usize, realdev_gen27 as usize, realdev_gen28 as usize,
        realdev_gen29 as usize, realdev_gen30 as usize, realdev_gen31 as usize, realdev_gen32 as usize,
        realdev_gen33 as usize, realdev_gen34 as usize, realdev_gen35 as usize, realdev_gen36 as usize,
        realdev_gen37 as usize, realdev_gen38 as usize, realdev_gen39 as usize, realdev_gen40 as usize,
        realdev_gen41 as usize, realdev_gen42 as usize, realdev_gen43 as usize, realdev_gen44 as usize,
    ]
}

pub(crate) fn realdev_orig_slot8() -> Option<usize> {
    // Wait briefly for the hook install (orig vtbl recorded there); also
    // accept the unhooked object vtbl if hook is off.
    for _ in 0..200 {
        let v = REALDEV_ORIG_DEV_VTBL.load(Relaxed);
        if v != 0 {
            return Some(unsafe { *(v as *const usize).add(8) });
        }
        let w = WRAPPER.load(Relaxed);
        if w != 0 {
            let real = unsafe { (*(w as *const DevWrap)).real };
            if !real.is_null() {
                let vt = unsafe { *(real as *const usize) };
                if vt != 0 {
                    return Some(unsafe { *(vt as *const usize).add(8) });
                }
            }
        }
        std::thread::sleep(std::time::Duration::from_millis(10));
    }
    None
}

fn realdev_hook_install(real: *mut c_void) {
    if !realdev_hook_enabled() || real.is_null() {
        return;
    }
    unsafe {
        let cur = *(real as *const usize);
        if !readable(cur, 256 * 8) {
            return;
        }
        REALDEV_ORIG_DEV_VTBL.store(cur, Relaxed);
        let mut clone: Box<[usize; 256]> = Box::new([0; 256]);
        core::ptr::copy_nonoverlapping(cur as *const usize, clone.as_mut_ptr(), 256);
        clone[7] = realdev_reason_tramp as usize;
        clone[8] = realdev_create_queue_tramp as usize;
        // J9h: generic log-only trampolines for all other device slots 9..44
        // (title PC-backend may call the real device directly — invisible before).
        for (i, f) in realdev_gen_fns().iter().enumerate() {
            clone[9 + i] = *f;
        }
        let ptr = Box::into_raw(clone) as *mut usize;
        *(real as *mut *mut usize) = ptr;
        crate::typed_common::trace_try(&format!(
            "REALDEVHOOK installed real={real:p} orig_vtbl={cur:#x} clone={ptr:p}"
        ));
    }
}

/// J9h DIAG (RTC_DIAG_WARP=1): create the real device on the WARP software
/// adapter (DXGI EnumWarpAdapter). Differential for the deferred
/// INVALID_CALL latch: flip vanishes on WARP -> NVIDIA-driver finalization
/// family (H1/H2); persists -> runtime/kernel rule.
fn warp_adapter() -> *mut c_void {
    const IID_FACTORY1: Guid = Guid {
        d1: 0x7b71_66ec, d2: 0x21c7, d3: 0x44ae, d4: [0xb2, 0x1a, 0xc9, 0xae, 0x32, 0x1a, 0xe3, 0x69],
    };
    const IID_ADAPTER: Guid = Guid {
        d1: 0x2411_e7e1, d2: 0x12ac, d3: 0x4ccf, d4: [0xbd, 0x14, 0x97, 0x98, 0xe8, 0x53, 0x4d, 0xc0],
    };
    unsafe {
        let name: Vec<u16> = "dxgi.dll\0".encode_utf16().collect();
        let h = LoadLibraryExW(name.as_ptr(), null_mut(), LOAD_LIBRARY_SEARCH_SYSTEM32);
        if h.is_null() {
            return null_mut();
        }
        let p = GetProcAddress(h, b"CreateDXGIFactory1\0".as_ptr());
        if p.is_null() {
            return null_mut();
        }
        let mk: unsafe extern "system" fn(*const Guid, *mut *mut c_void) -> i32 =
            core::mem::transmute(p);
        let mut fac: *mut c_void = null_mut();
        if mk(&IID_FACTORY1, &mut fac) < 0 || fac.is_null() {
            return null_mut();
        }
        let vt = *(fac as *const *const usize);
        // J9h: probe-proven enumeration (tools/scratch/q1_probes.rs warp1):
        // EnumAdapters slot 7 + GetDesc slot 8, WARP = VendorId 0x1414.
        // (EnumWarpAdapter slot 13 -> hr=1 null; EnumAdapters1/GetDesc1 crashed.)
        let enum_adapters: unsafe extern "system" fn(*mut c_void, u32, *mut *mut c_void) -> i32 =
            core::mem::transmute(*vt.add(7));
        let mut ad: *mut c_void = null_mut();
        let mut hr = -1i32;
        for i in 0..8u32 {
            let mut cand: *mut c_void = null_mut();
            hr = enum_adapters(fac, i, &mut cand);
            if hr < 0 || cand.is_null() {
                break;
            }
            let avt = *(cand as *const *const usize);
            let get_desc: unsafe extern "system" fn(*mut c_void, *mut u8) =
                core::mem::transmute(*avt.add(8));
            let mut desc = [0u8; 320];
            get_desc(cand, desc.as_mut_ptr());
            let vendor = u32::from_le_bytes([desc[256], desc[257], desc[258], desc[259]]);
            crate::typed_common::trace_try(&format!("WARPDBG adapter{i} vendor={vendor:#x}"));
            if vendor == 0x1414 {
                ad = cand;
                break;
            }
            let rel: unsafe extern "system" fn(*mut c_void) -> u32 =
                core::mem::transmute(*avt.add(2));
            rel(cand);
        }
        crate::typed_common::trace_try(&format!("WARPDBG enum hr={hr:#x} ad={ad:p}"));
        // factory ref dropped by leak-keep (diag process is short-lived); adapter kept by caller
        let rel: unsafe extern "system" fn(*mut c_void) -> u32 = core::mem::transmute(*vt.add(2));
        rel(fac);
        if hr < 0 { null_mut() } else { ad }
    }
}

fn warp_on() -> bool {
    static F: OnceLock<bool> = OnceLock::new();
    *F.get_or_init(|| std::env::var("RTC_DIAG_WARP").map(|v| v == "1").unwrap_or(false))
}

pub unsafe extern "system" fn d3d12_xbox_create_device(
    adapter: *mut c_void,
    params: *const c_void,
    iid: *const Guid,
    out: *mut *mut c_void,
) -> i32 {
    ensure_vtbl();
    install_overrides();
    dlog!(
        "D3D12XboxCreateDevice adapter={:p} params={:p} iid={} out={:p}",
        adapter,
        params,
        if iid.is_null() { "null".to_string() } else { fmt_guid(&*iid) },
        out
    );
    if out.is_null() || iid.is_null() {
        return E_POINTER;
    }
    *out = null_mut();

    let g = *iid;
    if !(g == IID_XBOX_DEV || g == IID_PC_DEV || g == IID_UNKNOWN) {
        dlog!("create: unexpected iid -> E_NOINTERFACE");
        return E_NOINTERFACE;
    }

    let Some(create) = real_create() else { return E_FAIL };

    if debug_layer_enabled() {
        enable_debug_layer();
    }

    let mut real: *mut c_void = null_mut();
    let warp_ad = if warp_on() { warp_adapter() } else { null_mut() };
    if warp_on() {
        crate::typed_common::trace_try(&format!("WARP adapter={warp_ad:p}"));
    }
    let hr = create(warp_ad, FEATURE_LEVEL_12_0, &IID_PC_DEV, &mut real);
    dlog!("REAL D3D12CreateDevice level={:#x} dev={:p} -> {:#x}", FEATURE_LEVEL_12_0, real, hr as u32);
    if hr < 0 || real.is_null() {
        return if hr < 0 { hr } else { E_FAIL };
    }
    if debug_breaks_cleared() {
        clear_debug_breaks(real);
        subst_log("debug layer on; CORRUPTION/ERROR breaks cleared");
    }
    dred_enable(real);
    realdev_hook_install(real);

    let w = Box::into_raw(Box::new(DevWrap {
        vtbl: vtbl_ptr(),
        real,
        refs: AtomicU32::new(1),
        freed: AtomicU32::new(0),
    }));
    WRAPPER.store(w as usize, Relaxed);
    dev_watch_start();
    dlog!("wrapper={:p} real={:p} vtbl={:p} (160 slots)", w, real, vtbl_ptr());
    crate::vt_audit::register(w as usize, real as usize, "DEV");
    crate::vt_audit::audit("DEV", w as usize, vtbl_ptr(), SLOT_COUNT);

    self_test(w);

    *out = w as *mut c_void;
    S_OK
}

unsafe fn self_test(w: *mut DevWrap) {
    let real = (*w).real;
    let rvt = *(real as *const *const usize);

    type PcFn = unsafe extern "system" fn(*mut c_void, *mut HeapProps, u32, u32) -> *mut HeapProps;
    type ImgFn = unsafe extern "system" fn(*mut HeapProps, *mut c_void, u32, u32) -> *mut HeapProps;

    for heap_type in 1..=3u32 {
        let pc: PcFn = core::mem::transmute(*rvt.add(26));
        let mut a = SENTINEL;
        let ra = pc(real, &mut a, 1, heap_type);

        let img: ImgFn = core::mem::transmute(*(*w).vtbl.add(26));
        let mut b = SENTINEL;
        let rb = img(&mut b, w as *mut c_void, 1, heap_type);

        let ok = a == b && a != SENTINEL && ra == &mut a as *mut _ && rb == &mut b as *mut _;
        dlog!(
            "SELFTEST GetCustomHeapProperties(1,{}) pc={:?} via_wrapper={:?} -> {}",
            heap_type, a, b, if ok { "OK" } else { "MISMATCH" }
        );
    }
}

const IID_PC_QUEUE: Guid = Guid {
    d1: 0x0ec8_70a6,
    d2: 0x5d7e,
    d3: 0x4c22,
    d4: [0x8c, 0xfc, 0x5b, 0xaa, 0xe0, 0x76, 0x16, 0xed],
};

#[repr(C)]
struct QueueDescPc {
    ty: u32,
    priority: i32,
    flags: u32,
    node_mask: u32,
}

type CreateQueueFn =
    unsafe extern "system" fn(*mut c_void, *const QueueDescPc, *const Guid, *mut *mut c_void) -> i32;

unsafe extern "system" fn create_queue_x(
    this: *mut c_void,
    desc: *const u32,
    iid: *const Guid,
    out: *mut *mut c_void,
) -> i32 {
    pc_ring_note(48, this as usize, desc as usize, iid as usize, out as usize);
    if desc.is_null() || out.is_null() {
        return E_POINTER;
    }
    *out = null_mut();
    if !readable(desc as usize, 16) {
        dlog!("DEV CreateCommandQueueX desc={:p} unreadable -> E_INVALIDARG", desc);
        return E_INVALIDARG;
    }
    let d = unsafe { core::slice::from_raw_parts(desc, 4) };
    let pc = QueueDescPc { ty: d[0], priority: 0, flags: d[3], node_mask: 1 };
    let asked = if iid.is_null() { "null".to_string() } else { fmt_guid(&unsafe { *iid }) };
    let w = unsafe { &*(this as *const DevWrap) };
    let vt = unsafe { *(w.real as *const *const usize) };
    let f: CreateQueueFn = unsafe { core::mem::transmute(*vt.add(8)) };
    let hr = unsafe { f(w.real, &pc, &IID_PC_QUEUE, out) };
    let raw = if out.is_null() { null_mut() } else { unsafe { *out } };
    dlog!(
        "DEV CreateCommandQueueX xbox_desc=[{},{},{},{}] asked={} -> pc_desc={{ty={},prio=0,flags={},node=1}} hr={:#x} raw={:p}",
        d[0], d[1], d[2], d[3], asked, pc.ty, pc.flags, hr as u32, raw
    );
    if hr >= 0 && !raw.is_null() {
        unsafe { objwrap::bind_from_header(Kind::Queue, raw) };
        unsafe { *out = objwrap::wrap(Kind::Queue, raw) };
    }
    hr
}

type CreateAllocatorFn =
    unsafe extern "system" fn(*mut c_void, u32, *const Guid, *mut *mut c_void) -> i32;
type CreateFenceFn =
    unsafe extern "system" fn(*mut c_void, u64, u32, *const Guid, *mut *mut c_void) -> i32;

type CreateDescriptorHeapFn =
    unsafe extern "system" fn(*mut c_void, *const u32, *const Guid, *mut *mut c_void) -> i32;

unsafe extern "system" fn create_descriptor_heap_x(
    this: *mut c_void,
    desc: *const u32,
    iid: *const Guid,
    out: *mut *mut c_void,
) -> i32 {
    // J1: overridden slots never pass through fwd_common!'s log_call.
    pc_ring_note(14, this as usize, desc as usize, iid as usize, out as usize);
    if out.is_null() {
        return E_POINTER;
    }
    *out = null_mut();
    let asked = if iid.is_null() { "null".to_string() } else { fmt_guid(&unsafe { *iid }) };
    let words = if desc.is_null() || !readable(desc as usize, 32) {
        None
    } else {
        let d = unsafe { core::slice::from_raw_parts(desc, 8) };
        Some([d[0], d[1], d[2], d[3], d[4], d[5], d[6], d[7]])
    };
    let w = unsafe { &*(this as *const DevWrap) };
    let vt = unsafe { *(w.real as *const *const usize) };
    let f: CreateDescriptorHeapFn = core::mem::transmute(unsafe { *vt.add(14) });

    let mut pc;
    let mut use_desc = desc;
    if let Some(d) = words {
        pc = d;
        if d[0] == 0 && d[1] > 1_000_000 {
            pc[1] = 1_000_000;
            use_desc = pc.as_ptr();
            dlog!("DEV CreateDescriptorHeap clamp type=0 count {} -> 1000000 (PC limit)", d[1]);
        }
        if d[0] == 4 {
            subst_log(&format!(
                "heap type=4 (console unbounded sampler) count={} flags={:#x} node={}",
                d[1], d[2], d[3]
            ));
            if sampler_unbounded_enabled() {
                pc[0] = 1;
                if pc[1] == 0 {
                    pc[1] = 2048;
                }
                use_desc = pc.as_ptr();
                subst_log(&format!("heap type=4 -> SAMPLER count={} (translated)", pc[1]));
            }
        }
    }
    let hr = unsafe { f(w.real, use_desc, iid, out) };
    let raw = unsafe { *out };
    if let Some(d) = words {
        // P-0035 (DESCHEAP): the 16 bytes past the 16-byte console desc are a placement
        // candidate {address, size}; the reference says size == count * increment(kind).
        let (addr, size) = (d[4] as u64 | ((d[5] as u64) << 32), d[6] as u64 | ((d[7] as u64) << 32));
        let step = match d[0] { 0 => 32u64, 1 => 16, 2 | 3 => 128, _ => 0 };
        let expect = step * d[1].max(1) as u64;
        dlog!(
            "DESCHEAP create type={} count={} flags={:#x} node={} placement_addr={addr:#x} \
             placement_size={size:#x} expect={expect:#x} placed={} hr={hr:#x}",
            d[0], d[1], d[2], d[3], addr != 0 && size == expect
        );
    }
    if hr >= 0 && !raw.is_null() {
        let vt = unsafe { *(raw as *const *const usize) };
        let core = unsafe { crate::runtime::GetModuleHandleW(UTF16_D3D12CORE.as_ptr()) } as usize;
        let slot = |i: usize| unsafe { *vt.add(i) };
        dlog!(
            "DEV heap vt={:p} core_base={:#x} [8]={:#x} [9]={:#x} [10]={:#x}",
            vt, core, slot(8).wrapping_sub(core), slot(9).wrapping_sub(core), slot(10).wrapping_sub(core)
        );
        // P-0036 REFUTED "the console heap base is the placement address": the flag that tried it
        // (RTC_DESC_HEAP_CONSOLE) is gone, so `console_start` stays 0 and the wrapper keeps its own
        // base. The console placement contract itself (16 bytes past the desc, size == count *
        // increment) is still recognised below for the sanity line and the allocator note.
        let console_start = 0usize;
        let mut desc4 = [0u32; 4];
        if let Some(d) = words {
            desc4 = [d[0], d[1], d[2], d[3]];
        }
        unsafe { *out = crate::heapwrap::wrap_console(raw, console_start, desc4) };
        // J9h: capacity record for the title-visible console heap (wrapper CPU
        // base + console increments), consumed by viewcap_check in view overrides.
        if let Some(d) = words {
            let step = console_increment(d[0]).unwrap_or(0) as usize;
            let num = if d[0] == 4 && d[1] == 0 { 2048 } else { d[1] };
            let cpu = unsafe { crate::heapwrap::heap_get_cpu_handle(*out) } as usize;
            if step > 0 && cpu != 0 {
                let mut recorded = false;
                if let Ok(mut g) = HEAPCAP.lock() {
                    if g.len() < 128 {
                        g.push((*out as usize, d[0], num, cpu, step));
                        recorded = true;
                    }
                }
                if recorded {
                    crate::typed_common::trace_try(&format!(
                        "HEAPCAP heap={:p} ty={} num={num} base={cpu:#x} inc={step} t_ms={}",
                        *out,
                        d[0],
                        crate::typed_common::tick_ms()
                    ));
                }
            }
        }
        // P-0038 В§1.1: one line that proves the placement recognition in a SINGLE run вЂ” the
        // address read from the console tail, the base the heap wrapper will hand out, and both
        // getters as the title would see them. Equal values mean the tail was recognised; a
        // mismatch means the tail was garbage and any conclusion drawn from it is invalid.
        if let Some(d) = words {
            let addr = d[4] as u64 | ((d[5] as u64) << 32);
            let size = d[6] as u64 | ((d[7] as u64) << 32);
            let step = console_increment(d[0]).unwrap_or(0) as u64;
            let placed = step != 0 && addr != 0 && size == step.saturating_mul(d[1].max(1) as u64);
            if placed {
                let h = unsafe { *out };
                let cpu = unsafe { crate::heapwrap::heap_get_cpu_handle(h) };
                let gpu = unsafe { crate::heapwrap::heap_get_gpu_handle(h) };
                dlog!(
                    "DESCHEAP sanity placement_addr={addr:#x} placement_size={size:#x} start={console_start:#x} \
                     getcpu={cpu:#x} getgpu={gpu:#x} cpu_eq_placement={} gpu_eq_placement={} cpu_eq_gpu={}",
                    cpu as u64 == addr,
                    gpu as u64 == addr,
                    cpu == gpu
                );
            }
        }
    }
    match words {
        Some(d) => dlog!(
            "DEV CreateDescriptorHeap desc=[{:#x},{:#x},{:#x},{:#x},{:#x},{:#x},{:#x},{:#x}] asked={} hr={:#x} raw={:p}",
            d[0], d[1], d[2], d[3], d[4], d[5], d[6], d[7], asked, hr as u32, raw
        ),
        None => dlog!(
            "DEV CreateDescriptorHeap desc=null asked={} hr={:#x} raw={:p}",
            asked, hr as u32, raw
        ),
    }
    crate::null_ring::note(14, hr, unsafe { *out as usize });
    hr
}

unsafe extern "system" fn create_queue_base_x(
    this: *mut c_void,
    desc: *mut c_void,
    iid: *const Guid,
    out: *mut *mut c_void,
) -> i32 {
    pc_ring_note(8, this as usize, desc as usize, iid as usize, out as usize);
    if out.is_null() {
        return E_POINTER;
    }
    *out = null_mut();
    let w = unsafe { &*(this as *const DevWrap) };
    let vt = unsafe { *(w.real as *const *const usize) };
    let f: CreateQueueFn = unsafe { core::mem::transmute(*vt.add(8)) };
    let hr = unsafe { f(w.real, desc as *const QueueDescPc, iid, out) };
    let raw = unsafe { *out };
    dlog!("DEV CreateCommandQueue(base) hr={:#x} raw={:p}", hr as u32, raw);
    if hr >= 0 && !raw.is_null() {
        unsafe { objwrap::bind_from_header(Kind::Queue, raw) };
        unsafe { *out = objwrap::wrap(Kind::Queue, raw) };
    }
    hr
}

unsafe extern "system" fn create_allocator_base_x(
    this: *mut c_void,
    ty: u32,
    iid: *const Guid,
    out: *mut *mut c_void,
) -> i32 {
    pc_ring_note(9, this as usize, ty as usize, iid as usize, out as usize);
    if out.is_null() {
        return E_POINTER;
    }
    *out = null_mut();
    let w = unsafe { &*(this as *const DevWrap) };
    let vt = unsafe { *(w.real as *const *const usize) };
    let f: CreateAllocatorFn = unsafe { core::mem::transmute(*vt.add(9)) };
    let hr = unsafe { f(w.real, ty, iid, out) };
    let raw = unsafe { *out };
    dlog!("DEV CreateCommandAllocator type={} hr={:#x} raw={:p}", ty, hr as u32, raw);
    if hr >= 0 && !raw.is_null() {
        unsafe { objwrap::bind_from_header(Kind::Allocator, raw) };
        let wrapped = unsafe { objwrap::wrap(Kind::Allocator, raw) };

        unsafe { objwrap::set_aux(wrapped, ty as u64 + 1) };
        unsafe { *out = wrapped };
    }
    hr
}

unsafe extern "system" fn create_fence_x(
    this: *mut c_void,
    initial: u64,
    flags: u32,
    iid: *const Guid,
    out: *mut *mut c_void,
) -> i32 {
    pc_ring_note(36, this as usize, initial as usize, flags as usize, out as usize);
    if out.is_null() {
        return E_POINTER;
    }
    *out = null_mut();
    let w = unsafe { &*(this as *const DevWrap) };
    let vt = unsafe { *(w.real as *const *const usize) };
    let f: CreateFenceFn = unsafe { core::mem::transmute(*vt.add(36)) };
    let hr = unsafe { f(w.real, initial, flags, iid, out) };
    let raw = unsafe { *out };
    dlog!("DEV CreateFence initial={} flags={:#x} hr={:#x} raw={:p}", initial, flags, hr as u32, raw);
    if hr >= 0 && !raw.is_null() {
        unsafe { objwrap::bind_from_header(Kind::Fence, raw) };
        let wrapped = unsafe { objwrap::wrap(Kind::Fence, raw) };
        subst_log(&format!("fence wrap={wrapped:p} real={raw:p}"));
        unsafe { *out = wrapped };
    }
    crate::null_ring::note(36, hr, unsafe { *out as usize });
    hr
}

const MAX_DESCS: usize = crate::alloc_info::MAX_DESCS;
const PAGE_NOACCESS: u32 = 0x01;
const PAGE_GUARD: u32 = 0x100;

pub(crate) fn readable(addr: usize, len: usize) -> bool {
    if addr == 0 || len == 0 {
        return false;
    }
    let end = match addr.checked_add(len) {
        Some(e) => e,
        None => return false,
    };
    let mut mbi = MemoryBasicInformation::default();
    let got = unsafe {
        VirtualQuery(addr as *const c_void, &mut mbi, core::mem::size_of::<MemoryBasicInformation>())
    };
    got == core::mem::size_of::<MemoryBasicInformation>()
        && mbi.state == MEM_COMMIT
        && mbi.protect & (PAGE_NOACCESS | PAGE_GUARD) == 0
        && end <= mbi.base_address.saturating_add(mbi.region_size)
}

pub(crate) fn writable(addr: usize, len: usize) -> bool {
    if addr == 0 || len == 0 {
        return false;
    }
    let end = match addr.checked_add(len) {
        Some(e) => e,
        None => return false,
    };
    let mut mbi = MemoryBasicInformation::default();
    let got = unsafe {
        VirtualQuery(addr as *const c_void, &mut mbi, core::mem::size_of::<MemoryBasicInformation>())
    };
    got == core::mem::size_of::<MemoryBasicInformation>()
        && mbi.state == MEM_COMMIT
        && mbi.protect & 0xCC != 0
        && mbi.protect & (PAGE_NOACCESS | PAGE_GUARD) == 0
        && end <= mbi.base_address.saturating_add(mbi.region_size)
}

fn slot25_args() -> bool {
    static FLAG: OnceLock<bool> = OnceLock::new();
    *FLAG.get_or_init(|| env_flag(&["RTC_SLOT25_ARGS"]))
}

fn trace25(line: &str) {
    if !env_flag(&["RTC_SLOT25_TRACE"]) {
        return;
    }
    use std::io::Write as _;
    let dir = std::env::var("RTC_PROXY_TRACE_DIR")
        .ok()
        .filter(|d| !d.is_empty())
        .or_else(|| std::env::var("LOCALAPPDATA").ok().map(|d| format!("{d}\\rtc\\logs")));
    let Some(dir) = dir else { return };
    let _ = std::fs::create_dir_all(&dir);
    if let Ok(mut f) = std::fs::OpenOptions::new()
        .create(true)
        .append(true)
        .open(format!("{dir}\\slot25.log"))
    {
        let _ = writeln!(f, "{line}");
    }
}

unsafe extern "system" fn get_resource_allocation_info_x(
    out: *mut [u64; 2],
    _this: *mut c_void,
    _visible_mask: u32,
    count: u32,
    descs: *const u8,
    _arg6: *const u8,
) -> *mut [u64; 2] {
    pc_ring_note(25, _this as usize, count as usize, descs as usize, 0);
    if out.is_null() {
        return out;
    }
    let mut parsed = [crate::alloc_info::ResourceDesc::from_bytes(&[0; 56]); MAX_DESCS];
    let n = (count as usize).min(MAX_DESCS);
    let mut ok = count > 0 && count as usize <= MAX_DESCS;
    for i in 0..n {
        match unsafe { crate::alloc_info::ResourceDesc::read(descs.add(i * 56)) } {
            Some(d) => parsed[i] = d,
            None => {
                ok = false;
                break;
            }
        }
    }
    let answer = if ok {
        crate::alloc_info::for_descs(&parsed[..n])
    } else {
        crate::alloc_info::FAILED
    };
    unsafe { out.write([answer.size, answer.alignment]) };
    unsafe {
        trace25(&format!(
            "slot25 count={count} desc0={:?} -> size={:#x} align={:#x}",
            parsed[0], answer.size, answer.alignment
        ))
    };
    out
}

#[derive(Clone, Copy, PartialEq, Eq)]
enum Alloc2Mode {
    Off,
    Pc,
    Model,
}

fn alloc2_mode() -> Alloc2Mode {
    static MODE: OnceLock<Alloc2Mode> = OnceLock::new();
    *MODE.get_or_init(|| {
        // S9: parse "model" FIRST — env_flag("1")-first made the Model arm
        // unreachable (RTC_DEV_ALLOC2=model silently meant Off).
        match std::env::var("RTC_DEV_ALLOC2") {
            Ok(v) if v.eq_ignore_ascii_case("model") => Alloc2Mode::Model,
            Ok(v) if flag_is_on(Some(&v)) => Alloc2Mode::Pc,
            _ => Alloc2Mode::Off,
        }
    })
}

fn alloc2_enabled() -> bool {
    alloc2_mode() != Alloc2Mode::Off
}

const PC_SLOT_ALLOC2: usize = 68;

type Alloc2Fn = unsafe extern "system" fn(
    *mut c_void,
    *mut [u64; 2],
    u32,
    u32,
    *const u8,
    *mut u8,
) -> *mut [u64; 2];

static ALLOC2_RET: AtomicUsize = AtomicUsize::new(0);

#[unsafe(naked)]
unsafe extern "system" fn alloc2_entry() {
    core::arch::naked_asm!(
        "mov r10, [rsp]",
        "mov [rip + {slot}], r10",
        "jmp {f}",
        slot = sym ALLOC2_RET,
        f = sym get_resource_allocation_info2_x,
    );
}

fn trace_alloc2(line: &str) {
    static ON: OnceLock<bool> = OnceLock::new();
    if !*ON.get_or_init(|| env_flag(&["RTC_DEV_ALLOC2_TRACE"])) {
        return;
    }
    use std::io::Write as _;
    let dir = std::env::var("RTC_PROXY_TRACE_DIR")
        .ok()
        .filter(|d| !d.is_empty())
        .or_else(|| std::env::var("LOCALAPPDATA").ok().map(|d| format!("{d}\\rtc\\logs")));
    let Some(dir) = dir else { return };
    let _ = std::fs::create_dir_all(&dir);
    if let Ok(mut f) = std::fs::OpenOptions::new()
        .create(true)
        .append(true)
        .open(format!("{dir}\\alloc2.log"))
    {
        let _ = writeln!(f, "{line}");
    }
}

fn xbox_desc_to_pc(src: &[u8; 64]) -> [u8; 64] {
    let mut d = *src;
    let flags = u32::from_le_bytes(src[48..52].try_into().unwrap()) & PC_RESOURCE_FLAGS_MASK;
    d[48..52].copy_from_slice(&flags.to_le_bytes());

    let layout = u32::from_le_bytes(src[44..48].try_into().unwrap());
    let pc_layout = if layout <= 3 { layout } else { 0 };
    d[44..48].copy_from_slice(&pc_layout.to_le_bytes());
    d[52..64].fill(0);
    d
}

unsafe extern "system" fn get_resource_allocation_info2_x(
    out: *mut [u64; 2],
    this: *mut c_void,
    visible_mask: u32,
    count: u32,
    descs: *const u8,
    info1: *mut u8,
) -> *mut [u64; 2] {
    pc_ring_note(0x6c, this as usize, count as usize, descs as usize, 0);
    if out.is_null() {
        return out;
    }
    trace_alloc2(&format!(
        "enter ret={:#x} out={out:p} this={this:p} visible={visible_mask:#x} count={count} \
         descs={descs:p} info1={info1:p}",
        ALLOC2_RET.load(Relaxed)
    ));

    let array_ok = count > 0
        && count as usize <= MAX_DESCS
        && readable(descs as usize, count as usize * 64);
    if !array_ok {
        unsafe { out.write([u64::MAX, 0]) };
        dlog!("DEV slot=0x6c alloc2 count={count} descs={descs:p} -> documented failure (array)");
        trace_alloc2("answer u64::MAX (description array refused)");
        pso_thread::note(108, E_INVALIDARG, u64::MAX);
        return out;
    }

    let raw = hex(unsafe { core::slice::from_raw_parts(descs, 64) });

    // S9: PC D3D12_RESOURCE_DESC1 stride is 72, not 64 — with count>=2 the PC
    // read descs[1] from garbage offset and its answer was forwarded verbatim
    // unless poisoned (latent: measured evidence is all count=1 so far).
    let mut pc_descs = [[0u8; 72]; MAX_DESCS];
    for i in 0..count as usize {
        let src: &[u8; 64] = unsafe { &*(descs.add(i * 64) as *const [u8; 64]) };
        pc_descs[i][..64].copy_from_slice(&xbox_desc_to_pc(src));
    }
    let pc_descs_ptr = pc_descs.as_ptr() as *const u8;

    let mut pc_poisoned = false;
    if alloc2_mode() == Alloc2Mode::Pc && !this.is_null() {
        let w = unsafe { &*(this as *const DevWrap) };
        if !w.real.is_null() {
            let vt = unsafe { *(w.real as *const *const usize) };
            let f: Alloc2Fn = unsafe { core::mem::transmute(*vt.add(PC_SLOT_ALLOC2)) };
            let r = unsafe { f(w.real, out, visible_mask, count, pc_descs_ptr, info1) };
            let answer = unsafe { *out };
            dlog!(
                "DEV slot=0x6c alloc2 pc visible={visible_mask:#x} count={count} raw={raw} \
                 -> size={:#x} align={:#x} info1={info1:p}",
                answer[0], answer[1]
            );
            trace_alloc2(&format!(
                "answer pc size={:#x} align={:#x} raw={raw}",
                answer[0], answer[1]
            ));
            // The real device returns this 16-byte struct through the SRET convention, so the
            // HRESULT is in EAX and is not reachable from Rust: record the VALUE, mark hr PENDING.
            pso_thread::note(108, pso_thread::PENDING, answer[0]);
            // B3: a poisoned answer must not reach the title вЂ” it asserts on it (IMG+0xabfe1b).
            // Fall through to the layer's own model instead of forwarding the refusal.
            if alloc2_no_poison() && alloc2_poisoned(answer[0]) {
                dlog!(
                    "DEV slot=0x6c alloc2 pc POISON size={:#x} align={:#x} -> model fallback (RTC_ALLOC2_NO_POISON=1)",
                    answer[0], answer[1]
                );
                pc_poisoned = true;
            } else {
                return r;
            }
        }
    }

    let n = count as usize;
    let zero = crate::alloc_info::ResourceDesc1::from_bytes(&[0; 64]);
    let mut parsed = [zero; MAX_DESCS];
    for i in 0..n {
        match unsafe { crate::alloc_info::ResourceDesc1::read(pc_descs_ptr.add(i * 72)) } {
            Some(d) => parsed[i] = d,
            None => {
                unsafe { out.write([u64::MAX, 0]) };
                trace_alloc2("answer u64::MAX (unreadable description)");
                return out;
            }
        }
    }

    if !info1.is_null() && !writable(info1 as usize, n * 24) {
        unsafe { out.write([u64::MAX, 0]) };
        dlog!("DEV slot=0x6c alloc2 count={count} info1={info1:p} -> documented failure (info1)");
        trace_alloc2("answer u64::MAX (info1 not writable)");
        return out;
    }
    let mut bases = [zero.base(); MAX_DESCS];
    for i in 0..n {
        bases[i] = parsed[i].base();
    }
    let mut places = [crate::alloc_info::Placement::default(); MAX_DESCS];
    match crate::alloc_info::place_descs(&bases[..n], &mut places[..n]) {
        Some(total) => {
            unsafe { out.write([total.size, total.alignment]) };
            if !info1.is_null() {
                for i in 0..n {
                    let p = places[i];
                    let at = unsafe { info1.add(i * 24) } as *mut u64;
                    unsafe {
                        at.write(p.offset);
                        at.add(1).write(p.alignment);
                        at.add(2).write(p.size);
                    }
                }
            }
            dlog!(
                "DEV slot=0x6c alloc2 model visible={visible_mask:#x} count={count} raw={raw} \
                 -> size={:#x} align={:#x} info1={info1:p} pc_poisoned={pc_poisoned}",
                total.size, total.alignment
            );
            trace_alloc2(&format!(
                "answer model size={:#x} align={:#x} raw={raw}",
                total.size, total.alignment
            ));
            pso_thread::note(108, S_OK, total.size);
        }
        None => {

            unsafe { out.write([u64::MAX, 0]) };
            dlog!(
                "DEV slot=0x6c alloc2 model visible={visible_mask:#x} count={count} raw={raw} \
                 -> documented failure {{u64::MAX, 0}}"
            );
            trace_alloc2("answer u64::MAX (documented failure)");
            pso_thread::note(108, E_FAIL, u64::MAX);
        }
    }
    out
}

const PC_RESOURCE_FLAGS: u32 = 0x1FF;

fn committed3_enabled() -> bool {
    static FLAG: OnceLock<bool> = OnceLock::new();
    *FLAG.get_or_init(|| env_flag(&["RTC_DEV_COMMITTED3"]))
}

fn state_for_layout(layout: u32) -> u32 {
    match layout {
        0 => 0,
        1 => 0xC00 | 0x40 | 0x80,
        2 => 0x4,
        3 => 0x8,
        4 => 0x10,
        5 => 0x20,
        6 => 0x40 | 0x80,
        7 => 0x800,
        8 => 0x400,
        11 => 0,
        _ => 0,
    }
}

type CommittedFn = unsafe extern "system" fn(
    *mut c_void,
    *const u32,
    u32,
    *const u8,
    u32,
    *const c_void,
    *const Guid,
    *mut *mut c_void,
) -> i32;

#[allow(clippy::too_many_arguments)]
unsafe extern "system" fn create_committed3_x(
    this: *mut c_void,
    heap: *const u32,
    heap_flags: u32,
    desc: *const u8,
    layout: u32,
    clear: *const c_void,
    protected: *mut c_void,
    castable_count: u32,
    _castable: *const u32,
    iid: *const Guid,
    out: *mut *mut c_void,
) -> i32 {
    // J6: wrapper owns the ledger note/fill (impl used to note itself).
    let seq = pc_ring_note(0x7f, this as usize, heap as usize, heap_flags as usize, desc as usize);
    let hr = unsafe {
        create_committed3_x_impl(
            this, heap, heap_flags, desc, layout, clear, protected, castable_count, _castable, iid, out,
        )
    };
    pc_ring_fill_ret(seq, hr);
    if hr >= 0 {
        ledger_note_success(desc);
    }
    hr
}

unsafe extern "system" fn create_committed3_x_impl(
    this: *mut c_void,
    heap: *const u32,
    heap_flags: u32,
    desc: *const u8,
    layout: u32,
    clear: *const c_void,
    protected: *mut c_void,
    castable_count: u32,
    _castable: *const u32,
    iid: *const Guid,
    out: *mut *mut c_void,
) -> i32 {
    subst_log("0x3f8 enter (CreateCommittedResource3)");
    if out.is_null() {
        return E_POINTER;
    }
    *out = null_mut();
    if !protected.is_null() || castable_count != 0 {
        dlog!(
            "DEV slot=0x3f8 protected={:p} castable={} -> E_NOTIMPL (mapping UNKNOWN)",
            protected, castable_count
        );
        return E_NOTIMPL;
    }
    if !readable(heap as usize, 20) || !readable(desc as usize, 56) {
        dlog!("DEV slot=0x3f8 unreadable heap={:p} desc={:p} -> E_INVALIDARG", heap, desc);
        return E_INVALIDARG;
    }
    let state = state_for_layout(layout);

    let mut pc_desc = [0u8; 56];
    unsafe { core::ptr::copy_nonoverlapping(desc, pc_desc.as_mut_ptr(), 56) };

    let console_flags = u32::from_le_bytes(pc_desc[48..52].try_into().unwrap());
    let pc_flags = console_flags & PC_RESOURCE_FLAGS;
    pc_desc[48..52].copy_from_slice(&pc_flags.to_le_bytes());

    let mut pc_heap_flags = heap_flags;
    if heap_flags & 0x8 != 0 {
        pc_heap_flags &= !0x8;
        dlog!("DEV slot=0x3f8 heap flag 0x8 (console allow-display) dropped: {:#x} -> {:#x}", heap_flags, pc_heap_flags);
    }
    let w = unsafe { &*(this as *const DevWrap) };
    let vt = unsafe { *(w.real as *const *const usize) };
    let f: CommittedFn = unsafe { core::mem::transmute(*vt.add(27)) };
    let mut hr = unsafe { f(w.real, heap, pc_heap_flags, pc_desc.as_ptr(), state, clear, iid, out) };
    if hr == E_INVALIDARG && !clear.is_null() && clear_retry_enabled() {
        subst_log(&format!(
            "committed3 create E_INVALIDARG with optimized clear {clear:p} -> retry without clear (dropped)"
        ));
        hr = unsafe { f(w.real, heap, pc_heap_flags, pc_desc.as_ptr(), state, null_mut(), iid, out) };
    }
    let hw = unsafe { core::slice::from_raw_parts(heap, 5) };
    let dw = unsafe { core::slice::from_raw_parts(desc as *const u32, 14) };
    dlog!(
        "DEV slot=0x3f8 layout={} -> state={:#x} flags={:#x} hr={:#x} out={:p} | heap=[{}, {}, {}, {}, {}] desc14=[{:#x},{:#x},{:#x},{:#x},{:#x},{:#x},{:#x},{:#x},{:#x},{:#x},{:#x},{:#x},{:#x},{:#x}]",
        layout, state, pc_heap_flags, hr as u32, unsafe { *out },
        hw[0], hw[1], hw[2], hw[3], hw[4],
        dw[0], dw[1], dw[2], dw[3], dw[4], dw[5], dw[6],
        dw[7], dw[8], dw[9], dw[10], dw[11], dw[12], dw[13]
    );
    if hr >= 0 && !(*out).is_null() {
        subst_log(&format!(
            "res_va committed3 res={:p} gpu={:#x}",
            unsafe { *out },
            unsafe { resource_gpu_va(*out) }
        ));
        unsafe { crate::reswrap::wrap_out(out, crate::reswrap::KIND_RESOURCE) };
    }
    crate::null_ring::note(0x7f, hr, unsafe { *out as usize });
    hr
}

const SLOT_COMPUTE_PSO: usize = 0x3e;

fn compute_pso_enabled() -> bool {
    static FLAG: OnceLock<bool> = OnceLock::new();
    *FLAG.get_or_init(|| env_flag(&["RTC_DEV_COMPUTE_PSO"]))
}

fn compute_pso_dump_enabled() -> bool {
    static FLAG: OnceLock<bool> = OnceLock::new();
    *FLAG.get_or_init(|| env_flag(&["RTC_DEV_COMPUTE_PSO_DUMP"]))
}

fn dump_compute_container(n: u32, head: ComputeHead) {
    if !compute_pso_dump_enabled() {
        return;
    }
    let len = head.size;

    if head.code.is_null() || len == 0 || len > 0x10_0000 || !readable(head.code as usize, len) {
        dlog!("DEV slot=0x1f0 (#{n}) container unreadable code={:p} size={len:#x}", head.code);
        return;
    }
    let bytes = unsafe { core::slice::from_raw_parts(head.code, len) };
    let head_hex = hex(&bytes[..bytes.len().min(0x20)]);
    let dir = std::env::var("RTC_PROXY_TRACE_DIR")
        .ok()
        .filter(|d| !d.is_empty())
        .or_else(|| std::env::var("LOCALAPPDATA").ok().map(|d| format!("{d}\\rtc\\logs")));
    if let Some(dir) = dir {
        let _ = std::fs::create_dir_all(&dir);
        let path = format!("{dir}\\compute-{n}-{len:#x}.bin");
        let _ = std::fs::write(&path, bytes);
        dlog!("DEV slot=0x1f0 (#{n}) container dumped size={len:#x} to {path} head={head_hex}");
    } else {
        dlog!("DEV slot=0x1f0 (#{n}) container size={len:#x} head={head_hex} (no trace dir)");
    }
}

#[repr(C)]
#[derive(Clone, Copy)]
struct ComputeHead {
    root: *mut c_void,
    code: *const u8,
    size: usize,
}
const _: () = {
    assert!(core::mem::size_of::<ComputeHead>() == 0x18);
    assert!(core::mem::offset_of!(ComputeHead, root) == 0x00);
    assert!(core::mem::offset_of!(ComputeHead, code) == 0x08);
    assert!(core::mem::offset_of!(ComputeHead, size) == 0x10);
};

#[repr(C)]
struct ComputePsoPc {
    root: *mut c_void,
    code: *const u8,
    code_size: usize,
    node_mask: u32,
    cached: *const c_void,
    cached_size: usize,
    flags: u32,
}
const _: () = {
    assert!(core::mem::size_of::<ComputePsoPc>() == 0x38);
    assert!(core::mem::offset_of!(ComputePsoPc, root) == 0x00);
    assert!(core::mem::offset_of!(ComputePsoPc, code) == 0x08);
    assert!(core::mem::offset_of!(ComputePsoPc, code_size) == 0x10);
    assert!(core::mem::offset_of!(ComputePsoPc, node_mask) == 0x18);
    assert!(core::mem::offset_of!(ComputePsoPc, cached) == 0x20);
    assert!(core::mem::offset_of!(ComputePsoPc, cached_size) == 0x28);
    assert!(core::mem::offset_of!(ComputePsoPc, flags) == 0x30);
};

type CreateComputePsoFn =
    unsafe extern "system" fn(*mut c_void, *const ComputePsoPc, *const Guid, *mut *mut c_void) -> i32;

fn compute_pso_desc(head: ComputeHead) -> Option<ComputePsoPc> {
    if head.root.is_null() || head.code.is_null() || head.size == 0 {
        return None;
    }
    Some(ComputePsoPc {
        root: head.root,
        code: head.code,
        code_size: head.size,
        node_mask: 1,
        cached: core::ptr::null(),
        cached_size: 0,
        flags: 0,
    })
}

fn parse_skip_sizes(value: &str) -> Vec<usize> {
    value
        .split(',')
        .filter_map(|t| {
            let t = t.trim();
            if let Some(hex) = t.strip_prefix("0x").or_else(|| t.strip_prefix("0X")) {
                usize::from_str_radix(hex, 16).ok()
            } else {
                t.parse::<usize>().ok()
            }
        })
        .collect()
}

fn pso_subst_all_on() -> bool {
    static F: OnceLock<bool> = OnceLock::new();
    *F.get_or_init(|| crate::devwrap::env_flag(&["RTC_DEV_PSO_SUBST_ALL"]))
}

fn compute_pso_substitute_sizes() -> &'static [usize] {
    static SIZES: OnceLock<Vec<usize>> = OnceLock::new();
    SIZES.get_or_init(|| {
        std::env::var("RTC_DEV_COMPUTE_PSO_SUBSTITUTE")
            .ok()
            .map(|v| parse_skip_sizes(&v))
            .unwrap_or_default()
    })
}

static LAST_COMPILED: std::sync::Mutex<Option<(usize, Vec<u8>)>> =
    std::sync::Mutex::new(None);

pub(crate) fn diag_line(msg: &str) {
    subst_log(msg)
}

fn subst_log(msg: &str) {
    if !crate::runtime::trace_enabled() {
        return;
    }
    if let Some(dir) = trace_dir_cached() {
        if let Ok(mut f) = std::fs::OpenOptions::new()
            .create(true)
            .append(true)
            .open(format!("{dir}\\substitute.log"))
        {
            use std::io::Write as _;
            let _ = writeln!(f, "{msg}");
        }
    }
}

fn cmdsig_dump_enabled() -> bool {
    static FLAG: OnceLock<bool> = OnceLock::new();
    *FLAG.get_or_init(|| env_flag(&["RTC_DEV_CMDSIG_DUMP"]))
}

type CreateCommandSignatureFn =
    unsafe extern "system" fn(*mut c_void, *const u8, *mut c_void, *const Guid, *mut *mut c_void) -> i32;

fn cmdsig_xlat_enabled() -> bool {
    static FLAG: OnceLock<bool> = OnceLock::new();
    *FLAG.get_or_init(|| env_flag(&["RTC_DEV_CMDSIG_XLAT"]))
}

const INDIRECT_TYPE_DISPATCH: u32 = 2;
const INDIRECT_TYPE_DISPATCH_L2: u32 = 105;

unsafe extern "system" fn create_command_signature_x(
    this: *mut c_void,
    desc: *const u8,
    root: *mut c_void,
    iid: *const Guid,
    out: *mut *mut c_void,
) -> i32 {
    static CALLS: AtomicU32 = AtomicU32::new(0);
    let n = CALLS.fetch_add(1, Relaxed) + 1;
    pc_ring_note(41, this as usize, desc as usize, root as usize, out as usize);
    // J9h A/B (RTC_DEV_CMDSIG_SKIP=1): fail cmdsig creates without forwarding.
    // Discriminator for the deferred INVALID_CALL latch (translated descs sync-
    // accepted by the driver, possibly latched at finalization).
    static CMDSIG_SKIP: OnceLock<bool> = OnceLock::new();
    if *CMDSIG_SKIP.get_or_init(|| crate::devwrap::env_flag(&["RTC_DEV_CMDSIG_SKIP"])) {
        if n <= 16 {
            crate::typed_common::trace_try(&format!("CMDSIGSKIP n={n} t_ms={}", crate::typed_common::tick_ms()));
        }
        if !out.is_null() {
            unsafe { *out = null_mut() };
        }
        return E_FAIL;
    }
    let dump = cmdsig_dump_enabled();
    let xlat = cmdsig_xlat_enabled();
    let mut owned: Vec<u8> = Vec::new();
    let mut desc_ptr = desc;

    if (dump || xlat) && !desc.is_null() && readable(desc as usize, 0x18) {
        let head = unsafe { core::slice::from_raw_parts(desc, 0x18) };
        let byte_stride = u32::from_le_bytes(head[0..4].try_into().unwrap());
        let num = u32::from_le_bytes(head[4..8].try_into().unwrap());
        let arr = usize::from_le_bytes(head[8..16].try_into().unwrap());
        let node = u32::from_le_bytes(head[16..20].try_into().unwrap());
        if num > 0 && num <= 16 && arr != 0 && readable(arr, 8 * num as usize) {
            let args = unsafe { core::slice::from_raw_parts(arr as *const u8, 8 * num as usize) };
            if dump {
                let mut blob = head.to_vec();
                blob.extend_from_slice(args);
                if let Some(dir) = trace_dir() {
                    let _ = std::fs::create_dir_all(&dir);
                    let path = format!("{dir}\\cmdsig-{n}.bin");
                    let _ = std::fs::write(&path, &blob);
                    subst_log(&format!(
                        "cmdsig #{n} byte_stride={byte_stride} num={num} node={node} root={root:p} \
                         args={} -> {path}",
                        hex_u32_pairs(args)
                    ));
                }
            }
            if xlat {
                let mut new_args = args.to_vec();
                let mut changed = 0u32;
                let mut refused = None;
                for i in 0..num as usize {
                    let t = u32::from_le_bytes(new_args[8 * i..8 * i + 4].try_into().unwrap());
                    let u = u32::from_le_bytes(new_args[8 * i + 4..8 * i + 8].try_into().unwrap());
                    if t == INDIRECT_TYPE_DISPATCH_L2 {
                        if u == 0 {
                            new_args[8 * i..8 * i + 4].copy_from_slice(&INDIRECT_TYPE_DISPATCH.to_le_bytes());
                            changed += 1;
                        } else {
                            refused = Some((t, u));
                        }
                    } else if t >= 100 {
                        refused = Some((t, u));
                    }
                }
                if let Some((t, u)) = refused {
                    subst_log(&format!(
                        "cmdsig #{n} byte_stride={byte_stride} num={num}: console type {t} flags={u:#x} \
                         has no PC form -> E_NOTIMPL (not guessed)"
                    ));
                    return E_NOTIMPL;
                }
                if changed > 0 {
                    owned.extend_from_slice(head);
                    owned.extend_from_slice(&new_args);
                    let new_arr = owned.as_ptr() as usize + 0x18;
                    owned[8..16].copy_from_slice(&(new_arr as u64).to_le_bytes());
                    desc_ptr = owned.as_ptr();
                    subst_log(&format!(
                        "cmdsig #{n} byte_stride={byte_stride} num={num}: translated {changed} \
                         DISPATCH_L2(flags=0) -> DISPATCH; args={}",
                        hex_u32_pairs(&new_args)
                    ));
                }
            }
        }
    }

    let w = &*(this as *const DevWrap);
    let vt = *(w.real as *const *const usize);
    let f: CreateCommandSignatureFn = core::mem::transmute(*vt.add(41));
    let hr = f(w.real, desc_ptr, root, iid, out);
    if dump || xlat {
        subst_log(&format!(
            "cmdsig #{n} -> hr={:#x} out={:#x}",
            hr as u32,
            if out.is_null() { 0usize } else { unsafe { *out as usize } }
        ));
    }
    hr
}

fn hex_u32_pairs(args: &[u8]) -> String {
    let mut s = String::new();
    for i in (0..args.len().saturating_sub(7)).step_by(8) {
        let t = u32::from_le_bytes(args[i..i + 4].try_into().unwrap());
        let u = u32::from_le_bytes(args[i + 4..i + 8].try_into().unwrap());
        if !s.is_empty() {
            s.push(',');
        }
        s.push_str(&format!("{t}:{u:#x}"));
    }
    s
}

fn trace_dir() -> Option<String> {
    std::env::var("RTC_PROXY_TRACE_DIR")
        .ok()
        .filter(|d| !d.is_empty())
        .or_else(|| std::env::var("LOCALAPPDATA").ok().map(|d| format!("{d}\\rtc\\logs")))
}

fn page_pool_enabled() -> bool {
    static FLAG: OnceLock<bool> = OnceLock::new();
    *FLAG.get_or_init(|| env_flag(&["RTC_DEV_PAGE_POOL"]))
}

static PAGE_POOLS: std::sync::Mutex<(usize, std::collections::BTreeMap<usize, (u64, u32)>)> =
    std::sync::Mutex::new((0, std::collections::BTreeMap::new()));

const PAGE_POOL_ALIGN: u64 = 0x1_0000;

unsafe fn device_reason(real: *mut c_void) -> i32 {
    let vt = *(real as *const *const usize);
    let f: unsafe extern "system" fn(*mut c_void) -> i32 = core::mem::transmute(*vt.add(37));
    f(real)
}

/// H1: cold read-only query for the VEH. Uses the one PC device created by
/// `d3d12_xbox_create_device`; no wrapper is created and no title call is made here.
/// Returns 0 when no live wrapper exists instead of dereferencing stale memory.
pub unsafe fn device_reason_public() -> i32 {
    let w = WRAPPER.load(Relaxed);
    let need = core::mem::size_of::<DevWrap>();
    if w == 0 || crate::typed_common::readable_len(w, need) < need {
        return 0;
    }
    let w = &*(w as *const DevWrap);
    if w.freed.load(Relaxed) != 0 || w.real.is_null() {
        return 0;
    }
    device_reason(w.real)
}

/// I1: the same guarded wrapper->real lookup as `device_reason_public`, for the info-queue drain.
unsafe fn real_device_for_diag() -> *mut c_void {
    let w = WRAPPER.load(Relaxed);
    let need = core::mem::size_of::<DevWrap>();
    if w == 0 || crate::typed_common::readable_len(w, need) < need {
        return null_mut();
    }
    let w = &*(w as *const DevWrap);
    if w.freed.load(Relaxed) != 0 {
        return null_mut();
    }
    w.real
}

/// H2/I1: DIAG-cold watchdog. One thread, 200 ms, logs only the first 0 -> nonzero transition.
/// The GPU ring gives the work immediately before the loss; no per-call log is ever emitted.
/// With `RTC_D3D12_DEBUG=2`, the info queue is drained BEFORE the reason check so the
/// ERROR/CORRUPTION text is logged before `DEVLOST`. One final drain follows the loss.
// ---- J5: DRED (device-removed extended data) ----------------------------------
// SDK d3d12.h: ID3D12DeviceRemovedExtendedDataSettings (slots 3/4 =
// SetAutoBreadcrumbsEnablement/SetPageFaultEnablement), ID3D12DeviceRemoved-
// ExtendedData (slots 3/4 = GetAutoBreadcrumbsOutput/GetPageFaultAllocation-
// Output). Cold only: enable at device create, dump once at DEVLOST.
const IID_DRED_SETTINGS: Guid = Guid {
    d1: 0x82BC_481C,
    d2: 0x6B9B,
    d3: 0x4030,
    d4: [0xAE, 0xDB, 0x7E, 0xE3, 0xD1, 0xDF, 0x1E, 0x63],
};
const IID_DRED_EXTDATA: Guid = Guid {
    d1: 0x9893_1D33,
    d2: 0x5AE8,
    d3: 0x4791,
    d4: [0xAA, 0x3C, 0x1A, 0x73, 0xA2, 0x93, 0x4E, 0x71],
};

fn dred_enabled() -> bool {
    static F: OnceLock<bool> = OnceLock::new();
    *F.get_or_init(|| {
        std::env::var("RTC_DIAG_DRED").ok().as_deref().map(str::trim) == Some("1")
    })
}

unsafe fn com_qi(obj: *mut c_void, iid: &Guid, out: *mut *mut c_void) -> i32 {
    if obj.is_null() {
        return E_POINTER;
    }
    let vt = unsafe { *(obj as *const *const usize) };
    let f: unsafe extern "system" fn(*mut c_void, *const Guid, *mut *mut c_void) -> i32 =
        unsafe { core::mem::transmute(*vt.add(0)) };
    unsafe { f(obj, iid, out) }
}

pub fn dred_enable(real: *mut c_void) {
    if !dred_enabled() || real.is_null() {
        return;
    }
    unsafe {
        let mut settings: *mut c_void = null_mut();
        let hr = com_qi(real, &IID_DRED_SETTINGS, &mut settings);
        if hr < 0 || settings.is_null() {
            crate::typed_common::trace_try(&format!("DRED settings QI hr={hr:#x} (enable skipped)"));
            return;
        }
        let vt = *(settings as *const *const usize);
        for slot in [3usize, 4] {
            let f: unsafe extern "system" fn(*mut c_void, u32) =
                core::mem::transmute(*vt.add(slot));
            f(settings, 2); // D3D12_DRED_ENABLEMENT_FORCED_ON
        }
        release_com(settings);
        subst_log("DRED enabled: auto-breadcrumbs + page-fault reporting FORCED_ON");
    }
}

#[repr(C)]
struct DredCrumbNode {
    list_name_a: *const u8,
    list_name_w: *const u16,
    queue_name_a: *const u8,
    queue_name_w: *const u16,
    list: *mut c_void,
    queue: *mut c_void,
    count: u32,
    last_value: *const u32,
    history: *const c_void,
    next: *const DredCrumbNode,
}

#[repr(C)]
struct DredAllocNode {
    name_a: *const u8,
    name_w: *const u16,
    alloc_type: u32,
    next: *const DredAllocNode,
}

fn dred_cstr(p: *const u8) -> String {
    if p.is_null() || !readable(p as usize, 1) {
        return "?".to_string();
    }
    let mut s = String::new();
    for i in 0..128usize {
        let a = p as usize + i;
        if !readable(a, 1) {
            break;
        }
        let c = unsafe { *(a as *const u8) };
        if c == 0 {
            break;
        }
        s.push(c as char);
    }
    s
}

fn dred_alloc_chain(head: *const DredAllocNode, cap: usize) -> String {
    let mut out = String::new();
    let mut it = head;
    let mut n = 0usize;
    while !it.is_null() && n < cap && readable(it as usize, core::mem::size_of::<DredAllocNode>()) {
        let node = unsafe { &*it };
        if n > 0 {
            out.push_str(", ");
        }
        out.push_str(&format!("{}:{}", dred_cstr(node.name_a), node.alloc_type));
        it = node.next;
        n += 1;
    }
    if n == 0 { "-".to_string() } else { out }
}

/// Cold dump at DEVLOST (devwatch poller). Answers: did any host submission
/// exist (breadcrumb nodes), how far did it get (count/last), and which
/// allocation the page fault named (if any). Returns true when breadcrumb
/// data was available (the poller stops retrying; driver finalization can
/// lag the first removed-reason observation by a few polls).
pub fn dump_dred() -> bool {
    if !dred_enabled() {
        return true;
    }
    let dev = unsafe { real_device_for_diag() };
    if dev.is_null() {
        crate::typed_common::trace_try("DRED dump: no real device");
        return true;
    }
    unsafe {
        let mut ext: *mut c_void = null_mut();
        let hr = com_qi(dev, &IID_DRED_EXTDATA, &mut ext);
        if hr < 0 || ext.is_null() {
            crate::typed_common::trace_try(&format!("DRED extdata QI hr={hr:#x}"));
            return true;
        }
        let vt = *(ext as *const *const usize);
        let get_crumbs: unsafe extern "system" fn(*mut c_void, *mut *const DredCrumbNode) -> i32 =
            core::mem::transmute(*vt.add(3));
        let mut head: *const DredCrumbNode = core::ptr::null();
        let hr = get_crumbs(ext, &mut head);
        let crumbs_ok = hr == 0;
        let mut parts: Vec<String> = Vec::new();
        let mut it = head;
        let mut n = 0usize;
        while !it.is_null() && n < 64 && readable(it as usize, core::mem::size_of::<DredCrumbNode>()) {
            let node = &*it;
            let last = if !node.last_value.is_null() && readable(node.last_value as usize, 4) {
                *node.last_value
            } else {
                0
            };
            parts.push(format!(
                "list={} queue_ptr={:p} count={} last={}",
                dred_cstr(node.list_name_a),
                node.queue,
                node.count,
                last
            ));
            it = node.next;
            n += 1;
        }
        crate::typed_common::trace_try(&format!(
            "DRED crumbs hr={hr:#x} nodes={} [{}]",
            parts.len(),
            parts.join("; ")
        ));
        #[repr(C)]
        struct PfOut {
            va: u64,
            existing: *const DredAllocNode,
            freed: *const DredAllocNode,
        }
        let get_pf: unsafe extern "system" fn(*mut c_void, *mut PfOut) -> i32 =
            core::mem::transmute(*vt.add(4));
        let mut pf = PfOut { va: 0, existing: core::ptr::null(), freed: core::ptr::null() };
        let hr = get_pf(ext, &mut pf);
        crate::typed_common::trace_try(&format!(
            "DRED pagefault hr={hr:#x} va={:#x} existing:[{}] freed:[{}]",
            pf.va,
            dred_alloc_chain(pf.existing, 8),
            dred_alloc_chain(pf.freed, 8)
        ));
        release_com(ext);
        crumbs_ok
    }
}

/// J9h DIAG (RTC_DIAG_WATCHDOG_QUIT=1): larp-style quit-flag setter — every
/// 500 ms set the title watchdog quit byte (IMG+0x71b6340, this build; SKILL
/// watchdog entry). Diagnostic only: lets a stalled title hang until the
/// launcher timeout/hang dump instead of dying at the 30 s watchdog, so the
/// stall wait stack can be read. Never a fix (stall cause stays open).
fn watchdog_quit_start() {
    use std::sync::atomic::{AtomicU32, Ordering::SeqCst};
    static ON: OnceLock<bool> = OnceLock::new();
    static STARTED: AtomicU32 = AtomicU32::new(0);
    let on = *ON.get_or_init(|| std::env::var("RTC_DIAG_WATCHDOG_QUIT").map(|v| v == "1").unwrap_or(false));
    if !on || STARTED.swap(1, SeqCst) != 0 {
        return;
    }
    let _ = std::thread::Builder::new().name("rtc-wdquit".into()).spawn(move || loop {
        std::thread::sleep(std::time::Duration::from_millis(500));
        unsafe {
            let base = GetModuleHandleW(core::ptr::null()) as *mut u8;
            if !base.is_null() {
                core::ptr::write_volatile(base.add(0x71b6340), 1u8);
            }
        }
    });
}

/// J9h DIAG (RTC_DIAG_FLIP_THREADS=1): at the DEVLOST flip, suspend every other
/// thread briefly and record RIP (+ module/RVA) and up to 10 in-module stack
/// qwords near RSP. One-shot, cold: names where title threads are at detection
/// (the ~0.6 s silent window after the slot-133 burst makes its own calls
/// invisible to PcRing). Never armed in production runs.
fn flip_threads_enabled() -> bool {
    static F: OnceLock<bool> = OnceLock::new();
    *F.get_or_init(|| std::env::var("RTC_DIAG_FLIP_THREADS").map(|v| v == "1").unwrap_or(false))
}

#[repr(C)]
struct ThreadEntry32 {
    dw_size: u32,
    cnt_usage: u32,
    th32_thread_id: u32,
    th32_owner_process_id: u32,
    th32_priority_class: i32,
    c_thread_priority: i32,
    dw_flags: u32,
}

#[repr(C)]
struct CtxControl {
    p1: u64, p2: u64, p3: u64, p4: u64, p5: u64, p6: u64,
    flags: u32, mx_csr: u32,
    seg_cs: u16, seg_ds: u16, seg_es: u16, seg_fs: u16, seg_gs: u16, seg_ss: u16,
    eflags: u32,
    dr0: u64, dr1: u64, dr2: u64, dr3: u64, dr6: u64, dr7: u64,
    rax: u64, rcx: u64, rdx: u64, rbx: u64, rsp: u64, rbp: u64, rsi: u64, rdi: u64,
    r8: u64, r9: u64, r10: u64, r11: u64, r12: u64, r13: u64, r14: u64, r15: u64,
    rip: u64,
}

const _: () = assert!(core::mem::offset_of!(CtxControl, rip) == 248);
const _: () = assert!(core::mem::offset_of!(CtxControl, rsp) == 152);

fn flip_threads_dump() -> String {
    #[link(name = "kernel32")]
    unsafe extern "system" {
        fn OpenThread(access: u32, inherit: i32, tid: u32) -> *mut c_void;
        fn SuspendThread(h: *mut c_void) -> u32;
        fn ResumeThread(h: *mut c_void) -> u32;
        fn GetThreadContext(h: *mut c_void, ctx: *mut u8) -> i32;
        fn Thread32First(snap: *mut c_void, entry: *mut ThreadEntry32) -> i32;
        fn Thread32Next(snap: *mut c_void, entry: *mut ThreadEntry32) -> i32;
        fn CloseHandle(h: *mut c_void) -> i32;
    }
    unsafe {
        // module ranges (base, end, short name)
        let mut mods: Vec<(usize, usize, String)> = Vec::new();
        let msnap = CreateToolhelp32Snapshot(0x8 | 0x10, GetCurrentProcessId());
        if !msnap.is_null() && msnap as isize != -1 {
            let mut e: ModuleEntry32W = core::mem::zeroed();
            e.dw_size = core::mem::size_of::<ModuleEntry32W>() as u32;
            let mut ok = Module32FirstW(msnap, &mut e);
            while ok != 0 {
                let base = e.mod_base_addr as usize;
                let name: String = e.sz_exe_path.iter().take_while(|&&c| c != 0).map(|&c| char::from_u32(c as u32).unwrap_or('?')).collect();
                let short = name.rsplit('\\').next().unwrap_or(&name).to_string();
                mods.push((base, base + e.mod_base_size as usize, short));
                ok = Module32NextW(msnap, &mut e);
            }
            CloseHandle(msnap);
        }
        let where_ = |addr: usize| -> String {
            for (base, end, name) in &mods {
                if addr >= *base && addr < *end {
                    return format!("{name}+{:#x}", addr - base);
                }
            }
            format!("{addr:#x}")
        };
        let self_tid = crate::typed_common::current_tid();
        let mut tids: Vec<u32> = Vec::new();
        let tsnap = CreateToolhelp32Snapshot(0x4, 0);
        if !tsnap.is_null() && tsnap as isize != -1 {
            let mut te: ThreadEntry32 = core::mem::zeroed();
            te.dw_size = core::mem::size_of::<ThreadEntry32>() as u32;
            let mut ok = Thread32First(tsnap, &mut te);
            while ok != 0 {
                if te.th32_owner_process_id == GetCurrentProcessId() && te.th32_thread_id != self_tid {
                    tids.push(te.th32_thread_id);
                }
                ok = Thread32Next(tsnap, &mut te);
            }
            CloseHandle(tsnap);
        }
        let mut out = format!("FLIPTHR t_ms={} threads={}", crate::typed_common::tick_ms(), tids.len());
        for tid in tids {
            let h = OpenThread(0x0002 | 0x0008 | 0x0010, 0, tid); // SUSPEND_RESUME|GET_CONTEXT|QUERY_INFO
            if h.is_null() {
                continue;
            }
            if SuspendThread(h) == u32::MAX {
                CloseHandle(h);
                continue;
            }
            let mut buf = [0u8; 1232];
            let ctx = buf.as_mut_ptr() as *mut CtxControl;
            (*ctx).flags = 0x0010_0001; // CONTEXT_CONTROL
            let ok = GetThreadContext(h, buf.as_mut_ptr());
            let (rip, rsp) = if ok != 0 { ((*ctx).rip, (*ctx).rsp) } else { (0, 0) };
            let mut stk = String::new();
            let rsp_usize = rsp as usize;
            if rsp_usize != 0 && readable(rsp_usize, 0x400) {
                let mut found = 0;
                let mut off = 0usize;
                while off < 0x400 && found < 10 {
                    let v = *((rsp_usize + off) as *const usize);
                    if mods.iter().any(|(b, e, _)| v >= *b && v < *e) {
                        stk.push_str(&format!(" {off:#x}:{}", where_(v)));
                        found += 1;
                    }
                    off += 8;
                }
            }
            ResumeThread(h);
            CloseHandle(h);
            out.push_str(&format!(" [tid={tid} rip={} stk:{stk} ]", where_(rip as usize)));
        }
        out
    }
}

pub fn dev_watch_start() {
    watchdog_quit_start();
    crate::diag_veh::hrdr_start();
    crate::diag_veh::hrdr2_start();
    crate::diag_veh::hrdr3_start();
    crate::diag_veh::hrdr4_start();
    use std::sync::atomic::{AtomicU32, Ordering::SeqCst};
    static STARTED: AtomicU32 = AtomicU32::new(0);
    if !gpu_ring::on() || STARTED.swap(1, SeqCst) != 0 {
        return;
    }
    // J8: poll interval tunable for diag runs (default 200 ms prod; 1 ms narrows
    // the removal transition to ~1 ms against pc_ring entry timestamps).
    let poll_ms: u64 = std::env::var("RTC_DIAG_POLL_MS")
        .ok()
        .and_then(|v| v.trim().parse().ok())
        .unwrap_or(200)
        .clamp(1, 1000);
    let _ = std::thread::Builder::new().name("rtc-devwatch".into()).spawn(move || {
        let mut last = 0i32;
        loop {
            std::thread::sleep(std::time::Duration::from_millis(poll_ms));
            let dev = unsafe { real_device_for_diag() };
            if !dev.is_null() {
                unsafe { drain_infoq_errors(dev) };
            }
            let r = unsafe { device_reason_public() };
            if r != 0 && last == 0 {
                PC_RING_FROZEN.store(true, Relaxed);
                if flip_threads_enabled() {
                    crate::typed_common::trace_try(&flip_threads_dump());
                }
                if realdev_hook_enabled() {
                    crate::typed_common::trace_try(&realdev_ring_dump());
                    crate::typed_common::trace_try(&realdev_kind_counts());
                }
                if crate::diag_veh::hrdr_enabled() {
                    crate::typed_common::trace_try(&crate::diag_veh::hrdr_dump());
                }
                crate::typed_common::trace_try(&format!(
                    "DEVLOST t_ms={} reason={r:#x} recent_gpu:[{}] execs:[{}]",
                    crate::typed_common::tick_ms(),
                    gpu_ring::dump(),
                    exec_ring::dump()
                ));
                if pc_ring_enabled() {
                    crate::typed_common::trace_try(&format!(
                        "PCRING DEVLOST reason={r:#x} last:[{}] create:[{}]",
                        pc_ring_dump(8192),
                        pc_create_ring_dump()
                    ));
                }
                if crate::reswrap::enabled() {
                    crate::typed_common::trace_try(&format!(
                        "RESFR DEVLOST reason={r:#x} {}",
                        crate::reswrap::fr_dump()
                    ));
                }
            }
            last = r;
            if r != 0 {
                // Message(s) emitted BY the loss are still authoritative context, but they are
                // tagged by their own t_ms and must not be confused with a pre-loss ERROR.
                if !dev.is_null() {
                    unsafe { drain_infoq_errors(dev) };
                }
                // J5: DRED data finalizes a few polls after the reason flips;
                // retry coldly (this thread's only job now is the dump).
                for _ in 0..5 {
                    if dump_dred() {
                        break;
                    }
                    std::thread::sleep(std::time::Duration::from_millis(200));
                }
                break;
            }
        }
    });
}

unsafe extern "system" fn register_page_pool_x(
    _this: *mut c_void,
    address: u64,
    pages: u32,
    out: *mut usize,
) -> i32 {
    if out.is_null() || pages == 0 || address % PAGE_POOL_ALIGN != 0 {
        subst_log(&format!(
            "page_pool register address={address:#x} pages={pages} -> E_INVALIDARG (align {PAGE_POOL_ALIGN:#x}, non-zero count)"
        ));
        return E_INVALIDARG;
    }
    let mut g = match PAGE_POOLS.lock() {
        Ok(g) => g,
        Err(_) => return E_FAIL,
    };
    let Some(handle) = g.0.checked_add(1) else {
        return E_OUTOFMEMORY;
    };
    g.0 = handle;
    g.1.insert(handle, (address, pages));
    unsafe { *out = handle };
    subst_log(&format!(
        "page_pool register address={address:#x} pages={pages} -> handle={handle:#x} (recorded, not pinned)"
    ));
    let w = &*(_this as *const DevWrap);
    let reason = device_reason(w.real);
    if reason != 0 {
        subst_log(&format!("page_pool: device already removed, reason={reason:#x}"));
    }
    S_OK
}

unsafe extern "system" fn unregister_page_pool_x(_this: *mut c_void, handle: usize) -> i32 {
    let mut g = match PAGE_POOLS.lock() {
        Ok(g) => g,
        Err(_) => return E_FAIL,
    };
    let removed = g.1.remove(&handle);
    subst_log(&format!(
        "page_pool unregister handle={handle:#x} -> {}",
        if removed.is_some() { "S_OK" } else { "E_INVALIDARG (unknown handle)" }
    ));
    if removed.is_some() {
        S_OK
    } else {
        E_INVALIDARG
    }
}

#[allow(clippy::too_many_arguments)]
unsafe extern "system" fn create_committed_resource_x(
    this: *mut c_void,
    heap: *const u8,
    heap_flags: u32,
    desc: *const u8,
    state: u32,
    clear: *const c_void,
    iid: *const Guid,
    out: *mut *mut c_void,
) -> i32 {
    let seq = pc_ring_note(27, this as usize, heap as usize, heap_flags as usize, desc as usize);
    let hr = unsafe { create_committed_resource_x_impl(this, heap, heap_flags, desc, state, clear, iid, out) };
    pc_ring_fill_ret(seq, hr);
    if hr >= 0 {
        ledger_note_success(desc);
    }
    hr
}

unsafe extern "system" fn create_committed_resource_x_impl(
    this: *mut c_void,
    heap: *const u8,
    heap_flags: u32,
    desc: *const u8,
    state: u32,
    clear: *const c_void,
    iid: *const Guid,
    out: *mut *mut c_void,
) -> i32 {
    let w = &*(this as *const DevWrap);
    let vt = *(w.real as *const *const usize);
    let f: unsafe extern "system" fn(
        *mut c_void,
        *const u8,
        u32,
        *const u8,
        u32,
        *const c_void,
        *const Guid,
        *mut *mut c_void,
    ) -> i32 = core::mem::transmute(*vt.add(27));
    let hr = f(w.real, heap, heap_flags, desc, state, clear, iid, out);
    let mut size = 0u64;
    let mut dim = 0u32;
    if !desc.is_null() && readable(desc as usize, 32) {
        let b = unsafe { core::slice::from_raw_parts(desc, 32) };
        dim = u32::from_le_bytes(b[0..4].try_into().unwrap());
        size = u64::from_le_bytes(b[16..24].try_into().unwrap());
    }
    subst_log(&format!(
        "CreateCommittedResource flags={heap_flags:#x} dim={dim} width={size:#x} state={state:#x} -> hr={:#x} out={:#x}",
        hr as u32,
        if out.is_null() { 0usize } else { unsafe { *out as usize } }
    ));
    if hr >= 0 && !out.is_null() && !(*out).is_null() {
        subst_log(&format!(
            "res_va committed res={:p} gpu={:#x}",
            unsafe { *out },
            unsafe { resource_gpu_va(*out) }
        ));
        unsafe { crate::reswrap::wrap_out(out, crate::reswrap::KIND_RESOURCE) };
    }
    hr
}

unsafe extern "system" fn create_heap_x(
    this: *mut c_void,
    desc: *const u8,
    iid: *const Guid,
    out: *mut *mut c_void,
) -> i32 {
    pc_ring_note(28, this as usize, desc as usize, iid as usize, out as usize);
    let w = &*(this as *const DevWrap);
    let vt = *(w.real as *const *const usize);
    let f: unsafe extern "system" fn(*mut c_void, *const u8, *const Guid, *mut *mut c_void) -> i32 =
        core::mem::transmute(*vt.add(28));
    let hr = f(w.real, desc, iid, out);
    if !desc.is_null() && readable(desc as usize, 48) {
        let b = unsafe { core::slice::from_raw_parts(desc, 48) };
        let size = u64::from_le_bytes(b[0..8].try_into().unwrap());
        let ty = u32::from_le_bytes(b[8..12].try_into().unwrap());
        let cpu = u32::from_le_bytes(b[12..16].try_into().unwrap());
        let pool = u32::from_le_bytes(b[16..20].try_into().unwrap());

        let align = u64::from_le_bytes(b[32..40].try_into().unwrap());
        let flags = u32::from_le_bytes(b[40..44].try_into().unwrap());
        subst_log(&format!(
            "CreateHeap size={size:#x} type={ty} cpu={cpu} pool={pool} align={align:#x} flags={flags:#x} -> hr={:#x}",
            hr as u32
        ));
    } else {
        subst_log(&format!("CreateHeap desc unreadable -> hr={:#x}", hr as u32));
    }
    if hr >= 0 && !out.is_null() && !(*out).is_null() {
        unsafe { crate::reswrap::wrap_out(out, crate::reswrap::KIND_HEAP) };
    }
    hr
}

unsafe extern "system" fn get_descriptor_increment_x(this: *mut c_void, ty: u32) -> u32 {
    let w = &*(this as *const DevWrap);
    let vt = *(w.real as *const *const usize);
    let f: unsafe extern "system" fn(*mut c_void, u32) -> u32 = core::mem::transmute(*vt.add(15));

    let (ask, note) = if ty == 4 && sampler_unbounded_enabled() {
        (1u32, " (console unbounded sampler -> SAMPLER)")
    } else {
        (ty, "")
    };
    let v = f(w.real, ask);
    subst_log(&format!("descriptor increment type={ty}{note} -> {v}"));
    v
}

fn sampler_unbounded_enabled() -> bool {
    static FLAG: OnceLock<bool> = OnceLock::new();
    *FLAG.get_or_init(|| env_flag(&["RTC_DEV_SAMPLER_UNBOUNDED"]))
}

unsafe extern "system" fn get_device_removed_reason_x(this: *mut c_void) -> i32 {
    pc_ring_note(37, this as usize, 0, 0, 0);
    let w = &*(this as *const DevWrap);
    let vt = *(w.real as *const *const usize);
    let f: unsafe extern "system" fn(*mut c_void) -> i32 = core::mem::transmute(*vt.add(37));
    let hr = f(w.real);
    if hr != 0 {
        subst_log(&format!("GetDeviceRemovedReason -> {:#x}", hr as u32));
    }
    hr
}

fn root_sig_diag_enabled() -> bool {
    static FLAG: OnceLock<bool> = OnceLock::new();
    *FLAG.get_or_init(|| env_flag(&["RTC_DIAG_ROOT_SIG"]))
}

fn fnv1a64(bytes: &[u8]) -> u64 {
    let mut h = 0xcbf2_9ce4_8422_2325u64;
    for b in bytes {
        h ^= *b as u64;
        h = h.wrapping_mul(0x0000_0100_0000_01b3);
    }
    h
}

unsafe extern "system" fn create_root_signature_x(
    this: *mut c_void,
    node_mask: u32,
    blob: *const c_void,
    len: usize,
    iid: *const Guid,
    out: *mut *mut c_void,
) -> i32 {
    static CALLS: AtomicU32 = AtomicU32::new(0);
    let n = CALLS.fetch_add(1, Relaxed) + 1;
    pc_ring_note(16, this as usize, node_mask as usize, blob as usize, len);
    let w = &*(this as *const DevWrap);
    let reason = device_reason(w.real);
    let (digest, note) =
        if !blob.is_null() && len > 0 && len <= 0x1_0000 && readable(blob as usize, len) {
            (fnv1a64(core::slice::from_raw_parts(blob as *const u8, len)), "")
        } else {
            (0, " (blob unreadable)")
        };
    subst_log(&format!(
        "root_sig #{n} node_mask={node_mask:#x} len={len:#x} fnv={digest:#018x} device_reason={reason:#x}{note}"
    ));
    if reason != 0 {
        if debug_layer_enabled() {
            log_info_queue(w.real, &format!("root_sig #{n}"));
        }
        if !out.is_null() {
            *out = null_mut();
        }
        subst_log(&format!(
            "root_sig #{n} -> {reason:#x} returned, not forwarded (no C++ throw)"
        ));
        return reason;
    }
    let vt = *(w.real as *const *const usize);
    let f: unsafe extern "system" fn(
        *mut c_void,
        u32,
        *const c_void,
        usize,
        *const Guid,
        *mut *mut c_void,
    ) -> i32 = core::mem::transmute(*vt.add(16));
    f(w.real, node_mask, blob, len, iid, out)
}

const IID_PC_RESOURCE: Guid = Guid {
    d1: 0x6964_42be,
    d2: 0xa72e,
    d3: 0x4059,
    d4: [0xbc, 0x79, 0x5b, 0x5c, 0x98, 0x04, 0x0f, 0xad],
};

fn cbv_raw_enabled() -> bool {
    static FLAG: OnceLock<bool> = OnceLock::new();
    *FLAG.get_or_init(|| env_flag(&["RTC_DEV_CBV_RAW"]))
}

#[repr(C)]
#[derive(Clone, Copy)]
struct CbvDesc {
    location: u64,
    size: u32,
    _pad: u32,
}

struct CbvArena {
    res: usize,
    gpu: u64,
    cap: usize,
    used: usize,
    map: usize,
}

const CBV_ARENA_BYTES: usize = 16 * 1024 * 1024;
const D3D12_HEAP_TYPE_UPLOAD: u32 = 2;
const D3D12_RESOURCE_STATE_GENERIC_READ: u32 = 0xAC3;
const D3D12_RESOURCE_DIMENSION_BUFFER: u32 = 1;

const D3D12_TEXTURE_LAYOUT_ROW_MAJOR: u32 = 1;

unsafe fn cbv_arena_new(real: *mut c_void, cap: usize) -> Option<CbvArena> {
    let vt = *(real as *const *const usize);
    let create: unsafe extern "system" fn(
        *mut c_void,
        *const HeapProps,
        u32,
        *const u8,
        u32,
        *const c_void,
        *const Guid,
        *mut *mut c_void,
    ) -> i32 = core::mem::transmute(*vt.add(27));
    let props = HeapProps {
        ty: D3D12_HEAP_TYPE_UPLOAD,
        cpu_page: 0,
        pool: 0,
        creation_node_mask: 1,
        visible_node_mask: 1,
    };

    let mut desc = [0u8; 56];
    desc[0..4].copy_from_slice(&D3D12_RESOURCE_DIMENSION_BUFFER.to_le_bytes());
    desc[16..24].copy_from_slice(&(cap as u64).to_le_bytes());
    desc[24..28].copy_from_slice(&1u32.to_le_bytes());
    desc[28..30].copy_from_slice(&1u16.to_le_bytes());
    desc[30..32].copy_from_slice(&1u16.to_le_bytes());
    desc[36..40].copy_from_slice(&1u32.to_le_bytes());
    desc[44..48].copy_from_slice(&D3D12_TEXTURE_LAYOUT_ROW_MAJOR.to_le_bytes());
    let mut res: *mut c_void = null_mut();
    let hr = create(
        real,
        &props,
        0,
        desc.as_ptr(),
        D3D12_RESOURCE_STATE_GENERIC_READ,
        null_mut(),
        &IID_PC_RESOURCE,
        &mut res,
    );
    if hr < 0 || res.is_null() {
        subst_log(&format!("cbv arena create {cap:#x} -> hr={:#x}", hr as u32));
        return None;
    }
    let rvt = *(res as *const *const usize);
    let map: unsafe extern "system" fn(*mut c_void, u32, *const c_void, *mut *mut c_void) -> i32 =
        core::mem::transmute(*rvt.add(8));
    let get_va: unsafe extern "system" fn(*mut c_void) -> u64 = core::mem::transmute(*rvt.add(11));
    let mut p: *mut c_void = null_mut();
    let mhr = map(res, 0, null_mut(), &mut p);
    if mhr < 0 || p.is_null() {
        subst_log(&format!("cbv arena map -> hr={:#x}", mhr as u32));
        release_com(res);
        return None;
    }
    subst_log(&format!(
        "cbv arena {cap:#x} res={res:p} gpu={:#x}",
        get_va(res)
    ));
    Some(CbvArena {
        res: res as usize,
        gpu: get_va(res),
        cap,
        used: 0,
        map: p as usize,
    })
}

fn uav_args_enabled() -> bool {
    static F: OnceLock<bool> = OnceLock::new();
    *F.get_or_init(|| {
        std::env::var("RTC_DEV_UAV_ARGS").ok().as_deref().map(str::trim) != Some("0")
    })
}

/// J8: console slot 19 `CreateUnorderedAccessView` arg order is
/// (device, resource, counterResource, desc, handle) — GDKX `d3d12_xs.h` —
/// while PC is (this, resource, desc, counterResource, handle). The old
/// same-index forward fed the counter pointer as desc and the desc stack
/// address as counterResource: MEASURED (skip-UAV A/B 2/2: wall gone,
/// +8 s survival; offline signature diff) as the `0x2474606` device-loss
/// cause (DXGI_ERROR_INVALID_CALL). Even order-corrected forwarding crashes
/// init (PC-encoded descriptors fail title readback), so the call is
/// skipped entirely below; verbatim forward remains via RTC_DEV_UAV_ARGS=0.
unsafe extern "system" fn create_uav_x(
    this: *mut c_void,
    resource: *mut c_void,
    counter_resource: *mut c_void,
    desc: *const c_void,
    handle: usize,
) {
    pc_ring_note(19, this as usize, resource as usize, desc as usize, counter_resource as usize);
    // J8 verdict: forwarding UAV creation to the PC driver is what removes
    // the device (DXGI_ERROR_INVALID_CALL): console arg order differs (see
    // above), and even order-corrected calls crash init at the title's
    // descriptor-heap assert because PC-encoded descriptors in title heap
    // slots fail the title's CPU-side readback (MEASURED j8-uavfix1..6 vs
    // verbatim/skip A/Bs). Nothing executes on PC today, so skip the call:
    // the slot stays as the title left it (zeroed). P1b descriptor staging
    // (reference descriptor/host.rs pattern) replaces this.
    static SKIPPED: AtomicU32 = AtomicU32::new(0);
    if SKIPPED.fetch_add(1, Relaxed) == 0 {
        subst_log("UAV forwarding skipped (J8): PC descriptors not written; P1b staging debt");
    }
    let _ = (this, resource, counter_resource, desc, handle);
}

unsafe extern "system" fn create_constant_buffer_view_x(
    this: *mut c_void,
    desc: *const CbvDesc,
    handle: usize,
) {
    static CALLS: AtomicU32 = AtomicU32::new(0);
    static ARENAS: OnceLock<Mutex<Vec<CbvArena>>> = OnceLock::new();
    let n = CALLS.fetch_add(1, Relaxed) + 1;
    pc_ring_note(17, this as usize, desc as usize, handle, 0);
    let w = &*(this as *const DevWrap);
    let mut rewritten: Option<CbvDesc> = None;
    if !desc.is_null() && readable(desc as usize, core::mem::size_of::<CbvDesc>()) {
        let d = core::ptr::read_unaligned(desc);
        let bytes = ((d.size as usize) + 0xFF) & !0xFF;
        if d.location != 0
            && bytes > 0
            && bytes <= 0x1_0000
            && readable(d.location as usize, d.size.max(1) as usize)
        {
            let mut arenas = ARENAS
                .get_or_init(|| Mutex::new(Vec::new()))
                .lock()
                .expect("cbv arena");
            if arenas.last().map_or(true, |a| a.used + bytes > a.cap) {
                if let Some(a) = cbv_arena_new(w.real, CBV_ARENA_BYTES.max(bytes)) {
                    arenas.push(a);
                }
            }
            // S5: only copy into an arena that actually fits. Previously a failed
            // arena creation fell through and copied past `cap` of the last arena.
            let fits = arenas.last().map_or(false, |a| a.used + bytes <= a.cap);
            if fits {
                let a = arenas.last_mut().expect("fits checked above");
                let off = a.used;
                let src = d.size as usize;
                core::ptr::copy_nonoverlapping(
                    d.location as *const u8,
                    (a.map + off) as *mut u8,
                    src,
                );

                if bytes > src {
                    core::ptr::write_bytes((a.map + off + src) as *mut u8, 0, bytes - src);
                }
                a.used += bytes;
                let mut nd = d;
                nd.location = a.gpu + off as u64;
                nd.size = bytes as u32;
                rewritten = Some(nd);
                subst_log(&format!(
                    "cbv #{n} loc={:#x} size={:#x} -> gpu={:#x} size={:#x}",
                    d.location, d.size, nd.location, nd.size
                ));
            } else if let Some(a0) = arenas.first() {
                // S5: no fitting arena (creation failed/full). Point at arena 0's
                // valid GPU VA instead of forwarding the console CPU address as a
                // GPU VA (bogus VA risks a GPU fault; wrong constants only corrupt
                // this CBV's data). Data is NOT copied — logged honestly.
                let mut nd = d;
                nd.location = a0.gpu;
                nd.size = bytes as u32;
                rewritten = Some(nd);
                subst_log(&format!(
                    "cbv #{n} loc={:#x} size={:#x} arena exhausted -> arena0 gpu={:#x} (NOT copied)",
                    d.location, d.size, a0.gpu
                ));
            } else {
                subst_log(&format!(
                    "cbv #{n} loc={:#x} size={:#x} arena unavailable -> forwarded unchanged",
                    d.location, d.size
                ));
            }
        } else {
            subst_log(&format!(
                "cbv #{n} loc={:#x} size={:#x} cpu_readable={} -> forwarded",
                d.location,
                d.size,
                readable(d.location as usize, 1)
            ));
        }
    }
    let vt = *(w.real as *const *const usize);
    let f: unsafe extern "system" fn(*mut c_void, *const CbvDesc, usize) =
        core::mem::transmute(*vt.add(17));
    let before = device_reason(w.real);
    match rewritten {
        Some(d) => f(w.real, &d, handle),
        None => f(w.real, desc, handle),
    };
    let after = device_reason(w.real);
    if before != after || after != 0 {
        subst_log(&format!(
            "cbv #{n} handle={handle:#x} device_reason {before:#x} -> {after:#x}"
        ));
        if after != 0 && debug_layer_enabled() {
            log_info_queue(w.real, &format!("cbv #{n}"));
        }
    }
}

unsafe extern "system" fn create_compute_pso_x(
    this: *mut c_void,
    desc: *const ComputeHead,
    ext_count: u32,
    ext: *const u8,
    iid: *const Guid,
    out: *mut *mut c_void,
) -> i32 {
    pc_ring_note(0x3e, this as usize, desc as usize, ext_count as usize, ext as usize);
    static CALLS: AtomicU32 = AtomicU32::new(0);
    let n = CALLS.fetch_add(1, Relaxed) + 1;
    // J9h A/B (RTC_DEV_PSO_SKIP=1): fail compute-PSO creates without forwarding
    // (2742 creates/run, censusB; debug layer names root-sig mismatches on them).
    static PSO_SKIP: OnceLock<bool> = OnceLock::new();
    if *PSO_SKIP.get_or_init(|| crate::devwrap::env_flag(&["RTC_DEV_PSO_SKIP"])) {
        if n <= 16 {
            crate::typed_common::trace_try(&format!("PSOSKIP n={n} t_ms={}", crate::typed_common::tick_ms()));
        }
        if !out.is_null() {
            unsafe { *out = null_mut() };
        }
        return E_FAIL;
    }
    if out.is_null() {
        return E_POINTER;
    }
    *out = null_mut();

    if desc.is_null() || !readable(desc as usize, core::mem::size_of::<ComputeHead>()) {
        dlog!("DEV slot=0x1f0 (#{n}) desc={desc:p} unreadable -> E_INVALIDARG");
        return E_INVALIDARG;
    }
    let head = core::ptr::read_unaligned(desc);
    dlog!(
        "DEV slot=0x1f0 CreateComputePipelineStateX (#{n}) this={this:p} desc={desc:p} root={:p} \
         code={:p} size={:#x} ext_count={ext_count} ext={ext:p} iid={}",
        head.root,
        head.code,
        head.size,
        unsafe { guid_at(iid as usize) }.as_deref().unwrap_or("<unreadable>")
    );

    let Some(mut pc) = compute_pso_desc(head) else {
        dlog!(
            "DEV slot=0x1f0 (#{n}) null/short head root={:p} code={:p} size={:#x} -> E_INVALIDARG",
            head.root, head.code, head.size
        );
        return E_INVALIDARG;
    };
    if ext_count != 0 {
        dlog!("DEV slot=0x1f0 (#{n}) ext_count={ext_count} -> E_NOTIMPL (console extension blob has no PC form)");
        return E_NOTIMPL;
    }

    dump_compute_container(n, head);

    // J9h A/B (RTC_DEV_PSO_SUBST_ALL=1): substitute EVERY compute PSO with the
    // last compiled blob for the same root (mismatch/none -> forward original).
    // Collapses 2742 unique compiles to cache repeats; tests deferred shader-
    // compile validation as the latch source without breaking init.
    let subst_all = pso_subst_all_on();
    'subst: {
    if subst_all || compute_pso_substitute_sizes().contains(&head.size) {
        let cached = LAST_COMPILED
            .lock()
            .ok()
            .and_then(|g| g.as_ref().map(|(r, b)| (*r, b.clone())));
        let w = &*(this as *const DevWrap);
        let vt = *(w.real as *const *const usize);
        let f: CreateComputePsoFn = core::mem::transmute(*vt.add(11));
        match cached {
            Some((root, bytes)) if root == head.root as usize => {
                let sub = ComputePsoPc {
                    root: head.root,
                    code: bytes.as_ptr(),
                    code_size: bytes.len(),
                    node_mask: 1,
                    cached: core::ptr::null(),
                    cached_size: 0,
                    flags: 0,
                };
                let hr = f(w.real, &sub, iid, out);
                subst_log(&format!(
                    "n={n} size={:#x} root={:#x} cached_root={root:#x} cached_size={:#x} -> hr={:#x} out={:p}",
                    head.size, head.root as usize, bytes.len(), hr as u32, *out
                ));
                dlog!(
                    "DEV slot=0x1f0 (#{n}) SUBSTITUTE requested size={:#x}: the requested pipeline is \
                     NOT created; returned a PSO built from a {:#x}-byte container that compiled with \
                     the same root (DIAG ONLY: a dispatch of this pipeline computes garbage) hr={:#x} \
                     out={:p}",
                    head.size,
                    bytes.len(),
                    hr as u32,
                    *out
                );
                return hr;
            }
            Some((root, _)) => {
                subst_log(&format!(
                    "n={n} size={:#x} root={:#x} cached_root={root:#x} -> E_NOTIMPL (root mismatch)",
                    head.size, head.root as usize
                ));
                dlog!(
                    "DEV slot=0x1f0 (#{n}) SUBSTITUTE requested size={:#x}: the last compiled container \
                     used root={root:#x}, this call uses root={:#x} -> E_NOTIMPL (no honest substitute)",
                    head.size,
                    head.root as usize
                );
                if subst_all {
                    break 'subst;
                }
                return E_NOTIMPL;
            }
            None => {
                if subst_all {
                    break 'subst;
                }
                subst_log(&format!("n={n} size={:#x} -> E_NOTIMPL (nothing cached)", head.size));
                dlog!(
                    "DEV slot=0x1f0 (#{n}) SUBSTITUTE requested size={:#x}: nothing compiled yet -> \
                     E_NOTIMPL (no honest substitute)",
                    head.size
                );
                return E_NOTIMPL;
            }
        }
    }
    }

    let mem_on = env_flag(&["RTC_DEV_COMPUTE_PSO_MEM"]);
    if mem_on {
        dlog!("DEV slot=0x1f0 (#{n}) BEFORE compile size={:#x} {}", head.size, memory_line());
    }

    let w = &*(this as *const DevWrap);
    let vt = *(w.real as *const *const usize);
    let f: CreateComputePsoFn = core::mem::transmute(*vt.add(11));
    let hr = f(w.real, &pc, iid, out);

    if hr >= 0 && !(*out).is_null() && !compute_pso_substitute_sizes().is_empty() && head.size <= 0x1_0000
    {
        // S5: owned Vec in the mutex (was Box::leak per compile — the old buffer
        // leaked every time LAST_COMPILED was overwritten).
        let bytes: Vec<u8> =
            unsafe { core::slice::from_raw_parts(head.code, head.size) }.to_vec();
        if let Ok(mut g) = LAST_COMPILED.lock() {
            *g = Some((head.root as usize, bytes));
        }
        gpu_ring::note_subst(*out as usize, head.size);
    }
    if mem_on {
        dlog!("DEV slot=0x1f0 (#{n}) AFTER compile hr={:#x} {}", hr as u32, memory_line());
    }
    dlog!(
        "DEV slot=0x1f0 (#{n}) -> PC CreateComputePipelineState psdesc={{root={:p}, code={:p}, \
         size={:#x}, node=1}} hr={:#x} out={:p}",
        pc.root, pc.code, pc.code_size, hr as u32, *out
    );
    hr
}

fn memory_line() -> String {
    #[repr(C)]
    #[derive(Default)]
    struct ProcessMemoryCounters {
        cb: u32,
        page_fault_count: u32,
        peak_working_set_size: usize,
        working_set_size: usize,
        quota_peak_paged_pool_usage: usize,
        quota_paged_pool_usage: usize,
        quota_peak_non_paged_pool_usage: usize,
        quota_non_paged_pool_usage: usize,
        pagefile_usage: usize,
        peak_pagefile_usage: usize,
    }
    #[repr(C)]
    #[derive(Default)]
    struct PerformanceInformation {
        cb: u32,
        commit_total: usize,
        commit_limit: usize,
        commit_peak: usize,
        physical_total: usize,
        physical_available: usize,
        system_cache: usize,
        kernel_total: usize,
        kernel_paged: usize,
        kernel_nonpaged: usize,
        page_size: usize,
        handle_count: u32,
        process_count: u32,
        thread_count: u32,
    }
    #[link(name = "kernel32")]
    unsafe extern "system" {
        fn GetCurrentProcess() -> *mut c_void;
    }
    #[link(name = "psapi")]
    unsafe extern "system" {
        fn GetProcessMemoryInfo(p: *mut c_void, c: *mut ProcessMemoryCounters, cb: u32) -> i32;
    }
    #[link(name = "psapi")]
    unsafe extern "system" {
        fn GetPerformanceInfo(i: *mut PerformanceInformation, cb: u32) -> i32;
    }
    unsafe {
        let mut pmc = ProcessMemoryCounters { cb: core::mem::size_of::<ProcessMemoryCounters>() as u32, ..Default::default() };
        GetProcessMemoryInfo(GetCurrentProcess(), &mut pmc, pmc.cb);
        let mut pi = PerformanceInformation { cb: core::mem::size_of::<PerformanceInformation>() as u32, ..Default::default() };
        let ok = GetPerformanceInfo(&mut pi, pi.cb) != 0;
        let page = if ok && pi.page_size != 0 { pi.page_size } else { 4096 };
        let used = (pi.commit_total as u64).saturating_mul(page as u64) >> 20;
        let limit = (pi.commit_limit as u64).saturating_mul(page as u64) >> 20;
        format!(
            "proc_commit={}MB sys_commit={}/{}MB free={}MB",
            pmc.pagefile_usage >> 20,
            used,
            limit,
            limit.saturating_sub(used)
        )
    }
}

/// J8 bisect: skip forwarding SRV (slot 18, bit0) / UAV (slot 19, bit1) to
/// the PC device (descriptor slots stay as the title left them; nothing
/// executes on PC today, so only the driver-visible call disappears).
unsafe extern "system" fn skip_view(
    _this: *mut c_void,
    _res: *mut c_void,
    _desc: *const c_void,
    _a: usize,
    _b: usize,
) {
}

pub fn install_overrides() {
    dump_effective_flags();
    let skip_views: u32 = std::env::var("RTC_DIAG_SKIPVIEWS")
        .ok()
        .and_then(|v| v.trim().parse().ok())
        .unwrap_or(0);
    if skip_views & 1 != 0 {
        set_override(18, skip_view as usize);
    }
    if skip_views & 2 != 0 {
        set_override(19, skip_view as usize);
    }
    if env_flag(&["RTC_VT_AUDIT"]) {
        crate::vt_audit::enable();
    }
    set_override(8, create_queue_base_x as usize);
    set_override(9, create_allocator_base_x as usize);

    if desc_heap_abi() {
        set_override(14, create_descriptor_heap_x as usize);

        if slot25_args() {
            set_override(25, get_resource_allocation_info_x as usize);
        }
    }
    set_override(36, create_fence_x as usize);
    set_override(41, create_command_signature_x as usize);
    set_override(37, get_device_removed_reason_x as usize);
    if cbv_raw_enabled() {
        set_override(17, create_constant_buffer_view_x as usize);
    }
    if root_sig_diag_enabled() {
        set_override(16, create_root_signature_x as usize);
    }
    set_override(15, get_descriptor_increment_x as usize);
    if uav_args_enabled() {
        set_override(19, create_uav_x as usize);
    }
    set_override(28, create_heap_x as usize);
    set_override(27, create_committed_resource_x as usize);
    if page_pool_enabled() {
        set_override(0x250 / 8, register_page_pool_x as usize);
        set_override(0x258 / 8, unregister_page_pool_x as usize);
    }
    set_override(48, create_queue_x as usize);
    set_override(73, create_list_x as usize);

    if slot85_impl_enabled() {
        set_override(SLOT_85, create_placed_resource_x as usize);
    }

    if committed3_enabled() {
        set_override(0x7f, create_committed3_x as usize);
    }

    if alloc2_enabled() {
        set_override(0x6c, alloc2_entry as usize);
    }

    if compute_pso_enabled() {
        set_override(SLOT_COMPUTE_PSO, create_compute_pso_x as usize);
    }

    crate::framepace::install(set_override);
}

const IID_PC_LIST: Guid = Guid {
    d1: 0x5b16_0d0f,
    d2: 0xac1b,
    d3: 0x4185,
    d4: [0x8b, 0xa8, 0xb3, 0xae, 0x42, 0xa5, 0xa4, 0x55],
};

type CreateListFn = unsafe extern "system" fn(
    *mut c_void,
    u32,
    u32,
    *mut c_void,
    *mut c_void,
    *const Guid,
    *mut *mut c_void,
) -> i32;

unsafe extern "system" fn create_list_x(
    this: *mut c_void,
    desc: *const u32,
    allocator: *mut c_void,
    pipeline: *mut c_void,
    iid: *const Guid,
    out: *mut *mut c_void,
) -> i32 {
    pc_ring_note(73, this as usize, desc as usize, allocator as usize, pipeline as usize);
    if desc.is_null() || out.is_null() {
        return E_POINTER;
    }
    *out = null_mut();
    let kind = unsafe { *desc };
    let asked = if iid.is_null() { "null".to_string() } else { fmt_guid(&unsafe { *iid }) };
    let w = unsafe { &*(this as *const DevWrap) };
    let vt = unsafe { *(w.real as *const *const usize) };
    let f: CreateListFn = unsafe { core::mem::transmute(*vt.add(12)) };

    let alloc_type = unsafe { objwrap::aux(allocator) };
    let allocator = unsafe { objwrap::unwrap(allocator) };
    let pipeline = unsafe { objwrap::unwrap(pipeline) };

    let mut try_all = |alloc: *mut c_void| -> (i32, *mut c_void, String) {
        let mut raw: *mut c_void = null_mut();
        let mut hr: i32 = E_FAIL;
        let mut used_iid = String::from("none");
        for candidate_iid in objwrap::LIST_IIDS.iter() {
            let pc_iid = candidate_iid as *const objwrap::Guid as *const Guid;
            let mut candidate: *mut c_void = null_mut();
            let h = unsafe { f(w.real, 1, kind, alloc, pipeline, pc_iid, &mut candidate) };
            used_iid = fmt_guid(&*pc_iid);
            if h >= 0 && !candidate.is_null() {
                return (h, candidate, used_iid);
            }
            hr = h;
            if !candidate.is_null() {
                let cvt = *(candidate as *const *const usize);
                let rel: unsafe extern "system" fn(*mut c_void) -> u32 =
                    core::mem::transmute(*cvt.add(2));
                unsafe { rel(candidate) };
            }
        }
        (hr, raw, used_iid)
    };
    let (mut hr, mut raw, mut used_iid) = try_all(allocator);

    let mut private_alloc: *mut c_void = null_mut();
    if (hr < 0 || raw.is_null()) && alloc_type != 0 {
        let alloc_ty = (alloc_type - 1) as u32;
        let mk_alloc: unsafe extern "system" fn(*mut c_void, u32, *const Guid, *mut *mut c_void) -> i32 =
            unsafe { core::mem::transmute(*vt.add(9)) };
        let mut fresh: *mut c_void = null_mut();
        let h = unsafe {
            mk_alloc(
                w.real,
                alloc_ty,
                &objwrap::IID_PC_ALLOCATOR as *const objwrap::Guid as *const Guid,
                &mut fresh,
            )
        };
        if h >= 0 && !fresh.is_null() {
            let (h2, r2, u2) = try_all(fresh);
            subst_log(&format!(
                "list create: allocator {allocator:p} busy (hr={:#x}) -> private {fresh:p} hr={:#x}",
                hr as u32, h2 as u32
            ));
            if h2 >= 0 && !r2.is_null() {
                hr = h2;
                raw = r2;
                used_iid = u2;
                private_alloc = fresh;
            } else {
                let fvt = *(fresh as *const *const usize);
                let rel: unsafe extern "system" fn(*mut c_void) -> u32 =
                    unsafe { core::mem::transmute(*fvt.add(2)) };
                unsafe { rel(fresh) };
            }
        }
    }
    // P-0056: `out` is the title's own destination for the handle. IMG+0x56b69 later
    // dereferences [ctx+0x127c8] as its command stream; logging `out` tells whether the
    // title asked us to store the list at that field or something overwrote it.
    dlog!(
        "DEV CreateCommandListX desc_kind={} allocator={:p} pipeline={:p} asked={} -> pc=(node=1,type={}) iid={} hr={:#x} raw={:p} out={:p}",
        kind, allocator, pipeline, asked, kind, used_iid, hr as u32, raw, out
    );
    if hr >= 0 && !raw.is_null() {
        static LISTS: AtomicU32 = AtomicU32::new(0);
        let n_list = LISTS.fetch_add(1, Relaxed) + 1;
        if n_list % 64 == 0 {
            let reason = unsafe { device_reason(w.real) };
            subst_log(&format!(
                "list #{n_list} created; device reason={reason:#x}{}",
                if reason == 0 { "" } else { " (REMOVED)" }
            ));
        }
        unsafe { objwrap::bind_from_header(Kind::List, raw) };
        let asked_iid = if iid.is_null() {
            objwrap::ZERO_GUID
        } else {
            let g = unsafe { *iid };
            objwrap::Guid { d1: g.d1, d2: g.d2, d3: g.d3, d4: g.d4 }
        };
        let wrapped = if objwrap::cmdlist_layout() {
            // P-0059: console-shaped list (header layout, put/limits zero) -> every command
            // takes the out-of-line table path instead of the inline writer at IMG+0x56b69.
            unsafe { objwrap::wrap_console_list(raw, asked_iid, kind) }
        } else {
            unsafe { objwrap::wrap_with_iid(Kind::List, raw, asked_iid) }
        };

        unsafe { objwrap::set_aux(wrapped, private_alloc as u64) };
        unsafe { *out = wrapped };
    } else if !private_alloc.is_null() {
        let fvt = *(private_alloc as *const *const usize);
        let rel: unsafe extern "system" fn(*mut c_void) -> u32 = unsafe { core::mem::transmute(*fvt.add(2)) };
        unsafe { rel(private_alloc) };
    }
    crate::null_ring::note(73, hr, unsafe { *out as usize });
    hr
}

const SLOT_85: usize = 0x85;

// ---------------------------------------------------------------------------------------------
// B3 (MEASURED by B1/B2): the two contracts this chain fails.
//
// 1. `CreatePlacedResourceX1` refused a VA whose region is only MEM_RESERVE. The console model is
//    "reserve the VA, map physical pages later", and the layer already handles
//    XMemMapPhysicalPages; the offset we need (va - allocation_base) is defined for a reserved
//    region too, so requiring MEM_COMMIT was our own invention.
// 2. `GetResourceAllocationInfo2` forwarded the PC refusal `SizeInBytes = u64::MAX` verbatim. The
//    title asserts that the high dword of the size is zero (IMG+0xabfe1b), and the console ABI has
//    no such "does not fit" answer at this stage: the title owns the memory.
// Both fixes are gated, default OFF, so the old behaviour stays reproducible for A/B.
// ---------------------------------------------------------------------------------------------

/// C2: PC refuses DS|UAV on one resource, and refuses UAV initial state on a DS resource
/// (MEASURED C1 matrix). The console allows both. Gated, default OFF; OFF keeps the console flags.
fn depth_uav_xlat() -> bool {
    static FLAG: OnceLock<bool> = OnceLock::new();
    *FLAG.get_or_init(|| env_flag(&["RTC_SLOT85_DEPTH_UAV_XLAT"]))
}

/// C2 pure: drop UAV only on a depth-stencil resource. Unit-tested.
fn drop_uav_on_depth(flags: u32, enabled: bool) -> u32 {
    if enabled && flags & RESOURCE_FLAG_ALLOW_DEPTH_STENCIL != 0 {
        flags & !RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS
    } else {
        flags
    }
}

/// C2 pure: legal PC initial state for a committed depth-stencil resource. MEASURED C1: DS-only
/// accepts 0 / 0x10 / 0x400 and rejects 0x8; the title's committed path passes 0x8.
fn legal_ds_state(flags: u32, want: u32, enabled: bool) -> u32 {
    if enabled && flags & RESOURCE_FLAG_ALLOW_DEPTH_STENCIL != 0 && want == 0x8 {
        0x10 // D3D12_RESOURCE_STATE_DEPTH_WRITE
    } else {
        want
    }
}

/// S10 gated wrapper-box free (default OFF, A/B via -ObjFree): freeing the
/// ObjWrap/ListObj/HeapWrap boxes on final Release. The title's deferred drain
/// may still read wrapper fields after Release (E1/E3 measured our Release not
/// causal; reading freed memory is the stronger risk this A/B exists to test).
pub fn obj_free_enabled() -> bool {
    static F: OnceLock<bool> = OnceLock::new();
    *F.get_or_init(|| std::env::var("RTC_OBJ_FREE").ok().as_deref().map(str::trim) == Some("1"))
}

fn clear_retry_enabled() -> bool {
    static F: OnceLock<bool> = OnceLock::new();
    *F.get_or_init(|| {
        std::env::var("RTC_DEV_CLEAR_RETRY").ok().as_deref().map(str::trim) != Some("0")
    })
}

/// J6: PC `CreateCommittedResource` rejects many console OptimizedClearValues
/// with E_INVALIDARG (MEASURED probe `tools/scratch/ds2048_probe.rs`: fmt53
/// textures reject ANY non-null clear, matching format or not; depth formats
/// with matching format accept). Retry once without clear on E_INVALIDARG —
/// a created resource without optimized clear beats a failed create (the
/// title asserts on failed creates: 0x14a6390/0x1647d03 family). The drop is
/// subst_log-visible; P1b revisits optimized-clear semantics.
unsafe fn commit_with_clear_retry(
    real: *mut c_void,
    rvt: *const usize,
    desc: *const u8,
    state: u32,
    clear: *const c_void,
    iid: *const Guid,
    out: *mut *mut c_void,
) -> i32 {
    let heap_props: [u32; 5] = [1, 0, 0, 0, 0];
    let commit: CommitFn = unsafe { core::mem::transmute(*rvt.add(27)) };
    let mut res: *mut c_void = null_mut();
    let mut hr = unsafe {
        commit(real, heap_props.as_ptr() as *const u8, 0, desc, state, clear, iid, &mut res)
    };
    if hr == E_INVALIDARG && !clear.is_null() && clear_retry_enabled() {
        subst_log(&format!(
            "committed create E_INVALIDARG with optimized clear {clear:p} -> retry without clear (dropped)"
        ));
        hr = unsafe {
            commit(real, heap_props.as_ptr() as *const u8, 0, desc, state, null_mut(), iid, &mut res)
        };
    }
    if hr >= 0 && !res.is_null() {
        *out = res;
    }
    hr
}

/// D4a: `RTC_SLOT85_HEAP_FALLBACK=1` turns a heap-open failure into a committed resource instead
/// of an early E_INVALIDARG. PRECEDENT larp `heaps.rs`: "a buffer could not be placed in a heap of
/// ours: committed instead". MEASURED D1: the PC opens a heap only over a fully committed region,
/// so a fresh reserved console base can never be opened with a 64 KiB window.
fn heap_fallback() -> bool {
    static FLAG: OnceLock<bool> = OnceLock::new();
    *FLAG.get_or_init(|| env_flag(&["RTC_SLOT85_HEAP_FALLBACK"]))
}

/// D4a pure: the fallback is for textures only. A buffer's contents live at the console VA the
/// title writes through, so moving it to a committed resource would silently break the data; a
/// texture is read through descriptors we translate.
fn fallback_applies(enabled: bool, dimension: u32) -> bool {
    enabled && dimension != 1
}

/// D4a: create a committed PC resource from the console desc. Mirrors the committed path used when
/// a placed texture create fails (same flag translation and state legalisation), without a heap.
/// The returned resource has a different VA than the console ResourceLocation вЂ” a documented debt
/// (STATUS Risks); for E1k a created resource is what the title needs.
unsafe fn committed_from_desc(
    real: *mut c_void,
    rvt: *const usize,
    desc: *const c_void,
    state: u32,
    clear: *const c_void,
    iid: *const Guid,
    out: *mut *mut c_void,
    n: u32,
) -> i32 {
    let old_flags = unsafe { *(desc as *const u32).add(12) };
    let (pc_flags, dropped) = translate_resource_flags(old_flags, 0);
    let old_layout = unsafe { *(desc as *const u32).add(11) };
    let mut d = [0u64; RESOURCE_DESC_PC_BYTES / 8];
    unsafe {
        core::ptr::copy_nonoverlapping(desc as *const u8, d.as_mut_ptr() as *mut u8, RESOURCE_DESC_PC_BYTES);
    }
    if old_layout > 3 || commit_layout_unknown() {
        d[5] &= 0xffff_ffff;
    }
    d[6] = (d[6] & !0xffff_ffff) | (pc_flags & !RESOURCE_FLAG_ALLOW_CROSS_ADAPTER) as u64;
    let st = legal_ds_state(
        pc_flags & !RESOURCE_FLAG_ALLOW_CROSS_ADAPTER,
        state_for_layout(state),
        depth_uav_xlat(),
    );
    let mut res: *mut c_void = null_mut();
    let hr = unsafe { commit_with_clear_retry(real, rvt, d.as_ptr() as *const u8, st, clear, iid, &mut res) };
    dlog!(
        "DEV slot=0x85 (#{}) heap-open fallback -> committed flags {old_flags:#x} -> {pc_flags:#x} \
         (dropped {dropped:#x}) state={st:#x} hr={:#x} res={res:p}",
        n,
        hr as u32
    );
    if hr >= 0 && !res.is_null() {
        unsafe { *out = res };
        pso_thread::note(133, S_OK, res as usize as u64);
        gpu_ring::note_fallback(res as usize, unsafe { resource_gpu_va(res) });
        unsafe { crate::reswrap::wrap_out(out, crate::reswrap::KIND_RESOURCE) };
        S_OK
    } else {
        pso_thread::note(133, if hr < 0 { hr } else { E_FAIL }, 0);
        if hr < 0 { hr } else { E_FAIL }
    }
}

/// B3: `RTC_SLOT85_RESERVED_OK=1` accepts a reserved region for a placed-resource create.
fn slot85_reserved_ok() -> bool {
    static FLAG: OnceLock<bool> = OnceLock::new();
    *FLAG.get_or_init(|| env_flag(&["RTC_SLOT85_RESERVED_OK"]))
}

/// B3: which `VirtualQuery` states may carry a placed resource. Pure, so it is unit-tested.
fn region_state_ok(state: u32, reserved_ok: bool) -> bool {
    state == MEM_COMMIT || (reserved_ok && state == MEM_RESERVE)
}

/// B4: `RTC_SLOT85_RESERVE_COMMIT=1` commits a 64 KiB window at a reserved placement VA before
/// `OpenExistingHeapFromAddress`. MEASURED: a reserved region has `protect=0x0` and the PC heap open
/// returns E_INVALIDARG; committed regions have `protect=0x4` and open successfully. Gated, OFF keeps
/// the honest refusal.
fn reserve_commit() -> bool {
    static FLAG: OnceLock<bool> = OnceLock::new();
    *FLAG.get_or_init(|| env_flag(&["RTC_SLOT85_RESERVE_COMMIT"]))
}

/// Pure: the 64 KiB window that backs one address heap at `va`. Unit-tested.
fn commit_window(va: usize) -> (usize, usize) {
    (va & !(HEAP_WINDOW - 1), HEAP_WINDOW)
}

/// C3: the heap cache owns its entries for the process lifetime, so a committed reserve window
/// cannot be decommitted on eviction. Count them honestly instead; the runner reports the total
/// per run and the process releases them all at exit. No hidden release is claimed.
static RESERVE_WINDOWS: std::sync::atomic::AtomicUsize = std::sync::atomic::AtomicUsize::new(0);

/// B3: `RTC_ALLOC2_NO_POISON=1` never hands the title a poisoned allocation info.
fn alloc2_no_poison() -> bool {
    static FLAG: OnceLock<bool> = OnceLock::new();
    *FLAG.get_or_init(|| env_flag(&["RTC_ALLOC2_NO_POISON"]))
}

/// A D3D12 allocation info is poisoned when `SizeInBytes` does not fit 32 bits (the title asserts on
/// the high dword) or is the documented `UINT64_MAX` refusal. Pure, so it is unit-tested.
fn alloc2_poisoned(size: u64) -> bool {
    size == u64::MAX || (size >> 32) != 0
}

const IID_PC_DEVICE3: Guid = Guid {
    d1: 0x81da_dc15,
    d2: 0x2bad,
    d3: 0x4392,
    d4: [0x93, 0xc5, 0x10, 0x13, 0x45, 0xc4, 0xaa, 0x98],
};

const IID_PC_HEAP: Guid = Guid {
    d1: 0x6b3b_2502,
    d2: 0x6e51,
    d3: 0x45b3,
    d4: [0x90, 0xee, 0x98, 0x84, 0x26, 0x5e, 0x8d, 0xf3],
};

const PC_CREATE_PLACED_RESOURCE: usize = 29;
const PC_OPEN_EXISTING_HEAP_FROM_ADDRESS: usize = 48;
const PC_OPEN_EXISTING_HEAP_FROM_FILE_MAPPING: usize = 49;
const PC_CREATE_RESERVED_RESOURCE: usize = 30;

const D3D12_RESOURCE_STATE_COMMON: u32 = 0;
/// A4: slot 133 `CreatePlacedResourceX1` takes a `D3D12_RESOURCE_DESC1` = 72 bytes, but the first
/// 56 bytes are layout-identical to `D3D12_RESOURCE_DESC` (the extra 16 bytes are
/// `SamplerFeedbackMipRegion` + padding, which a placed-resource create ignores here), so the
/// existing 56-byte read stays. Do NOT reuse this constant for a full DESC1 copy.
const RESOURCE_DESC_PC_BYTES: usize = 56;

const PC_RESOURCE_FLAGS_MASK: u32 = 0x1FF;
const RESOURCE_FLAG_ALLOW_CROSS_ADAPTER: u32 = 0x10;
const RESOURCE_FLAG_ALLOW_DEPTH_STENCIL: u32 = 0x2;
const RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS: u32 = 0x4;
const HEAP_FLAG_SHARED_CROSS_ADAPTER: u32 = 0x20;

fn slot85_layout_rowmajor() -> bool {
    static FLAG: OnceLock<bool> = OnceLock::new();
    *FLAG.get_or_init(|| {
        matches!(std::env::var("RTC_SLOT85_LAYOUT").ok().as_deref(), Some("rowmajor"))
    })
}

fn slot85_layout_swizzle() -> bool {
    static FLAG: OnceLock<bool> = OnceLock::new();
    *FLAG.get_or_init(|| {
        matches!(std::env::var("RTC_SLOT85_LAYOUT").ok().as_deref(), Some("swizzle"))
    })
}

fn slot85_msaa_committed() -> bool {
    static FLAG: OnceLock<bool> = OnceLock::new();
    *FLAG.get_or_init(|| {
        matches!(std::env::var("RTC_SLOT85_MSAA").ok().as_deref(), Some("committed"))
    })
}

fn commit_layout_unknown() -> bool {
    static F: OnceLock<bool> = OnceLock::new();
    *F.get_or_init(|| std::env::var("RTC_DEV_COMMIT_LAYOUT_UNKNOWN").map(|v| v == "1").unwrap_or(false))
}

fn tex_align_on() -> bool {
    static F: OnceLock<bool> = OnceLock::new();
    *F.get_or_init(|| std::env::var("RTC_DEV_TEX_ALIGN").map(|v| v == "1").unwrap_or(false))
}

/// J9h A/B: pass no OptimizedClearValue to PC placed creates (see call site).
fn placed_clear_drop() -> bool {
    static FLAG: OnceLock<bool> = OnceLock::new();
    *FLAG.get_or_init(|| std::env::var("RTC_DEV_PLACED_CLEAR_DROP").map(|v| v == "1").unwrap_or(false))
}

/// P-0039 (default OFF): reuse one opened heap per allocation base instead of opening a fresh
/// multi-GB heap for every placement. MEASURED P-0038: 37 opens of the same growing region
/// exhausted the PC heap budget and call #38 answered E_OUTOFMEMORY.
/// P-0041 В§1.3 (default OFF): one CREATE line per placed/committed create, so two runs can be
/// diffed offline (`tools/scratch/create_ab.py`). Diagnostic only; it does not change any decision.
fn create_log_enabled() -> bool {
    static FLAG: OnceLock<bool> = OnceLock::new();
    *FLAG.get_or_init(|| matches!(std::env::var("RTC_DIAG_CREATE_LOG").ok().as_deref(), Some("1")))
}

fn slot85_heap_cache() -> bool {
    static FLAG: OnceLock<bool> = OnceLock::new();
    *FLAG.get_or_init(|| matches!(std::env::var("RTC_SLOT85_HEAP_CACHE").ok().as_deref(), Some("1")))
}

/// (allocation base -> (heap, heap size)). The heap is never released here: placed resources hold
/// their own reference and the cache must outlive them; the process is short-lived by design.
static HEAP_CACHE: Mutex<Vec<(usize, usize, u64)>> = Mutex::new(Vec::new());

fn heap_cache_get(base: usize) -> Option<(usize, u64)> {
    let g = HEAP_CACHE.lock().ok()?;
    g.iter().find(|(b, _, _)| *b == base).map(|(_, h, s)| (*h, *s))
}

/// P-0042: the cache owns ONE reference per entry. MEASURED (P-0041): without it the per-call
/// `release_com(heap)` dropped the cached heap to zero, D3D12Core recycled the object and the next
/// `CreatePlacedResource` on the stale pointer answered E_INVALIDARG (`heap_size` under the same
/// pointer changed 0x89700000 -> 0x400000 in the CREATE log).
fn heap_cache_put(base: usize, heap: *mut c_void, size: u64) {
    if base == 0 || heap.is_null() {
        return;
    }
    match heap_cache_store(base, 0, size, true) {
        CacheOp::Store => {
            unsafe { add_ref_com(heap) };
            // S5: if a concurrent insert won the race, our extra AddRef must not leak.
            if heap_cache_store(base, heap as usize, size, false) != CacheOp::Store {
                unsafe { release_com(heap) };
            } else {
                dlog!("HEAP_CACHE open base={base:#x} heap={heap:p} size={size:#x} live={}", heap_cache_len());
            }
        }
        CacheOp::Replace(_) => {
            unsafe { add_ref_com(heap) };
            match heap_cache_store(base, heap as usize, size, false) {
                CacheOp::Replace(old) => {
                    unsafe { release_com(old as *mut c_void) };
                    dlog!(
                        "HEAP_CACHE close base={base:#x} heap={old:#x} -> open heap={heap:p} size={size:#x} live={}",
                        heap_cache_len()
                    );
                }
                _ => unsafe { release_com(heap) },
            }
        }
        CacheOp::Keep | CacheOp::Full => {}
    }
}

/// What `heap_cache_store` decided, so the caller knows whether to touch a refcount.
#[derive(Clone, Copy, PartialEq, Eq, Debug)]
enum CacheOp {
    /// a new entry would be created
    Store,
    /// an existing entry would be replaced by a larger heap (carries the old heap pointer)
    Replace(usize),
    /// the existing entry is already at least as large
    Keep,
    /// the table is full (bounded on purpose)
    Full,
}

/// Pure decision + mutation of the table (no COM calls, so it is unit-testable).
/// `dry_run` only reports what would happen.
fn heap_cache_store(base: usize, heap: usize, size: u64, dry_run: bool) -> CacheOp {
    let Ok(mut g) = HEAP_CACHE.lock() else { return CacheOp::Keep };
    if let Some(e) = g.iter_mut().find(|(b, _, _)| *b == base) {
        if size > e.2 {
            let old = e.1;
            if !dry_run {
                e.1 = heap;
                e.2 = size;
            }
            return CacheOp::Replace(old);
        }
        return CacheOp::Keep;
    }
    if g.len() >= 16 {
        return CacheOp::Full;
    }
    if !dry_run {
        g.push((base, heap, size));
    }
    CacheOp::Store
}

fn heap_cache_len() -> usize {
    HEAP_CACHE.lock().map(|g| g.len()).unwrap_or(0)
}

unsafe fn add_ref_com(p: *mut c_void) {
    if p.is_null() {
        return;
    }
    let vt = *(p as *const *const usize);
    let add: unsafe extern "system" fn(*mut c_void) -> u32 = core::mem::transmute(*vt.add(1));
    add(p);
}

static SLOT85_CALLS: AtomicU32 = AtomicU32::new(0);

type OpenHeapFn = unsafe extern "system" fn(*mut c_void, *const c_void, *const Guid, *mut *mut c_void) -> i32;
type CommitFn = unsafe extern "system" fn(
    *mut c_void,
    *const u8,
    u32,
    *const u8,
    u32,
    *const c_void,
    *const Guid,
    *mut *mut c_void,
) -> i32;
type PlacedFn = unsafe extern "system" fn(
    *mut c_void,
    *mut c_void,
    u64,
    *const c_void,
    u32,
    *const c_void,
    *const Guid,
    *mut *mut c_void,
) -> i32;
type QiFn = unsafe extern "system" fn(*mut c_void, *const Guid, *mut *mut c_void) -> i32;
type ReleaseFn = unsafe extern "system" fn(*mut c_void) -> u32;

/// P-0032 (MEASURED): the title passes 0x3/0x6 here for textures; PC D3D12
/// rejects those with E_INVALIDARG while every COMMON create succeeded. The
/// create state is unobservable - the first barrier carries the real state -
/// so always create in COMMON.
///
/// A4 (MEASURED, GDKX d3d12_xs.h Device11): slot 133 is `CreatePlacedResourceX1` and its 4th
/// argument is a `D3D12_BARRIER_LAYOUT`, not a `D3D12_RESOURCE_STATES`: 0 = COMMON,
/// 3 = UNORDERED_ACCESS, 6 = SHADER_RESOURCE, 0xffffffff = UNDEFINED. The old "console states
/// 0x3/0x6" reading was a RESOURCE_STATES label on barrier-layout values; the create path is
/// unchanged (COMMON) because the PC create still cannot take those values.
fn translate_initial_state(_state: u32) -> u32 {
    D3D12_RESOURCE_STATE_COMMON
}

fn heap_offset(va: usize, allocation_base: usize) -> Option<u64> {
    va.checked_sub(allocation_base).map(|d| d as u64)
}

fn translate_resource_flags(flags: u32, heap_flags: u32) -> (u32, u32) {
    let mut pc = flags & PC_RESOURCE_FLAGS_MASK;
    // C2: targeted, not global вЂ” only DS resources lose UAV; the colour twin is a P1b concern.
    pc = drop_uav_on_depth(pc, depth_uav_xlat());
    let dropped = flags & !PC_RESOURCE_FLAGS_MASK;
    if heap_flags & HEAP_FLAG_SHARED_CROSS_ADAPTER != 0 {
        pc |= RESOURCE_FLAG_ALLOW_CROSS_ADAPTER;
    } else {
        pc &= !RESOURCE_FLAG_ALLOW_CROSS_ADAPTER;
    }
    (pc, dropped)
}

unsafe fn release_com(p: *mut c_void) {
    if !p.is_null() {
        let vt = *(p as *const *const usize);
        let rel: ReleaseFn = core::mem::transmute(*vt.add(2));
        rel(p);
    }
}

unsafe fn resource_gpu_va(res: *mut c_void) -> u64 {
    if res.is_null() {
        return 0;
    }
    let vt = *(res as *const *const usize);
    let f: unsafe extern "system" fn(*mut c_void) -> u64 = core::mem::transmute(*vt.add(11));
    f(res)
}

unsafe fn clear_debug_breaks(device: *mut c_void) {
    let vt = *(device as *const *const usize);
    let qi: QiFn = core::mem::transmute(*vt);
    let mut q: *mut c_void = null_mut();
    if qi(device, &IID_PC_INFOQUEUE, &mut q) < 0 || q.is_null() {
        return;
    }
    let qvt = *(q as *const *const usize);
    let set: unsafe extern "system" fn(*mut c_void, u32, i32) = core::mem::transmute(*qvt.add(31));
    set(q, 0, 0);
    set(q, 1, 0);
    release_com(q);
}

#[repr(C)]
struct ModuleEntry32W {
    dw_size: u32,
    th32_module_id: u32,
    th32_process_id: u32,
    glblcnt_usage: u32,
    proccnt_usage: u32,
    mod_base_addr: *mut u8,
    mod_base_size: u32,
    h_module: *mut c_void,
    sz_module: [u16; 256],
    sz_exe_path: [u16; 260],
}

#[link(name = "kernel32")]
unsafe extern "system" {
    fn CreateToolhelp32Snapshot(flags: u32, pid: u32) -> *mut c_void;
    fn Module32FirstW(snapshot: *mut c_void, entry: *mut ModuleEntry32W) -> i32;
    fn Module32NextW(snapshot: *mut c_void, entry: *mut ModuleEntry32W) -> i32;
    fn GetCurrentProcessId() -> u32;
    fn CloseHandle(handle: *mut c_void) -> i32;
}

type SectionForVaFn = unsafe extern "system" fn(usize, *mut usize, *mut usize) -> i32;

static SECTION_LOOKUP: AtomicUsize = AtomicUsize::new(0);

fn section_lookup() -> Option<SectionForVaFn> {
    let cached = SECTION_LOOKUP.load(Relaxed);
    if cached == usize::MAX {
        return None;
    }
    if cached != 0 {
        return Some(unsafe { core::mem::transmute(cached) });
    }
    let mut found = 0usize;
    unsafe {
        let snapshot = CreateToolhelp32Snapshot(0x8 | 0x10, GetCurrentProcessId());
        if !snapshot.is_null() && snapshot as isize != -1 {
            let mut entry: ModuleEntry32W = core::mem::zeroed();
            entry.dw_size = core::mem::size_of::<ModuleEntry32W>() as u32;
            let mut ok = Module32FirstW(snapshot, &mut entry);
            while ok != 0 {
                let p = GetProcAddress(entry.h_module, b"rtc_xmem_section_for_va\0".as_ptr());
                if !p.is_null() {
                    found = p as usize;
                    break;
                }
                ok = Module32NextW(snapshot, &mut entry);
            }
            CloseHandle(snapshot);
        }
    }
    SECTION_LOOKUP.store(if found == 0 { usize::MAX } else { found }, Relaxed);
    if found == 0 { None } else { Some(unsafe { core::mem::transmute(found) }) }
}

unsafe extern "system" fn create_placed_resource_x(
    this: *mut c_void,
    va: usize,
    desc: *const c_void,
    state: u32,
    clear: *const c_void,
    iid: *const Guid,
    out: *mut *mut c_void,
) -> i32 {
    let seq = pc_ring_note(0x85, this as usize, va, desc as usize, state as usize);
    let hr = unsafe { create_placed_resource_x_impl(this, va, desc, state, clear, iid, out) };
    pc_ring_fill_ret(seq, hr);
    if hr >= 0 {
        ledger_note_success(desc as *const u8);
    }
    hr
}

unsafe extern "system" fn create_placed_resource_x_impl(
    this: *mut c_void,
    va: usize,
    desc: *const c_void,
    state: u32,
    clear: *const c_void,
    iid: *const Guid,
    out: *mut *mut c_void,
) -> i32 {
    let n = SLOT85_CALLS.fetch_add(1, Relaxed) + 1;
    subst_log(&format!("0x85 enter #{n} va={va:#x}"));

    if out.is_null() || !writable(out as usize, core::mem::size_of::<*mut c_void>()) {
        dlog!("DEV slot=0x85 (#{}) out={:p} unusable -> E_POINTER", n, out);
        return E_POINTER;
    }
    *out = null_mut();

    let asked = unsafe { guid_at(iid as usize) };
    let guard = crate::diag_veh::guard_state()
        .map(|(b, o)| format!("{b}/{o:#x}"))
        .unwrap_or_else(|| "?".into());
    // A4 (MEASURED, GDKX d3d12_xs.h Device11): this slot is `CreatePlacedResourceX1`
    // (pDevice, ResourceLocation VA, pDesc D3D12_RESOURCE_DESC1, InitialLayout
    // D3D12_BARRIER_LAYOUT, pClear, riid, ppv). The 4th argument is a BARRIER LAYOUT, not a
    // RESOURCE_STATES: 0 COMMON, 3 UNORDERED_ACCESS, 6 SHADER_RESOURCE, 0xffffffff UNDEFINED.
    // The emitted string below is kept byte-identical to the pre-A4 one on purpose: it runs once
    // per placed-resource create and a longer line measurably moves the wall (log I/O timing).
    dlog!(
        "DEV slot=0x85 [label UNPROVEN: past the 83-entry header table; the argument shape is a \
         placed-resource create over a VA] (#{}) this={:p} va={:#x} desc={:p} state={:#x} clear={:p} riid={} out={:p} guard={}",
        n, this, va, desc, state, clear, asked.as_deref().unwrap_or("<unreadable>"), out, guard
    );

    if this.is_null() || desc.is_null() || iid.is_null() || asked.is_none() {
        dlog!("DEV slot=0x85 (#{}) null/unreadable pointer argument -> E_POINTER", n);
        return E_POINTER;
    }
    if va == 0 {
        dlog!("DEV slot=0x85 (#{}) va is NULL -> E_INVALIDARG", n);
        return E_INVALIDARG;
    }
    if !readable(desc as usize, RESOURCE_DESC_PC_BYTES) {
        dlog!("DEV slot=0x85 (#{}) desc not readable for {} bytes -> E_POINTER", n, RESOURCE_DESC_PC_BYTES);
        return E_POINTER;
    }
    {

        let w = core::slice::from_raw_parts(desc as *const u32, RESOURCE_DESC_PC_BYTES / 4);
        dlog!("DEV slot=0x85 (#{}) desc words={:x?}", n, w);
        subst_log(&format!("0x85 #{n} desc words={:x?}", w));
    }

    // J9h A/B v2 (RTC_DEV_MARK133_SKIP=1): marker-epilogue placements go to the
    // committed path instead of the section heap (out still written, so no
    // null-out dispatch confound). Flip gone -> section placements implicated;
    // flip unchanged -> placements innocent.
    if mark133_skip()
        && n > 4000
        && unsafe { crate::heapwrap::caller_desc() }.ends_with("+0x193e2db")
    {
        let w = unsafe { &*(this as *const DevWrap) };
        if !w.real.is_null() {
            static MARKREDIR: AtomicU32 = AtomicU32::new(0);
            if MARKREDIR.fetch_add(1, Relaxed) < 16 {
                crate::typed_common::trace_try(&format!(
                    "MARKREDIR n={n} va={va:#x} t_ms={}",
                    crate::typed_common::tick_ms()
                ));
            }
            subst_log(&format!("0x85 #{n} marker-epilogue placement -> committed redirect (A/B)"));
            let rvt = unsafe { *(w.real as *const *const usize) };
            return unsafe { committed_from_desc(w.real, rvt, desc, state, clear, iid, out, n) };
        }
    }

    // J9h decisive A/B (RTC_DEV_ALL_COMMITTED=1): EVERY slot-133 placement goes
    // committed; zero OpenExistingHeap* calls. External research H1/H3: if the
    // flip persists with no section/address heap opens at all, heap-open
    // finalization/scatter-under-heap mechanisms are dead.
    if all_committed_on() {
        let w = unsafe { &*(this as *const DevWrap) };
        if !w.real.is_null() {
            static ALLCOMMIT: AtomicU32 = AtomicU32::new(0);
            if ALLCOMMIT.fetch_add(1, Relaxed) < 16 {
                crate::typed_common::trace_try(&format!(
                    "ALLCOMMIT n={n} va={va:#x} t_ms={}",
                    crate::typed_common::tick_ms()
                ));
            }
            let rvt = unsafe { *(w.real as *const *const usize) };
            return unsafe { committed_from_desc(w.real, rvt, desc, state, clear, iid, out, n) };
        }
    }

    // J9h A/B: burst placements -> committed (see burst_commit_from).
    if (n as u64) > burst_commit_from() {
        let w = unsafe { &*(this as *const DevWrap) };
        if !w.real.is_null() {
            static BURSTREDIR: AtomicU32 = AtomicU32::new(0);
            if BURSTREDIR.fetch_add(1, Relaxed) < 16 {
                crate::typed_common::trace_try(&format!(
                    "BURSTREDIR n={n} va={va:#x} t_ms={}",
                    crate::typed_common::tick_ms()
                ));
            }
            subst_log(&format!("0x85 #{n} burst placement -> committed redirect (A/B)"));
            let rvt = unsafe { *(w.real as *const *const usize) };
            return unsafe { committed_from_desc(w.real, rvt, desc, state, clear, iid, out, n) };
        }
    }

    let mut mbi = MemoryBasicInformation::default();
    let got = VirtualQuery(va as *const c_void, &mut mbi, core::mem::size_of::<MemoryBasicInformation>());
    let reserved_ok = slot85_reserved_ok();
    if got == 0 || !region_state_ok(mbi.state, reserved_ok) || mbi.allocation_base == 0 || mbi.ty == MEM_IMAGE {
        dlog!(
            "DEV slot=0x85 (#{}) VirtualQuery got={} state={:#x} type={:#x} alloc_base={:#x} reserved_ok={reserved_ok} -> E_INVALIDARG",
            n, got, mbi.state, mbi.ty, mbi.allocation_base
        );
        pso_thread::note(133, E_INVALIDARG, 0);
        return E_INVALIDARG;
    }
    if mbi.state == MEM_RESERVE {
        dlog!(
            "DEV slot=0x85 (#{}) accepted RESERVED region base={:#x} region_size={:#x} va={:#x} protect={:#x} (RTC_SLOT85_RESERVED_OK=1)",
            n, mbi.allocation_base, mbi.region_size, va, mbi.protect
        );
        // B4: the PC heap open needs accessible pages. Commit one 64 KiB window at the placement
        // VA (the console title reserves the whole pool and maps pages on demand). Never commit the
        // multi-GiB region: that would change the title's memory model and commit budget.
        if reserve_commit() {
            let (base, size) = commit_window(va);
            let got = unsafe { VirtualAlloc(base as *mut c_void, size, MEM_COMMIT, PAGE_READWRITE) };
            if got.is_null() {
                dlog!(
                    "DEV slot=0x85 (#{}) reserve commit base={:#x} size={:#x} FAILED -> E_INVALIDARG",
                    n, base, size
                );
                pso_thread::note(133, E_INVALIDARG, 0);
                return E_INVALIDARG;
            }
            let windows = RESERVE_WINDOWS.fetch_add(1, std::sync::atomic::Ordering::Relaxed) + 1;
            dlog!(
                "DEV slot=0x85 (#{}) reserve commit base={:#x} size={:#x} -> {:#x} RESERVE_WINDOWS n={} (RTC_SLOT85_RESERVE_COMMIT=1)",
                n, base, size, got as usize, windows
            );
        }
    }
    let Some(offset) = heap_offset(va, mbi.allocation_base) else { return E_INVALIDARG };
    dlog!(
        "DEV slot=0x85 (#{}) region alloc_base={:#x} region_size={:#x} type={:#x} protect={:#x} -> heap offset={:#x}",
        n, mbi.allocation_base, mbi.region_size, mbi.ty, mbi.protect, offset
    );

    let w = &*(this as *const DevWrap);
    let real = w.real;
    let rvt = *(real as *const *const usize);
    let qi: QiFn = core::mem::transmute(*rvt);
    let mut dev3: *mut c_void = null_mut();
    let hr = qi(real, &IID_PC_DEVICE3, &mut dev3);
    if hr < 0 || dev3.is_null() {
        dlog!("DEV slot=0x85 (#{}) QueryInterface(ID3D12Device3) hr={:#x} -> returned unchanged", n, hr as u32);
        return if hr < 0 { hr } else { E_NOINTERFACE };
    }
    let d3vt = *(dev3 as *const *const usize);
    let mut heap: *mut c_void = null_mut();
    let mut heap_offset = offset;
    let mut opened = false;
    // P-0042: a heap handed out by the cache is owned by the cache. Releasing it here would drop the
    // cache's only reference and leave a dangling pointer (MEASURED P-0041/P-0042: the object was
    // recycled and the next call crashed reading its vtable).
    let mut from_cache = false;
    // J9g: section-heap cache key (handle | top bit, disjoint from VA alloc bases).
    let mut section_key: usize = 0;

    if matches!(std::env::var("RTC_SLOT85_HEAP").ok().as_deref(), Some("section")) {
        match section_lookup() {
            Some(lookup) => {
                let (mut section, mut section_offset) = (0usize, 0usize);
                let found = unsafe { lookup(va, &mut section, &mut section_offset) };
                subst_log(&format!(
                    "0x85 #{n} section lookup found={found} section={section:#x} off={section_offset:#x}"
                ));
                if found == 1 && section != 0 {
                    // J9g: reuse one heap per section. MEASURED (j9g-trlong1): opening a
                    // fresh heap per call exhausts the driver (125 successes on section
                    // 0x24f4, then OpenExistingHeapFromFileMapping = E_OUTOFMEMORY on every
                    // marker-phase call; checker A then fails and obj+0x240 stays null).
                    section_key = section | (1usize << 63);
                    if slot85_heap_cache() {
                        if let Some((cached, _sz)) = heap_cache_get(section_key) {
                            heap = cached as *mut c_void;
                            heap_offset = section_offset as u64;
                            opened = true;
                            from_cache = true;
                            dlog!(
                                "DEV slot=0x85 (#{}) section heap cache hit section={section:#x} off={section_offset:#x}",
                                n
                            );
                            subst_log(&format!(
                                "0x85 #{n} section heap cache hit section={section:#x} heap={heap:p}"
                            ));
                        }
                    }
                    if !opened {
                        let open_section: OpenHeapFn =
                            core::mem::transmute(*d3vt.add(PC_OPEN_EXISTING_HEAP_FROM_FILE_MAPPING));
                        let hr_section = open_section(
                            dev3,
                            section as *const c_void,
                            &IID_PC_HEAP,
                            &mut heap,
                        );
                        dlog!(
                            "DEV slot=0x85 (#{}) OpenExistingHeapFromFileMapping section={:#x} off={:#x} hr={:#x} heap={:p}",
                            n, section, section_offset, hr_section as u32, heap
                        );
                        subst_log(&format!(
                            "0x85 #{n} OpenExistingHeapFromFileMapping hr={:#x} heap={heap:p}",
                            hr_section as u32
                        ));
                        if hr_section >= 0 && !heap.is_null() {
                            heap_offset = section_offset as u64;
                            opened = true;
                        } else {
                            release_com(dev3);
                            return if hr_section < 0 { hr_section } else { E_FAIL };
                        }
                    }
                } else {
                    dlog!("DEV slot=0x85 (#{}) no section for va={:#x} (found={}); falling back to the address heap", n, va, found);
                }
            }
            None => dlog!("DEV slot=0x85 (#{}) section lookup symbol not found; falling back to the address heap", n),
        }
    }

    if !opened {
        // P-0039: reuse the heap already opened for this allocation base.
        // MEASURED (P-0038): the title places many resources inside one growing multi-GB private
        // region, and this code opened a NEW heap over the whole region on every call. The region
        // size changes with every commit, so every open produced a distinct multi-GB heap until the
        // PC heap budget ran out: call #38 answered `OpenExistingHeapFromAddress hr=0x8007000e`,
        // the title's create returned NULL and `IMG+0x6eb888` fired on that NULL.
        // A heap is a placement container, so one per base is enough while the offset fits.
        let base = mbi.allocation_base;
        if slot85_heap_cache() {
            if let Some((cached, size)) = heap_cache_get(base) {
                if offset < size {
                    dlog!(
                        "HEAPCACHE hit base={base:#x} heap={:#x} size={size:#x} off={offset:#x} (#{n})",
                        cached
                    );
                    heap = cached as *mut c_void;
                    opened = true;
                    from_cache = true;
                } else {
                    dlog!(
                        "HEAPCACHE miss base={base:#x} cached_size={size:#x} off={offset:#x} -> reopen (#{n})"
                    );
                }
            }
        }
    }
    if !opened {
        let open: OpenHeapFn = core::mem::transmute(*d3vt.add(PC_OPEN_EXISTING_HEAP_FROM_ADDRESS));
        let hr_addr = open(dev3, mbi.allocation_base as *const c_void, &IID_PC_HEAP, &mut heap);
        dlog!("DEV slot=0x85 (#{}) OpenExistingHeapFromAddress hr={:#x} heap={:p}", n, hr_addr as u32, heap);
        subst_log(&format!(
            "0x85 #{n} OpenExistingHeapFromAddress hr={:#x} heap={heap:p}",
            hr_addr as u32
        ));
        if hr_addr < 0 || heap.is_null() {
            let dimension = unsafe { *(desc as *const u32) };
            let use_fallback = fallback_applies(heap_fallback(), dimension);
            release_com(dev3);
            if use_fallback {
                dlog!(
                    "DEV slot=0x85 (#{}) OpenExistingHeapFromAddress failed (hr={:#x}); \
                     RTC_SLOT85_HEAP_FALLBACK -> committed resource (larp heaps precedent)",
                    n,
                    hr_addr as u32
                );
                return unsafe { committed_from_desc(real, rvt, desc, state, clear, iid, out, n) };
            }
            // D3: without this note the ring hides the failing create and shows only the last
            // successful 0x85, which reads as "the create worked".
            pso_thread::note(133, if hr_addr < 0 { hr_addr } else { E_FAIL }, 0);
            return if hr_addr < 0 { hr_addr } else { E_FAIL };
        }
    }
    release_com(dev3);

    let hvt = *(heap as *const *const usize);
    let get_desc: unsafe extern "system" fn(*mut c_void, *mut u8) =
        core::mem::transmute(*hvt.add(8));
    let mut heap_words = [0u64; 6];
    get_desc(heap, heap_words.as_mut_ptr() as *mut u8);
    let heap_flags = heap_words[5] as u32;
    // P-0041 В§1.3: one line per create, so the cache A/B is a diff of two files instead of a guess.
    let cache_tag = if !slot85_heap_cache() {
        "off"
    } else if opened {
        "hit"
    } else {
        "miss"
    };
    if slot85_heap_cache() && !heap.is_null() {
        // J9g: section-opened heaps cache under the section key (one per section);
        // address-opened heaps keep the per-allocation-base key.
        let key = if section_key != 0 { section_key } else { mbi.allocation_base };
        heap_cache_put(key, heap, heap_words[0]);
    }
    if matches!(std::env::var("RTC_SLOT85_DIAG").ok().as_deref(), Some("1")) {
        dlog!(
            "DEV slot=0x85 (#{}) heap desc size={} bytes ({:#x}) align={:#x} flags={:#x}",
            n, heap_words[0], heap_words[0], heap_words[4], heap_flags
        );
        subst_log(&format!(
            "0x85 #{n} heap size={:#x} align={:#x} flags={:#x}",
            heap_words[0], heap_words[4], heap_flags
        ));
    }

    let st = translate_initial_state(state);
    if st != state {
        dlog!("DEV slot=0x85 (#{}) state {:#x} -> COMMON (PC rejects non-COMMON at create; P-0032)", n, state);
    }
    let old_flags = unsafe { *(desc as *const u32).add(12) };
    let (pc_flags, dropped) = translate_resource_flags(old_flags, heap_flags);
    let mut desc_copy = [0u64; RESOURCE_DESC_PC_BYTES / 8];
    unsafe {
        core::ptr::copy_nonoverlapping(desc as *const u8, desc_copy.as_mut_ptr() as *mut u8, RESOURCE_DESC_PC_BYTES);
    }

    desc_copy[6] = (desc_copy[6] & !0xffff_ffff) | pc_flags as u64;
    if pc_flags != old_flags {
        dlog!(
            "DEV slot=0x85 (#{}) desc flags {:#x} -> {:#x} (heap flags {:#x}, dropped {:#x})",
            n, old_flags, pc_flags, heap_flags, dropped
        );
    }

    let old_layout = unsafe { *(desc as *const u32).add(11) };
    if old_layout > 3 {

        desc_copy[5] &= 0xffff_ffff;
        dlog!("DEV slot=0x85 (#{}) console tile layout {old_layout:#x} -> UNKNOWN", n);
    }
    if slot85_layout_swizzle()
        && heap_flags & HEAP_FLAG_SHARED_CROSS_ADAPTER != 0
        && old_layout == 0
        && desc_copy[0] & 0xffff_ffff != 1
    {
        desc_copy[5] = (desc_copy[5] & 0xffff_ffff) | (3u64 << 32);
        dlog!("DEV slot=0x85 (#{}) desc layout UNKNOWN -> 64KB_STANDARD_SWIZZLE (cross-adapter heap)", n);
        subst_log(&format!("0x85 #{n} layout UNKNOWN -> 64KB_STANDARD_SWIZZLE"));
    }
    // J9h A/B (RTC_SLOT85_LAYOUT=rowmajor): cross-adapter placed textures get
    // ROW_MAJOR instead of swizzle/UNKNOWN. Debug-layer MEASURED both other
    // forms invalid here (ids 0x257 swizzle-unsupported, 0x27e cross-adapter
    // layout rule); ROW_MAJOR is the only remaining driver-valid form.
    if slot85_layout_rowmajor()
        && heap_flags & HEAP_FLAG_SHARED_CROSS_ADAPTER != 0
        && (desc_copy[5] >> 32) == 0
        && desc_copy[0] & 0xffff_ffff != 1
    {
        desc_copy[5] = (desc_copy[5] & 0xffff_ffff) | (1u64 << 32);
        subst_log(&format!("0x85 #{n} layout UNKNOWN -> ROW_MAJOR (cross-adapter heap, A/B)"));
    }
    let place: PlacedFn = core::mem::transmute(*rvt.add(PC_CREATE_PLACED_RESOURCE));

    if desc_copy[0] & 0xffff_ffff == 1 && heap_offset & 0xFFFF != 0 {
        let aligned = (heap_offset + 0xFFFF) & !0xFFFF;
        subst_log(&format!(
            "0x85 #{n} buffer offset {heap_offset:#x} -> {aligned:#x} (64 KiB placement)"
        ));
        heap_offset = aligned;
    }
    // J9h A/B (RTC_DEV_TEX_ALIGN=1): round texture heap offsets up to their
    // allocation alignment (buffers already round to 64 KiB above).
    if tex_align_on() && (desc_copy[0] & 0xffff_ffff) != 1 {
        if let Some(rd) = unsafe { crate::alloc_info::ResourceDesc::read(desc as *const u8) } {
            if let Some(info) = crate::alloc_info::for_desc(&rd) {
                if info.alignment > 1 && heap_offset % info.alignment != 0 {
                    heap_offset = (heap_offset + info.alignment - 1) & !(info.alignment - 1);
                    subst_log(&format!(
                        "0x85 #{n} texture offset -> {heap_offset:#x} (align {:#x}, A/B)",
                        info.alignment
                    ));
                }
            }
        }
    }
    // J9h alignment audit: placed textures whose heap offset is not a multiple
    // of their allocation alignment (cold, first 32 hits only).
    {
        static ALIGNMIS: AtomicU32 = AtomicU32::new(0);
        let dim0 = unsafe { *(desc as *const u32) };
        if dim0 != 1 {
            if let Some(rd) = unsafe { crate::alloc_info::ResourceDesc::read(desc as *const u8) } {
                if let Some(info) = crate::alloc_info::for_desc(&rd) {
                    if info.alignment > 1 && heap_offset % info.alignment != 0 && ALIGNMIS.fetch_add(1, Relaxed) < 32 {
                        crate::typed_common::trace_try(&format!(
                            "ALIGNMIS n={n} va={va:#x} off={heap_offset:#x} align={align:#x} dim={dim0} t_ms={}",
                            crate::typed_common::tick_ms(),
                            align = info.alignment
                        ));
                    }
                }
            }
        }
    }
    let mut res: *mut c_void = null_mut();
    // J9h A/B (RTC_DEV_PLACED_CLEAR_DROP=1): pass no OptimizedClearValue to PC
    // placed creates. The post-J9g flip lands after placements carrying clear
    // values (MARKDR samples); committed paths already retry without clear (S8).
    let clear_arg = if placed_clear_drop() {
        core::ptr::null()
    } else {
        clear
    };
    let hr = place(real, heap, heap_offset, desc_copy.as_ptr() as *const c_void, st, clear_arg, iid, &mut res);
    dlog!("DEV slot=0x85 (#{}) REAL CreatePlacedResource hr={:#x} res={:p} off={:#x}", n, hr as u32, res, heap_offset);
    if create_log_enabled() {
        let width = unsafe { core::ptr::read_unaligned((desc as *const u64).add(2)) };
        let dim = unsafe { core::ptr::read_unaligned(desc as *const u32) };
        let caller = unsafe { crate::heapwrap::caller_desc() };
        dlog!(
            "CREATE kind=placed n={n} heap={heap:p} heap_size={:#x} heap_align={:#x} heap_flags={:#x} \
             offset={heap_offset:#x} dim={dim} width={width:#x} desc_size={width:#x} flags={pc_flags:#x} \
             state={state:#x} hr={:#x} cache={cache_tag} caller={caller}",
            heap_words[0], heap_words[4], heap_flags, hr as u32
        );
    }
    let reason = device_reason(w.real);
    subst_log(&format!(
        "0x85 #{n} CreatePlacedResource hr={:#x} res={res:p} off={heap_offset:#x} device_reason={reason:#x}",
        hr as u32
    ));

    if hr < 0 || res.is_null() {

        if debug_layer_enabled() {
            log_info_queue(real, &format!("0x85 (#{n})"));
        }

        let dimension = unsafe { *(desc as *const u32) };
        let sample_count = unsafe { *(desc as *const u32).add(9) };
        let width = unsafe { *(desc as *const u64).add(2) };
        let height = unsafe { *(desc as *const u32).add(6) };

        // P-0032 (MEASURED): an address heap is buffers-only on PC - 25/25
        // placed textures returned E_INVALIDARG, 3/3 buffers succeeded - so
        // every texture that cannot be placed takes the committed pool path.
        if slot85_msaa_committed() && dimension != 1 {
            let mut committed = [0u64; RESOURCE_DESC_PC_BYTES / 8];
            unsafe {
                core::ptr::copy_nonoverlapping(
                    desc as *const u8,
                    committed.as_mut_ptr() as *mut u8,
                    RESOURCE_DESC_PC_BYTES,
                );
            }
            if old_layout > 3 || commit_layout_unknown() {
                committed[5] &= 0xffff_ffff;
            }

            committed[6] = (committed[6] & !0xffff_ffff)
                | (pc_flags & !RESOURCE_FLAG_ALLOW_CROSS_ADAPTER) as u64;
            // The console state doubles as the layout index here (0x6 -> 0xc0, 0x3 -> 0x8);
            // both are valid PC states and the title barriers the resource before use.
            let committed_state = legal_ds_state(
                pc_flags & !RESOURCE_FLAG_ALLOW_CROSS_ADAPTER,
                state_for_layout(state),
                depth_uav_xlat(),
            );
            if committed_state != state_for_layout(state) {
                dlog!(
                    "DEV slot=0x85 (#{}) committed DS state {:#x} -> {:#x} (RTC_SLOT85_DEPTH_UAV_XLAT=1)",
                    n,
                    state_for_layout(state),
                    committed_state
                );
            }
            let mut res2: *mut c_void = null_mut();
            let hr2 = unsafe {
                commit_with_clear_retry(
                    real,
                    rvt,
                    committed.as_ptr() as *const u8,
                    committed_state,
                    clear,
                    iid,
                    &mut res2,
                )
            };
            dlog!(
                "DEV slot=0x85 (#{}) texture dim={dimension} {width}x{height} samples={sample_count} \
                 placed hr={:#x} -> committed state={committed_state:#x} hr={:#x} res={:p}",
                n, hr as u32, hr2 as u32, res2
            );
            subst_log(&format!(
                "0x85 #{n} texture {width}x{height} samples={sample_count} placed hr={:#x} -> \
                 committed state={committed_state:#x} hr={:#x} res={res2:p} (pool VA unused)",
                hr as u32, hr2 as u32
            ));
            if create_log_enabled() {
                let caller = unsafe { crate::heapwrap::caller_desc() };
                dlog!(
                    "CREATE kind=committed n={n} heap={heap:p} heap_size={:#x} heap_flags={:#x} \
                     offset={heap_offset:#x} dim={dimension} width={width:#x} desc_size={width:#x} \
                     flags={pc_flags:#x} state={committed_state:#x} hr={:#x} placed_hr={:#x} \
                     cache={cache_tag} caller={caller}",
                    heap_words[0], heap_flags, hr2 as u32, hr as u32
                );
            }
            if hr2 < 0 && debug_layer_enabled() {
                // B4 DIAG-cold: the validation message names the exact invalid desc field.
                log_info_queue(real, &format!("0x85 (#{n}) committed texture"));
            }
            if hr2 >= 0 && !res2.is_null() {
                subst_log(&format!(
                    "res_va committed tex res={res2:p} gpu={:#x}",
                    unsafe { resource_gpu_va(res2) }
                ));
                if !from_cache {
                    release_com(heap);
                }
                pso_thread::note(133, S_OK, res2 as usize as u64);
                *out = res2;
                unsafe { crate::reswrap::wrap_out(out, crate::reswrap::KIND_RESOURCE) };
                return S_OK;
            }
        }

        if dimension != 1 && !slot85_msaa_committed() {
            let fmt = unsafe { *(desc as *const u32).add(8) };
            let flags = unsafe { *(desc as *const u32).add(12) };
            crate::devwrap::diag_line(&format!(
                "0x85 (#{n}) refused texture {width}x{height} dim={dimension} samples={sample_count} \
                 fmt={fmt:#x} flags={flags:#x} layout={old_layout:#x} -> honest failure (no committed \
                 fallback: would decouple pool VA)"
            ));
        }
        if !from_cache {
            release_com(heap);
        }
        pso_thread::note(133, if hr < 0 { hr } else { E_FAIL }, 0);
        return if hr < 0 { hr } else { E_FAIL };
    }

    // S5: the caller's Open ref must be dropped on the success path too (all
    // failure/fallback paths already did); the resource holds its own heap ref
    // and the cache holds its AddRef, so this cannot free a live heap.
    if !from_cache {
        release_com(heap);
    }
    pso_thread::note(133, S_OK, res as usize as u64);
    *out = res;
    unsafe { crate::reswrap::wrap_out(out, crate::reswrap::KIND_RESOURCE) };
    S_OK
}

#[cfg(test)]
mod slot85_tests {
    use super::*;

    #[test]
    fn the_device_table_matches_the_header_length_and_known_slots() {
        // P-0040: `python tools/table_map.py` parses the vendored d3d12_xs.h into exactly these
        // 83 slots. The test fails if somebody renames a slot without re-running the parser.
        assert_eq!(NAMES.len(), 83);
        assert_eq!(NAMES[0], "QueryInterface");
        assert_eq!(NAMES[14], "CreateDescriptorHeap");
        assert_eq!(NAMES[15], "GetDescriptorHandleIncrementSize");
        assert_eq!(NAMES[57], "DeserializeGraphicsPipelineStateX");
        assert_eq!(NAMES[82], "CreateCounterSetX");
        // both labels the older STATUS entries used are OUTSIDE the table: they cannot come from
        // the header, so the proxy must not claim them.
        assert!(NAMES.get(0x56).is_none(), "slot 0x56 is past the table");
        assert!(NAMES.get(0x85).is_none(), "slot 0x85 is past the table");
    }

    #[test]
    fn the_heap_cache_keeps_the_largest_heap_per_base() {
        // P-0039/P-0042: one heap per allocation base, a later (larger) open replaces the entry so a
        // placement past the old end still fits, and a smaller one never does. The table is pure, so
        // this test never touches a COM pointer (the refcount wrapper is separate on purpose).
        let a = 0x1000_0000usize;
        let b = 0x2000_0000usize;
        assert_eq!(heap_cache_store(a, 0x1111, 0x1000, false), CacheOp::Store);
        assert_eq!(heap_cache_get(a), Some((0x1111, 0x1000)));
        assert_eq!(heap_cache_store(a, 0x2222, 0x800, false), CacheOp::Keep);
        assert_eq!(heap_cache_get(a), Some((0x1111, 0x1000)), "a smaller heap must not replace it");
        assert_eq!(heap_cache_store(a, 0x3333, 0x4000, false), CacheOp::Replace(0x1111));
        assert_eq!(heap_cache_get(a), Some((0x3333, 0x4000)), "a larger heap must replace it");
        assert_eq!(heap_cache_store(b, 0x4444, 0x10, false), CacheOp::Store);
        assert_eq!(heap_cache_get(b), Some((0x4444, 0x10)));
        assert_eq!(heap_cache_get(0x9999), None);
        // a dry run must not mutate
        assert_eq!(heap_cache_store(b, 0x5555, 0x20, true), CacheOp::Replace(0x4444));
        assert_eq!(heap_cache_get(b), Some((0x4444, 0x10)));
    }

    #[test]
    fn xbox_desc_translates_to_pc_layout() {
        let mut src = [0u8; 64];
        src[0..4].copy_from_slice(&3u32.to_le_bytes());
        src[16..24].copy_from_slice(&3840u64.to_le_bytes());
        src[24..28].copy_from_slice(&2160u32.to_le_bytes());
        src[28..30].copy_from_slice(&1u16.to_le_bytes());
        src[30..32].copy_from_slice(&1u16.to_le_bytes());
        src[32..36].copy_from_slice(&65u32.to_le_bytes());
        src[36..40].copy_from_slice(&1u32.to_le_bytes());
        src[36 + 4..44].copy_from_slice(&0u32.to_le_bytes());
        src[44..48].copy_from_slice(&0x102u32.to_le_bytes());
        src[48..52].copy_from_slice(&0x300001u32.to_le_bytes());
        let pc = xbox_desc_to_pc(&src);
        assert_eq!(u32::from_le_bytes(pc[0..4].try_into().unwrap()), 3);
        assert_eq!(u64::from_le_bytes(pc[8..16].try_into().unwrap()), 0);
        assert_eq!(u64::from_le_bytes(pc[16..24].try_into().unwrap()), 3840);
        assert_eq!(u32::from_le_bytes(pc[24..28].try_into().unwrap()), 2160);
        assert_eq!(u32::from_le_bytes(pc[32..36].try_into().unwrap()), 65);
        assert_eq!(u32::from_le_bytes(pc[36..40].try_into().unwrap()), 1);
        assert_eq!(u32::from_le_bytes(pc[48..52].try_into().unwrap()), 0x1);
        assert_eq!(u32::from_le_bytes(pc[44..48].try_into().unwrap()), 0);
    }

    #[test]
    fn console_increments_are_the_documented_constants() {
        assert_eq!(console_increment(0), Some(32)); // CBV_SRV_UAV
        assert_eq!(console_increment(1), Some(16)); // SAMPLER
        assert_eq!(console_increment(2), Some(128)); // RTV
        assert_eq!(console_increment(3), Some(128)); // DSV
        assert_eq!(console_increment(4), None); // unknown -> honest 0, never a guess
    }

    #[test]
    fn create_state_is_always_common() {
        // P-0032: 0x3/0x6 came from the title for textures and PC rejected them.
        for s in [0xFFFF_FFFF, 0, 0x3, 0x4, 0x6, 0xFFFF_FFFE] {
            assert_eq!(translate_initial_state(s), 0);
        }
    }

    #[test]
    fn depth_uav_and_state_translations_are_targeted() {
        // C1 MEASURED: 3D flags 0x6 fails for every state; 0x2 succeeds at 0/0x10/0x400,
        // 0x4 succeeds at 0x8. C2 must drop UAV only on DS and legalize only DS state 0x8.
        assert_eq!(drop_uav_on_depth(0x6, false), 0x6);
        assert_eq!(drop_uav_on_depth(0x6, true), 0x2);
        assert_eq!(drop_uav_on_depth(0x4, true), 0x4);
        assert_eq!(drop_uav_on_depth(0x2, true), 0x2);
        assert_eq!(legal_ds_state(0x2, 0x8, false), 0x8);
        assert_eq!(legal_ds_state(0x2, 0x8, true), 0x10);
        assert_eq!(legal_ds_state(0x2, 0x10, true), 0x10);
        assert_eq!(legal_ds_state(0x4, 0x8, true), 0x8);
    }

    #[test]
    fn heap_fallback_is_textures_only() {
        // D4a: a buffer's contents live at the console VA, so only textures may move to a
        // committed resource; the gate itself stays opt-in.
        assert!(fallback_applies(true, 3));
        assert!(fallback_applies(true, 2));
        assert!(!fallback_applies(true, 1), "buffers must keep the honest failure");
        assert!(!fallback_applies(false, 3), "OFF keeps the early E_INVALIDARG");
    }

    #[test]
    fn region_state_accepts_reserved_only_when_gated() {
        // B3: MEASURED that the title places resources inside a reserved VA (state=0x2000).
        assert!(region_state_ok(MEM_COMMIT, false));
        assert!(!region_state_ok(MEM_RESERVE, false), "OFF keeps the old refusal");
        assert!(region_state_ok(MEM_RESERVE, true), "ON accepts the console model");
        assert!(!region_state_ok(0x1_0000, true), "MEM_FREE is never a placement target");
        assert!(!region_state_ok(0, true), "state 0 (no region) is never accepted");
    }

    #[test]
    fn reserve_commit_uses_one_64k_window() {
        // B4: D3D12 address heaps are 64 KiB aligned; commit only that window, never the pool.
        assert_eq!(commit_window(0x291c2bf0000), (0x291c2bf0000 & !0xffff, 0x10000));
        assert_eq!(commit_window(0x10001), (0x10000, 0x10000));
        assert_eq!(commit_window(0x1_0000), (0x1_0000, 0x10000));
    }

    #[test]
    fn alloc2_poison_is_the_high_dword_or_u64_max() {
        // B3: the title asserts `cmp dword [size+4], 0` (IMG+0xabfe1b).
        assert!(alloc2_poisoned(u64::MAX));
        assert!(alloc2_poisoned(0x1_0000_0000));
        assert!(alloc2_poisoned(0xffff_ffff_0000_1000));
        assert!(!alloc2_poisoned(0));
        assert!(!alloc2_poisoned(0x1000));
        assert!(!alloc2_poisoned(0xffff_ffff));
        assert!(!alloc2_poisoned(0x8000_0000));
    }

    #[test]
    fn offset_is_distance_from_allocation_base() {
        assert_eq!(heap_offset(0x1_0001_0000, 0x1_0000_0000), Some(0x1_0000));
        assert_eq!(heap_offset(0x1_0000_0000, 0x1_0000_0000), Some(0));
        assert_eq!(heap_offset(0xFFFF, 0x1_0000), None);
    }

    #[test]
    fn slot_and_offset_agree() {
        assert_eq!(SLOT_85 * 8, 0x428);

        assert_eq!(SLOT_COMPUTE_PSO, 0x3e);
        assert_eq!(SLOT_COMPUTE_PSO * 8, 0x1f0);
        assert_eq!(core::mem::size_of::<MemoryBasicInformation>(), 48);
    }

    #[test]
    fn console_flag_bits_are_dropped() {

        assert_eq!(translate_resource_flags(0x2_0004, 0), (0x4, 0x2_0000));
        assert_eq!(translate_resource_flags(0x1_0004, 0x421), (0x14, 0x1_0000));
    }

    #[test]
    fn cross_adapter_follows_the_heap() {

        assert_eq!(translate_resource_flags(0x2_0004, 0x421), (0x14, 0x2_0000));

        assert_eq!(translate_resource_flags(0x14, 0), (0x4, 0));
        assert_eq!(translate_resource_flags(0x10, 0x20), (0x10, 0));
    }

    #[test]
    fn compute_head_layout_matches_the_measurement() {

        assert_eq!(core::mem::size_of::<ComputeHead>(), 0x18);
        assert_eq!(core::mem::offset_of!(ComputeHead, root), 0x00);
        assert_eq!(core::mem::offset_of!(ComputeHead, code), 0x08);
        assert_eq!(core::mem::offset_of!(ComputeHead, size), 0x10);
        assert_eq!(core::mem::size_of::<ComputePsoPc>(), 0x38);
    }

    #[test]
    fn compute_desc_maps_the_head_and_rejects_a_short_one() {
        let code = 0x1234usize as *const u8;
        let head = ComputeHead { root: 0xABC0 as *mut c_void, code, size: 0x1410 };
        let pc = compute_pso_desc(head).expect("a complete head maps");
        assert_eq!(pc.root as usize, 0xABC0);
        assert_eq!(pc.code, code);
        assert_eq!(pc.code_size, 0x1410);
        assert!(pc.cached.is_null());
        assert_eq!(pc.node_mask, 1);

        assert!(compute_pso_desc(ComputeHead { root: null_mut(), ..head }).is_none());
        assert!(compute_pso_desc(ComputeHead { code: core::ptr::null(), ..head }).is_none());
        assert!(compute_pso_desc(ComputeHead { size: 0, ..head }).is_none());
    }

    #[test]
    fn opt_in_flags_accept_only_one() {
        assert!(flag_is_on(Some("1")));
        assert!(!flag_is_on(None));
        assert!(!flag_is_on(Some("")));
        assert!(!flag_is_on(Some("0")));
        assert!(!flag_is_on(Some("true")));
        assert!(!flag_is_on(Some(" 1 ")));
    }

    #[test]
    fn skip_sizes_parse_hex_and_decimal() {
        assert_eq!(parse_skip_sizes("0x9568"), vec![0x9568]);
        assert_eq!(parse_skip_sizes("0x9568, 0x1194"), vec![0x9568, 0x1194]);
        assert_eq!(parse_skip_sizes("38248"), vec![38248]);
        assert_eq!(parse_skip_sizes(" 0x10 , 32 "), vec![16, 32]);
        assert!(parse_skip_sizes("").is_empty());
        assert!(parse_skip_sizes("nonsense").is_empty());

        assert_eq!(parse_skip_sizes("0x1194,zzz,0x9568"), vec![0x1194, 0x9568]);
    }
}
