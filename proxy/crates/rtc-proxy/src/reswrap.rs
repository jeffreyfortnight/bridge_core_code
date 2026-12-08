// J2: ID3D12Resource / ID3D12Heap (memory) wrapper. Gated RTC_DIAG_RES_WRAP, default OFF.
// Goal: see the title's direct resource/heap calls and name the first HRESULT failure before
// DEVLOST. Console slots from gdkx d3d12_xs.h; PC ID3D12Resource 0..=14 is slot-identical to the
// console table (Map, Unmap, GetDesc, GetGPUVirtualAddress, Write, Read, GetHeapProperties), so
// every forward keeps the same slot. Console-only 15..=17 have no PC equivalent and are answered
// honestly here. Only HRESULT slots are classified as failures; GetDesc/Unmap/GetGPUVA are not.
#![allow(non_snake_case, unsafe_op_in_unsafe_fn)]

use core::ffi::c_void;
use core::ptr::null_mut;
use std::sync::OnceLock;
use std::sync::atomic::{AtomicU32, AtomicU64, Ordering::Relaxed};

use crate::devwrap::{Guid, log, pc_ring_note, pc_ring_obj_slot, readable};

const S_OK: i32 = 0;
const E_NOTIMPL: i32 = 0x8000_4001u32 as i32;
const E_NOINTERFACE: i32 = 0x8000_4002u32 as i32;
const E_POINTER: i32 = 0x8000_4003u32 as i32;

pub const KIND_RESOURCE: u32 = 4; // continues objwrap Kind 0..3 (List/Queue/Fence/Allocator)
pub const KIND_HEAP: u32 = 5;

const RES_MAGIC: u64 = 0x5254_5245_5357_0001;
const HEAP_MAGIC: u64 = 0x5254_4850_5752_0001;
const CANARY: u64 = 0xC0FF_EE00_1234_5678;

const IID_GRAPHICS_UNKNOWN: Guid =
    Guid { d1: 0xacee_ea63, d2: 0xe0a9, d3: 0x4a1c, d4: [0xbb, 0xec, 0x71, 0xb2, 0xf4, 0x85, 0xf7, 0x58] };
const IID_UNKNOWN: Guid = Guid { d1: 0, d2: 0, d3: 0, d4: [0xC0, 0, 0, 0, 0, 0, 0, 0x46] };
const IID_PC_RESOURCE: Guid =
    Guid { d1: 0x6964_42be, d2: 0xa72e, d3: 0x4059, d4: [0xbc, 0x79, 0x5b, 0x5c, 0x98, 0x04, 0x0f, 0xad] };
const IID_PC_HEAP: Guid =
    Guid { d1: 0x6b3b_2502, d2: 0x6e51, d3: 0x45b3, d4: [0x90, 0xee, 0x98, 0x84, 0x26, 0x5e, 0x8d, 0xf3] };
const IID_D3D12_OBJECT: Guid =
    Guid { d1: 0xc4fe_c28f, d2: 0x7966, d3: 0x4e95, d4: [0x9f, 0x94, 0xf4, 0x31, 0xcb, 0x56, 0xc3, 0xb8] };
const IID_D3D12_DEVICE_CHILD: Guid =
    Guid { d1: 0x905d_b94b, d2: 0xa00c, d3: 0x4140, d4: [0x9d, 0xf5, 0x2b, 0x64, 0xca, 0x9e, 0xa3, 0x57] };
const IID_D3D12_PAGEABLE: Guid =
    Guid { d1: 0x63ee_58fb, d2: 0x1268, d3: 0x4835, d4: [0x86, 0xda, 0xf0, 0x08, 0xce, 0x62, 0xf0, 0xd6] };

const MAX_SLOTS: usize = 32;

#[repr(C)]
struct ResWrap {
    vtbl: *const usize,
    real: *mut c_void,
    refs: AtomicU32,
    freed: AtomicU32,
    magic: u64,
    kind: u32,
    _pad: u32,
    canary: u64, // detects a write into the wrapper (inline-state overflow)
}

pub fn enabled() -> bool {
    static F: OnceLock<bool> = OnceLock::new();
    *F.get_or_init(|| std::env::var("RTC_DIAG_RES_WRAP").map(|v| v.trim() == "1").unwrap_or(false))
}

/// True only for a pointer that is one of our wrappers: magic AND the per-kind table pointer,
/// so a random real object cannot be mistaken for a wrapper (heapwrap relies on magic alone).
unsafe fn as_wrap<'a>(p: *mut c_void) -> Option<&'a ResWrap> {
    if p.is_null() || !readable(p as usize, core::mem::size_of::<ResWrap>()) {
        return None;
    }
    let w = &*(p as *const ResWrap);
    if (w.magic == RES_MAGIC && w.vtbl == table(KIND_RESOURCE))
        || (w.magic == HEAP_MAGIC && w.vtbl == table(KIND_HEAP))
    {
        Some(w)
    } else {
        None
    }
}

pub unsafe fn unwrap(p: *mut c_void) -> *mut c_void {
    as_wrap(p).map(|w| w.real).unwrap_or(p)
}

fn check_canary(w: &ResWrap, this: *mut c_void) {
    if w.canary != CANARY {
        static ONCE: AtomicU32 = AtomicU32::new(0);
        if ONCE.swap(1, Relaxed) == 0 {
            log(&format!(
                "RESWRAP CANARY BROKEN kind={} this={this:p} -> title wrote into the wrapper \
                 (inline-state overflow: the object needs the console layout)",
                w.kind
            ));
        }
    }
}

// ---- J2 failure ring: (kind,slot,ret,a0..a3,t_ms), atomics only, dumped once at DEVLOST/wall ----
const FR_LEN: usize = 256;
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
/// heap 10 GetProtectedResourceSession. QI is answered by `w_qi` itself.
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
            "RESWRAP INVALID kind={kind} slot={slot:#x} ({}) hr={:#x} this={this:p} \
             a={a1:#x},{a2:#x},{a3:#x} caller={}",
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
    *out = null_mut();
    let w = &*(this as *const ResWrap);
    let g = *riid;
    let base = g == IID_UNKNOWN
        || g == IID_GRAPHICS_UNKNOWN
        || g == IID_D3D12_OBJECT
        || g == IID_D3D12_DEVICE_CHILD
        || g == IID_D3D12_PAGEABLE;
    let own = (w.kind == KIND_RESOURCE && g == IID_PC_RESOURCE)
        || (w.kind == KIND_HEAP && g == IID_PC_HEAP);
    fr_note(w.kind, 0, S_OK as usize, this as usize, g.d1 as usize, g.d2 as usize, 0);
    if base || own {
        w.refs.fetch_add(1, Relaxed);
        *out = this;
        return S_OK;
    }
    // J2: never hand the real PC pointer out here, or V-DIRECT would remain unmeasured.
    log(&format!(
        "RESWRAP QI kind={} iid={:08x}-{:04x} -> E_NOINTERFACE (no real leak)",
        w.kind, g.d1, g.d2
    ));
    E_NOINTERFACE
}

unsafe extern "system" fn w_addref(this: *mut c_void) -> u32 {
    (&*(this as *const ResWrap)).refs.fetch_add(1, Relaxed) + 1
}

unsafe extern "system" fn w_release(this: *mut c_void) -> u32 {
    if this.is_null() {
        return 0;
    }
    let w = &*(this as *const ResWrap);
    let prev = w.refs.fetch_sub(1, Relaxed);
    if prev == 0 {
        w.refs.store(0, Relaxed);
        return 0;
    }
    let left = prev - 1;
    if left == 0 && w.freed.swap(1, Relaxed) == 0 {
        let vt = *(w.real as *const *const usize);
        let rel: unsafe extern "system" fn(*mut c_void) -> u32 = core::mem::transmute(*vt.add(2));
        rel(w.real);
    }
    left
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
            let w = &*(this as *const ResWrap);
            check_canary(w, this);
            pc_ring_note(pc_ring_obj_slot(w.kind, $slot), this as usize, a1, a2, a3);
            let vt = *(w.real as *const *const usize);
            let f: unsafe extern "system" fn(*mut c_void, usize, usize, usize) -> usize =
                core::mem::transmute(*vt.add($slot));
            let ret = f(w.real, a1, a2, a3);
            fr_note(w.kind, $slot, ret, this as usize, a1, a2, a3);
            fail_note(w.kind, $slot, ret, this, a1, a2, a3);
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

// Slots 12/13 take two stack args; a 3-arg forward would corrupt the call, so they are explicit.
unsafe extern "system" fn w_write_to_subresource(
    this: *mut c_void,
    subresource: u32,
    dst_box: *const c_void,
    src_data: *const c_void,
    src_row_pitch: u32,
    src_depth_pitch: u32,
) -> i32 {
    let w = &*(this as *const ResWrap);
    check_canary(w, this);
    pc_ring_note(
        pc_ring_obj_slot(w.kind, 12),
        this as usize,
        subresource as usize,
        dst_box as usize,
        src_data as usize,
    );
    let vt = *(w.real as *const *const usize);
    let f: unsafe extern "system" fn(*mut c_void, u32, *const c_void, *const c_void, u32, u32) -> i32 =
        core::mem::transmute(*vt.add(12));
    let hr = f(w.real, subresource, dst_box, src_data, src_row_pitch, src_depth_pitch);
    fr_note(w.kind, 12, hr as usize, this as usize, subresource as usize, src_row_pitch as usize, src_depth_pitch as usize);
    if hr < 0 {
        log(&format!(
            "RESWRAP INVALID kind={} slot=0xc (WriteToSubresource) hr={:#x} this={this:p} \
             sub={subresource} box={dst_box:p} src={src_data:p} row={src_row_pitch} depth={src_depth_pitch} caller={}",
            w.kind,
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
    let w = &*(this as *const ResWrap);
    check_canary(w, this);
    pc_ring_note(
        pc_ring_obj_slot(w.kind, 13),
        this as usize,
        dst_data as usize,
        dst_row_pitch as usize,
        dst_depth_pitch as usize,
    );
    let vt = *(w.real as *const *const usize);
    let f: unsafe extern "system" fn(*mut c_void, *mut c_void, u32, u32, u32, *const c_void) -> i32 =
        core::mem::transmute(*vt.add(13));
    let hr = f(w.real, dst_data, dst_row_pitch, dst_depth_pitch, src_subresource, src_box);
    fr_note(w.kind, 13, hr as usize, this as usize, dst_data as usize, dst_row_pitch as usize, src_subresource as usize);
    if hr < 0 {
        log(&format!(
            "RESWRAP INVALID kind={} slot=0xd (ReadFromSubresource) hr={:#x} this={this:p} \
             dst={dst_data:p} row={dst_row_pitch} depth={dst_depth_pitch} sub={src_subresource} box={src_box:p} caller={}",
            w.kind,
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
    let w = &*(this as *const ResWrap);
    check_canary(w, this);
    pc_ring_note(pc_ring_obj_slot(w.kind, 15), this as usize, sret as usize, 0, 0);
    let vt = *(w.real as *const *const usize);
    let f: unsafe extern "system" fn(*mut c_void, *mut u8) = core::mem::transmute(*vt.add(10));
    f(w.real, sret);
    fr_note(w.kind, 15, 0, this as usize, sret as usize, 0, 0);
}

/// Console-only 0x10 `GetValidationFlagsX`: a verifier hint, no PC equivalent -> NONE.
unsafe extern "system" fn w_validation_flags(this: *mut c_void) -> u32 {
    let w = &*(this as *const ResWrap);
    check_canary(w, this);
    pc_ring_note(pc_ring_obj_slot(w.kind, 16), this as usize, 0, 0, 0);
    0
}

/// Console-only 0x11 `SetValidationFlagsX`: the flags only steer console validation -> no-op.
unsafe extern "system" fn w_set_validation_flags(this: *mut c_void, flags: u32) {
    let w = &*(this as *const ResWrap);
    check_canary(w, this);
    pc_ring_note(pc_ring_obj_slot(w.kind, 17), this as usize, flags as usize, 0, 0);
    fr_note(w.kind, 17, 0, this as usize, flags as usize, 0, 0);
}

unsafe extern "system" fn w_high(this: *mut c_void, a1: usize, a2: usize, a3: usize) -> usize {
    let w = &*(this as *const ResWrap);
    pc_ring_note(pc_ring_obj_slot(w.kind, 0xff), this as usize, a1, a2, a3);
    log(&format!(
        "RESWRAP high kind={} this={this:p} -> E_NOTIMPL (no console slot here)",
        w.kind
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

pub unsafe fn wrap(real: *mut c_void, kind: u32) -> *mut c_void {
    if real.is_null() {
        return real;
    }
    let magic = if kind == KIND_RESOURCE { RES_MAGIC } else { HEAP_MAGIC };
    let w = Box::into_raw(Box::new(ResWrap {
        vtbl: table(kind),
        real,
        refs: AtomicU32::new(1),
        freed: AtomicU32::new(0),
        magic,
        kind,
        _pad: 0,
        canary: CANARY,
    }));
    log(&format!("RESWRAP wrap kind={kind} wrap={w:p} real={real:p}"));
    crate::vt_audit::register(
        w as usize,
        real as usize,
        if kind == KIND_RESOURCE { "RESOURCE" } else { "HEAP" },
    );
    w as *mut c_void
}

/// Wrap an out-parameter at the moment it is handed to the title. No-op when the gate is OFF.
pub unsafe fn wrap_out(out: *mut *mut c_void, kind: u32) {
    if !enabled() || out.is_null() {
        return;
    }
    let p = *out;
    if p.is_null() || as_wrap(p).is_some() {
        return;
    }
    *out = wrap(p, kind);
}

#[cfg(test)]
mod tests {
    use super::*;

    fn fake(kind: u32) -> ResWrap {
        ResWrap {
            vtbl: null_mut(),
            real: 0x1234 as *mut c_void,
            refs: AtomicU32::new(1),
            freed: AtomicU32::new(0),
            magic: if kind == KIND_RESOURCE { RES_MAGIC } else { HEAP_MAGIC },
            kind,
            _pad: 0,
            canary: CANARY,
        }
    }

    #[test]
    fn qi_never_leaks_real() {
        let mut w = fake(KIND_RESOURCE);
        let this = &mut w as *mut ResWrap as *mut c_void;
        let mut out: *mut c_void = null_mut();
        let unknown = Guid { d1: 1, d2: 2, d3: 3, d4: [4; 8] };
        assert_eq!(unsafe { w_qi(this, &unknown, &mut out) }, E_NOINTERFACE);
        assert!(out.is_null(), "an unknown IID must not expose the real resource");
        assert_eq!(unsafe { w_qi(this, &IID_PC_RESOURCE, &mut out) }, S_OK);
        assert_eq!(out, this);
        assert_eq!(unsafe { w_qi(this, &IID_GRAPHICS_UNKNOWN, &mut out) }, S_OK);
        assert_eq!(unsafe { w_qi(this, &IID_PC_HEAP, &mut out) }, E_NOINTERFACE);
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
