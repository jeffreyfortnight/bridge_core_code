// J2: ID3D12Resource / ID3D12Heap (memory) instrumentation. Gated RTC_DIAG_RES_WRAP, default OFF.
// Goal: see the title's direct resource/heap calls and name the first HRESULT failure before
// DEVLOST.
//
// The first design was a separate wrapper object handed to the title. MEASURED j2-reswrap-on1:
// the title hands the pointer straight back to the PC device (CreateUnorderedAccessView), the PC
// core read inline state / QI on the fake object and AV'd at IMG+0x1cf336c before the first tick.
// A fake pointer cannot cross the PC boundary. So the hook is installed on the real object's vtable
// pointer: identity and inline layout stay the PC core's, the title's console calls and the core's
// own virtual calls both land here, and the original vtable comes from a lock-free this->vtbl map.
//
// Console slots from gdkx d3d12_xs.h. PC ID3D12Resource 0..=14 is slot-identical to the console
// table (Map, Unmap, GetDesc, GetGPUVirtualAddress, Write, Read, GetHeapProperties); PC
// ID3D12Heap is slot-identical 0..=8. Console-only 15..=17 have no PC equivalent and are answered
// honestly here. Only HRESULT slots are classified as failures; GetDesc/Unmap/GetGPUVA are not.
#![allow(non_snake_case, unsafe_op_in_unsafe_fn)]

use core::ffi::c_void;
use std::sync::OnceLock;
use std::sync::atomic::{AtomicU32, AtomicU64, AtomicUsize, Ordering::{Acquire, Relaxed, Release}};

use crate::devwrap::{Guid, log, pc_ring_note, pc_ring_obj_slot};

const E_NOTIMPL: i32 = 0x8000_4001u32 as i32;
const E_POINTER: i32 = 0x8000_4003u32 as i32;
const E_FAIL: i32 = 0x8000_4005u32 as i32;

pub const KIND_RESOURCE: u32 = 4; // continues objwrap Kind 0..3 (List/Queue/Fence/Allocator)
pub const KIND_HEAP: u32 = 5;

const MAX_SLOTS: usize = 32;

pub fn enabled() -> bool {
    static F: OnceLock<bool> = OnceLock::new();
    *F.get_or_init(|| std::env::var("RTC_DIAG_RES_WRAP").map(|v| v.trim() == "1").unwrap_or(false))
}

// ---- this -> original vtable map: fixed table, linear probing, no deletes (process lifetime) ----
const MAP_N: usize = 1 << 14;

struct MapSlot {
    this: AtomicUsize,
    orig: AtomicUsize,
}

static MAP: [MapSlot; MAP_N] =
    [const { MapSlot { this: AtomicUsize::new(0), orig: AtomicUsize::new(0) } }; MAP_N];

fn map_start(this: usize) -> usize {
    ((this >> 4).wrapping_mul(0x9E37_79B9_7F4A_7C15) >> 50) as usize & (MAP_N - 1)
}

fn map_put(this: usize, orig: usize) {
    let mut i = map_start(this);
    for _ in 0..MAP_N {
        let s = &MAP[i];
        let cur = s.this.load(Relaxed);
        if cur == this {
            s.orig.store(orig, Release);
            return;
        }
        if cur == 0 && s.this.compare_exchange(0, this, Release, Relaxed).is_ok() {
            s.orig.store(orig, Release);
            return;
        }
        i = (i + 1) & (MAP_N - 1);
    }
}

fn map_get(this: usize) -> usize {
    let mut i = map_start(this);
    for _ in 0..MAP_N {
        let s = &MAP[i];
        let cur = s.this.load(Acquire);
        if cur == this {
            return s.orig.load(Acquire);
        }
        if cur == 0 {
            return 0;
        }
        i = (i + 1) & (MAP_N - 1);
    }
    0
}

/// Original vtable for a hooked object. A miss is a bug (the object was never wrapped or the map
/// entry is torn); the caller fails honestly instead of calling through a null table.
unsafe fn orig_of(this: *mut c_void) -> *const usize {
    let o = map_get(this as usize);
    if o == 0 {
        static ONCE: AtomicU32 = AtomicU32::new(0);
        if ONCE.swap(1, Relaxed) == 0 {
            log(&format!("RESWRAP no-orig this={this:p} -> map miss, calls fail honestly"));
        }
    }
    o as *const usize
}

// ---- J2 failure ring: (kind,slot,ret,a0..a3,t_ms), atomics only, dumped once at DEVLOST/wall ----
const FR_LEN: usize = 8192;
const FR_WORDS: usize = 7;

struct FailRing {
    w: [AtomicU64; FR_LEN * FR_WORDS],
    n: AtomicU64,
}

static FR: OnceLock<FailRing> = OnceLock::new();

fn fr() -> &'static FailRing {
    FR.get_or_init(|| FailRing {
        w: [const { AtomicU64::new(0) }; FR_LEN * FR_WORDS],
        n: AtomicU64::new(0),
    })
}

fn fr_note(kind: u32, slot: u32, ret: usize, a0: usize, a1: usize, a2: usize, a3: usize) {
    // J9h: log-only GetDevice (slot 7) acquisition on wrapped children — a title
    // that caches the REAL device here bypasses every wrapper ring afterwards.
    if slot == 7 {
        static GETDEV: std::sync::atomic::AtomicU32 = std::sync::atomic::AtomicU32::new(0);
        if GETDEV.fetch_add(1, Relaxed) < 64 {
            let iid = if a1 != 0 && crate::typed_common::readable_len(a1, 16) >= 16 {
                let d = |o: usize| unsafe { core::ptr::read_unaligned((a1 + o) as *const u32) };
                format!("{:08x}-{:04x}-{:04x}-{:08x}{:08x}", d(0), d(4) & 0xffff, d(6) & 0xffff, d(8), d(12))
            } else {
                "?".to_string()
            };
            crate::typed_common::trace_try(&format!(
                "GETDEV kind={kind} this={a0:#x} iid={iid} ret={ret:#x} t_ms={}",
                crate::typed_common::tick_ms()
            ));
        }
    }
    let r = fr();
    let i = r.n.fetch_add(1, Relaxed) as usize % FR_LEN;
    let b = i * FR_WORDS;
    r.w[b].store(((kind as u64) << 32) | slot as u64, Relaxed);
    r.w[b + 1].store(ret as u64, Relaxed);
    r.w[b + 2].store(a0 as u64, Relaxed);
    r.w[b + 3].store(a1 as u64, Relaxed);
    r.w[b + 4].store(a2 as u64, Relaxed);
    r.w[b + 5].store(a3 as u64, Relaxed);
    r.w[b + 6].store(crate::typed_common::tick_ms(), Relaxed);
}

pub fn fr_dump() -> String {
    let Some(r) = FR.get() else {
        return "RESFR empty (no resource/heap call recorded)".to_string();
    };
    let total = r.n.load(Relaxed) as usize;
    let start = total.saturating_sub(FR_LEN);
    let mut s = format!("RESFR count={total}");
    for k in start..total {
        let b = (k % FR_LEN) * FR_WORDS;
        let ks = r.w[b].load(Relaxed);
        s.push_str(&format!(
            "\n RESFR kind={} slot={:#x} ret={:#x} a={:#x},{:#x},{:#x},{:#x} t={}",
            ks >> 32,
            ks & 0xffff_ffff,
            r.w[b + 1].load(Relaxed),
            r.w[b + 2].load(Relaxed),
            r.w[b + 3].load(Relaxed),
            r.w[b + 4].load(Relaxed),
            r.w[b + 5].load(Relaxed),
            r.w[b + 6].load(Relaxed)
        ));
    }
    s
}

/// HRESULT-returning slots (console header): resource 8 Map, 12 Write, 13 Read, 14 GetHeapProps;
/// heap 10 GetProtectedResourceSession (PC ID3D12Heap1 only; console heap ends at 8).
fn is_hresult_slot(kind: u32, slot: u32) -> bool {
    match kind {
        KIND_RESOURCE => matches!(slot, 8 | 12 | 13 | 14),
        KIND_HEAP => slot == 10,
        _ => false,
    }
}

fn slot_name(kind: u32, slot: u32) -> &'static str {
    match (kind, slot) {
        (KIND_RESOURCE, 8) => "Map",
        (KIND_RESOURCE, 12) => "WriteToSubresource",
        (KIND_RESOURCE, 13) => "ReadFromSubresource",
        (KIND_RESOURCE, 14) => "GetHeapProperties",
        (KIND_HEAP, 10) => "GetProtectedResourceSession",
        _ => "?",
    }
}

fn fail_note(kind: u32, slot: u32, ret: usize, this: *mut c_void, a1: usize, a2: usize, a3: usize) {
    if is_hresult_slot(kind, slot) && (ret as u32) & 0x8000_0000 != 0 {
        log(&format!(
            "RESWRAP INVALID t_ms={} kind={kind} slot={slot:#x} ({}) hr={:#x} this={this:p} \
             a={a1:#x},{a2:#x},{a3:#x} caller={}",
            crate::typed_common::tick_ms(),
            slot_name(kind, slot),
            ret as u32,
            unsafe { crate::heapwrap::caller_desc() }
        ));
    }
}

unsafe extern "system" fn w_qi(this: *mut c_void, riid: *const Guid, out: *mut *mut c_void) -> i32 {
    if out.is_null() || riid.is_null() {
        return E_POINTER;
    }
    *out = core::ptr::null_mut();
    let orig = orig_of(this);
    if orig.is_null() {
        return E_FAIL;
    }
    let f: unsafe extern "system" fn(*mut c_void, *const Guid, *mut *mut c_void) -> i32 =
        core::mem::transmute(*orig.add(0));
    let hr = f(this, riid, out);
    let g = *riid;
    fr_note(kind_of(this), 0, hr as usize, this as usize, g.d1 as usize, g.d2 as usize, 0);
    hr
}

unsafe extern "system" fn w_addref(this: *mut c_void) -> u32 {
    let orig = orig_of(this);
    if orig.is_null() {
        return 0;
    }
    let f: unsafe extern "system" fn(*mut c_void) -> u32 = core::mem::transmute(*orig.add(1));
    f(this)
}

unsafe extern "system" fn w_release(this: *mut c_void) -> u32 {
    if this.is_null() {
        return 0;
    }
    let orig = orig_of(this);
    if orig.is_null() {
        return 0;
    }
    let f: unsafe extern "system" fn(*mut c_void) -> u32 = core::mem::transmute(*orig.add(2));
    f(this)
}

// Forward with the return captured; <=3 register args covers Map/Unmap/GetDesc/GetGPUVA/
// GetHeapProperties and every ID3D12Object/DeviceChild method (this + 3 fits rcx..r9).
macro_rules! fwd3 {
    ($name:ident, $slot:literal) => {
        unsafe extern "system" fn $name(
            this: *mut c_void,
            a1: usize,
            a2: usize,
            a3: usize,
        ) -> usize {
            let orig = orig_of(this);
            if orig.is_null() {
                return E_FAIL as usize;
            }
            pc_ring_note(pc_ring_obj_slot(kind_of(this), $slot), this as usize, a1, a2, a3);
            let f: unsafe extern "system" fn(*mut c_void, usize, usize, usize) -> usize =
                core::mem::transmute(*orig.add($slot));
            let ret = f(this, a1, a2, a3);
            fr_note(kind_of(this), $slot, ret, this as usize, a1, a2, a3);
            fail_note(kind_of(this), $slot, ret, this, a1, a2, a3);
            ret
        }
    };
}

fwd3!(f3, 3);
fwd3!(f4, 4);
fwd3!(f5, 5);
fwd3!(f6, 6);
fwd3!(f7, 7);
fwd3!(f8, 8);
fwd3!(f9, 9);
fwd3!(f10, 10);
fwd3!(f11, 11);
fwd3!(f14, 14);

/// Kind of a hooked object, for ring labelling. The vtable pointer tells resource from heap.
fn kind_of(this: *mut c_void) -> u32 {
    unsafe {
        if this.is_null() {
            return 0;
        }
        let vt = *(this as *const usize);
        if vt == table(KIND_HEAP) as usize { KIND_HEAP } else { KIND_RESOURCE }
    }
}

// Slots 12/13 take two stack args; a 3-arg forward would corrupt the call, so they are explicit.
unsafe extern "system" fn w_write_to_subresource(
    this: *mut c_void,
    subresource: u32,
    dst_box: *const c_void,
    src_data: *const c_void,
    src_row_pitch: u32,
    src_depth_pitch: u32,
) -> i32 {
    let orig = orig_of(this);
    if orig.is_null() {
        return E_FAIL;
    }
    pc_ring_note(
        pc_ring_obj_slot(KIND_RESOURCE, 12),
        this as usize,
        subresource as usize,
        dst_box as usize,
        src_data as usize,
    );
    let f: unsafe extern "system" fn(*mut c_void, u32, *const c_void, *const c_void, u32, u32) -> i32 =
        core::mem::transmute(*orig.add(12));
    let hr = f(this, subresource, dst_box, src_data, src_row_pitch, src_depth_pitch);
    fr_note(KIND_RESOURCE, 12, hr as usize, this as usize, subresource as usize, src_row_pitch as usize, src_depth_pitch as usize);
    if hr < 0 {
        log(&format!(
            "RESWRAP INVALID t_ms={} kind={KIND_RESOURCE} slot=0xc (WriteToSubresource) hr={:#x} this={this:p} \
             sub={subresource} box={dst_box:p} src={src_data:p} row={src_row_pitch} depth={src_depth_pitch} caller={}",
            crate::typed_common::tick_ms(),
            hr as u32,
            unsafe { crate::heapwrap::caller_desc() }
        ));
    }
    hr
}

unsafe extern "system" fn w_read_from_subresource(
    this: *mut c_void,
    dst_data: *mut c_void,
    dst_row_pitch: u32,
    dst_depth_pitch: u32,
    src_subresource: u32,
    src_box: *const c_void,
) -> i32 {
    let orig = orig_of(this);
    if orig.is_null() {
        return E_FAIL;
    }
    pc_ring_note(
        pc_ring_obj_slot(KIND_RESOURCE, 13),
        this as usize,
        dst_data as usize,
        dst_row_pitch as usize,
        dst_depth_pitch as usize,
    );
    let f: unsafe extern "system" fn(*mut c_void, *mut c_void, u32, u32, u32, *const c_void) -> i32 =
        core::mem::transmute(*orig.add(13));
    let hr = f(this, dst_data, dst_row_pitch, dst_depth_pitch, src_subresource, src_box);
    fr_note(KIND_RESOURCE, 13, hr as usize, this as usize, dst_data as usize, dst_row_pitch as usize, src_subresource as usize);
    if hr < 0 {
        log(&format!(
            "RESWRAP INVALID t_ms={} kind={KIND_RESOURCE} slot=0xd (ReadFromSubresource) hr={:#x} this={this:p} \
             dst={dst_data:p} row={dst_row_pitch} depth={dst_depth_pitch} sub={src_subresource} box={src_box:p} caller={}",
            crate::typed_common::tick_ms(),
            hr as u32,
            unsafe { crate::heapwrap::caller_desc() }
        ));
    }
    hr
}

/// Console-only slot 0xf `GetPlacementDescX` returns D3D12_RESOURCE_DESC (48 bytes) through the
/// hidden return pointer (rcx), with `this` in rdx. The PC GetDesc writes the same struct layout,
/// so forward to PC slot 10 with the caller's buffer.
unsafe extern "system" fn w_placement_desc(sret: *mut u8, this: *mut c_void) {
    let orig = orig_of(this);
    if orig.is_null() {
        return;
    }
    pc_ring_note(pc_ring_obj_slot(KIND_RESOURCE, 15), this as usize, sret as usize, 0, 0);
    let f: unsafe extern "system" fn(*mut c_void, *mut u8) = core::mem::transmute(*orig.add(10));
    f(this, sret);
    fr_note(KIND_RESOURCE, 15, 0, this as usize, sret as usize, 0, 0);
}

/// Console-only 0x10 `GetValidationFlagsX`: a verifier hint, no PC equivalent -> NONE.
unsafe extern "system" fn w_validation_flags(this: *mut c_void) -> u32 {
    pc_ring_note(pc_ring_obj_slot(KIND_RESOURCE, 16), this as usize, 0, 0, 0);
    0
}

/// Console-only 0x11 `SetValidationFlagsX`: the flags only steer console validation -> no-op.
unsafe extern "system" fn w_set_validation_flags(this: *mut c_void, flags: u32) {
    pc_ring_note(pc_ring_obj_slot(KIND_RESOURCE, 17), this as usize, flags as usize, 0, 0);
    fr_note(KIND_RESOURCE, 17, 0, this as usize, flags as usize, 0, 0);
}

unsafe extern "system" fn w_high(this: *mut c_void, a1: usize, a2: usize, a3: usize) -> usize {
    pc_ring_note(pc_ring_obj_slot(kind_of(this), 0xff), this as usize, a1, a2, a3);
    log(&format!(
        "RESWRAP high kind={} this={this:p} -> E_NOTIMPL (no console slot here)",
        kind_of(this)
    ));
    E_NOTIMPL as usize
}

fn table(kind: u32) -> *const usize {
    static VR: OnceLock<[usize; MAX_SLOTS]> = OnceLock::new();
    static VH: OnceLock<[usize; MAX_SLOTS]> = OnceLock::new();
    let build = || {
        let mut a = [w_high as usize; MAX_SLOTS];
        a[0] = w_qi as usize;
        a[1] = w_addref as usize;
        a[2] = w_release as usize;
        a[3] = f3 as usize;
        a[4] = f4 as usize;
        a[5] = f5 as usize;
        a[6] = f6 as usize;
        a[7] = f7 as usize;
        a[8] = f8 as usize;
        a[9] = f9 as usize;
        a[10] = f10 as usize;
        if kind == KIND_RESOURCE {
            a[11] = f11 as usize;
            a[12] = w_write_to_subresource as usize;
            a[13] = w_read_from_subresource as usize;
            a[14] = f14 as usize;
            a[15] = w_placement_desc as usize;
            a[16] = w_validation_flags as usize;
            a[17] = w_set_validation_flags as usize;
        }
        a
    };
    if kind == KIND_RESOURCE {
        VR.get_or_init(build).as_ptr()
    } else {
        VH.get_or_init(build).as_ptr()
    }
}

/// Patch the real object's vtable in place. Idempotent; the object keeps its identity and inline
/// state, so the PC core never sees a fake pointer.
pub unsafe fn wrap(real: *mut c_void, kind: u32) {
    if real.is_null() {
        return;
    }
    let vt = table(kind);
    let cur = *(real as *const usize);
    if cur == vt as usize {
        return;
    }
    map_put(real as usize, cur);
    log(&format!(
        "RESWRAP hook kind={kind} this={real:p} vtbl={cur:#x} orig={:#x}",
        map_get(real as usize)
    ));
    *(real as *mut usize) = vt as usize;
}

/// Hook an out-parameter at the moment it is handed to the title. No-op when the gate is OFF.
pub unsafe fn wrap_out(out: *mut *mut c_void, kind: u32) {
    if !enabled() || out.is_null() {
        return;
    }
    let p = *out;
    if p.is_null() {
        return;
    }
    wrap(p, kind);
}

#[cfg(test)]
mod tests {
    use super::*;

    static FAKE_QI_CALLS: AtomicUsize = AtomicUsize::new(0);

    unsafe extern "system" fn fake_qi(
        this: *mut c_void,
        _riid: *const Guid,
        out: *mut *mut c_void,
    ) -> i32 {
        FAKE_QI_CALLS.fetch_add(1, Relaxed);
        *out = this;
        0
    }

    unsafe extern "system" fn fake_desc(
        _this: *mut c_void,
        out: *mut u32,
        _a2: usize,
        _a3: usize,
    ) -> usize {
        *out = 0x5A5A;
        0
    }

    fn fake_vt() -> &'static [usize; MAX_SLOTS] {
        static VT: OnceLock<[usize; MAX_SLOTS]> = OnceLock::new();
        VT.get_or_init(|| {
            let mut a = [0usize; MAX_SLOTS];
            a[0] = fake_qi as usize;
            a[10] = fake_desc as usize;
            a
        })
    }

    #[repr(C)]
    struct FakeObj {
        vtbl: *const usize,
    }

    #[test]
    fn hook_forwards_and_keeps_object_identity() {
        let mut obj = FakeObj { vtbl: fake_vt().as_ptr() };
        let this = &mut obj as *mut FakeObj as *mut c_void;
        unsafe { wrap(this, KIND_RESOURCE) };
        assert_eq!(obj.vtbl, table(KIND_RESOURCE), "vtable must be patched in place");
        let before = FAKE_QI_CALLS.load(Relaxed);

        let qi: unsafe extern "system" fn(*mut c_void, *const Guid, *mut *mut c_void) -> i32 =
            unsafe { core::mem::transmute(*table(KIND_RESOURCE).add(0)) };
        let iid = Guid { d1: 1, d2: 2, d3: 3, d4: [4; 8] };
        let mut out: *mut c_void = core::ptr::null_mut();
        assert_eq!(unsafe { qi(this, &iid, &mut out) }, 0);
        assert_eq!(out, this, "QI must return the real object, not a proxy");
        assert_eq!(FAKE_QI_CALLS.load(Relaxed), before + 1);

        let desc: unsafe extern "system" fn(*mut c_void, *mut u32) -> usize =
            unsafe { core::mem::transmute(*table(KIND_RESOURCE).add(10)) };
        let mut v = 0u32;
        unsafe { desc(this, &mut v) };
        assert_eq!(v, 0x5A5A, "slot 10 must reach the original vtable");

        let vt = obj.vtbl;
        unsafe { wrap(this, KIND_RESOURCE) };
        assert_eq!(obj.vtbl, vt, "wrapping twice must be a no-op");
    }

    #[test]
    fn hresult_slot_classification_matches_the_console_header() {
        assert!(is_hresult_slot(KIND_RESOURCE, 8)); // Map
        assert!(is_hresult_slot(KIND_RESOURCE, 12)); // WriteToSubresource
        assert!(is_hresult_slot(KIND_RESOURCE, 13)); // ReadFromSubresource
        assert!(is_hresult_slot(KIND_RESOURCE, 14)); // GetHeapProperties
        assert!(!is_hresult_slot(KIND_RESOURCE, 10)); // GetDesc: void
        assert!(!is_hresult_slot(KIND_RESOURCE, 11)); // GetGPUVirtualAddress: u64
        assert!(!is_hresult_slot(KIND_HEAP, 8)); // GetDesc: void
        assert!(is_hresult_slot(KIND_HEAP, 10)); // GetProtectedResourceSession
    }
}
