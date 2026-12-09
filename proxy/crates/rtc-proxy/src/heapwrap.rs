
#![allow(non_snake_case, dead_code, unsafe_op_in_unsafe_fn)]

use core::ffi::c_void;
use core::ptr::null_mut;
use std::sync::OnceLock;
use std::sync::atomic::{AtomicU32, Ordering::Relaxed};
use crate::devwrap::{Guid, log};

const S_OK: i32 = 0;
const E_NOTIMPL: i32 = 0x8000_4001u32 as i32;
const E_NOINTERFACE: i32 = 0x8000_4002u32 as i32;
const E_POINTER: i32 = 0x8000_4003u32 as i32;

const IID_UNKNOWN: Guid = Guid { d1: 0, d2: 0, d3: 0, d4: [0xC0, 0, 0, 0, 0, 0, 0, 0x46] };

const IID_DESC_HEAP: Guid = Guid {
    d1: 0x8efb_471d,
    d2: 0x616c,
    d3: 0x4f49,
    d4: [0x90, 0xf7, 0x12, 0x7b, 0xb7, 0x63, 0xfa, 0x51],
};

const IID_D3D12_OBJECT: Guid = Guid {
    d1: 0xc4fe_c28f,
    d2: 0x7966,
    d3: 0x4e95,
    d4: [0x9f, 0x94, 0xf4, 0x31, 0xcb, 0x56, 0xc3, 0xb8],
};

const IID_D3D12_DEVICE_CHILD: Guid = Guid {
    d1: 0x905d_b94b,
    d2: 0xa00c,
    d3: 0x4140,
    d4: [0x9d, 0xf5, 0x2b, 0x64, 0xca, 0x9e, 0xa3, 0x57],
};

const IID_D3D12_PAGEABLE: Guid = Guid {
    d1: 0x63ee_58fb,
    d2: 0x1268,
    d3: 0x4835,
    d4: [0x86, 0xda, 0xf0, 0x08, 0xce, 0x62, 0xf0, 0xd6],
};

#[repr(C)]
struct HeapWrap {
    vtbl: *const usize,
    real: *mut c_void,
    refs: AtomicU32,

    freed: AtomicU32,

    magic: u64,

    /// P-0036: the address the TITLE must use as the heap base. The experiment that set it to
    /// the console placement memory is gone (H1 REFUTED), so this is the real PC heap's CPU
    /// handle, i.e. the P-0028 behaviour; the field stays because the sanity log reports it.
    start: usize,

    /// Console `D3D12_DESCRIPTOR_HEAP_DESC` {Type, NumDescriptors, Flags, NodeMask}.
    desc: [u32; 4],
}

const HEAP_MAGIC: u64 = 0x5254_4845_4150_5753;

pub unsafe fn unwrap(p: *mut c_void) -> *mut c_void {
    if p.is_null() || !crate::devwrap::readable(p as usize, core::mem::size_of::<HeapWrap>()) {
        return p;
    }
    let w = &*(p as *const HeapWrap);
    if w.magic == HEAP_MAGIC { w.real } else { p }
}

fn fmt_guid(g: &Guid) -> String {
    format!(
        "{{{:08x}-{:04x}-{:04x}-{:02x}{:02x}-{:02x}{:02x}{:02x}{:02x}{:02x}{:02x}}}",
        g.d1, g.d2, g.d3, g.d4[0], g.d4[1], g.d4[2], g.d4[3], g.d4[4], g.d4[5], g.d4[6], g.d4[7]
    )
}

unsafe extern "system" fn heap_query_interface(
    this: *mut c_void,
    riid: *const Guid,
    out: *mut *mut c_void,
) -> i32 {
    if out.is_null() || riid.is_null() {
        return E_POINTER;
    }
    *out = null_mut();
    let g = unsafe { *riid };
    if g == IID_UNKNOWN
        || g == IID_DESC_HEAP
        || g == IID_D3D12_OBJECT
        || g == IID_D3D12_DEVICE_CHILD
        || g == IID_D3D12_PAGEABLE
    {
        unsafe { heap_add_ref(this) };
        *out = this;
        log(&format!("HEAP QueryInterface iid={} -> wrapper", fmt_guid(&g)));
        return S_OK;
    }

    log(&format!(
        "HEAP QueryInterface iid={} -> E_NOINTERFACE (honest)",
        fmt_guid(&g)
    ));
    E_NOINTERFACE
}

unsafe extern "system" fn heap_add_ref(this: *mut c_void) -> u32 {
    let w = unsafe { &*(this as *const HeapWrap) };
    w.refs.fetch_add(1, Relaxed) + 1
}

unsafe extern "system" fn heap_release(this: *mut c_void) -> u32 {
    if this.is_null() {
        return 0;
    }
    let w = unsafe { &*(this as *const HeapWrap) };
    let prev = w.refs.fetch_sub(1, Relaxed);
    if prev == 0 {

        w.refs.store(0, Relaxed);
        return 0;
    }
    let left = prev - 1;
    if left == 0 && w.freed.swap(1, Relaxed) == 0 {
        let vt = unsafe { *(w.real as *const *const usize) };
        let rel: unsafe extern "system" fn(*mut c_void) -> u32 = unsafe { core::mem::transmute(*vt.add(2)) };
        unsafe { rel(w.real) };
        // S10 gated free (default OFF): see devwrap::obj_free_enabled.
        if crate::devwrap::obj_free_enabled() {
            unsafe { drop(Box::from_raw(this as *mut HeapWrap)) };
        }
    }
    left
}

macro_rules! fwd {
    ($name:ident, $slot:literal) => {
        #[unsafe(naked)]
        unsafe extern "system" fn $name() {
            core::arch::naked_asm!(
                "mov rcx, [rcx + 8]",
                "mov rax, [rcx]",
                "jmp qword ptr [rax + {off}]",
                off = const $slot * 8,
            );
        }
    };
}

fwd!(fwd_get_private_data, 3);
fwd!(fwd_set_private_data, 4);
fwd!(fwd_set_private_data_interface, 5);
fwd!(fwd_set_name, 6);
fwd!(fwd_get_device, 7);

/// Console `GetDesc(pHeap, pDesc)` writes 16 bytes through the out-param. P-0035 MEASURED that
/// the title never calls it on this path (0 hits), but the contract still has to be honest: write
/// the desc we were created with instead of leaving the caller's buffer untouched.
unsafe extern "system" fn heap_get_desc(a0: usize, a1: usize, _a2: usize, _a3: usize) {
    let (this, out) = (a0, a1);
    if out >= 0x10000 && crate::devwrap::writable(out, 16) {
        let w = &*(this as *const HeapWrap);
        let d = w.desc;
        unsafe { core::ptr::write_unaligned(out as *mut u32, d[0]) };
        unsafe { core::ptr::write_unaligned((out as *mut u32).add(1), d[1]) };
        unsafe { core::ptr::write_unaligned((out as *mut u32).add(2), d[2]) };
        unsafe { core::ptr::write_unaligned((out as *mut u32).add(3), d[3]) };
        log(&format!(
            "DESCHEAP GetDesc this={this:#x} out={out:#x} wrote=[{},{},{},{:#x}]",
            d[0], d[1], d[2], d[3]
        ));
    }
}

#[link(name = "kernel32")]
unsafe extern "system" {
    fn GetModuleHandleExW(flags: u32, addr: *const c_void, out: *mut *mut c_void) -> i32;
    fn GetModuleFileNameW(m: *mut c_void, out: *mut u16, len: u32) -> u32;
}
#[link(name = "ntdll")]
unsafe extern "system" {
    fn RtlCaptureStackBackTrace(skip: u32, count: u32, frames: *mut *mut c_void, hash: *mut u32) -> u16;
}

const FROM_ADDR_NOREF: u32 = 0x6;
const HEAP_VT_SLOP: usize = 0x10_0000; // our DLL is < 1 MB; frames inside are skipped

unsafe fn own_module_base() -> usize {
    let mut m: *mut c_void = null_mut();
    let ok = GetModuleHandleExW(FROM_ADDR_NOREF, own_module_base as *const () as *const c_void, &mut m);
    if ok != 0 && !m.is_null() { m as usize } else { 0 }
}

unsafe fn module_of(addr: usize) -> (String, usize) {
    let mut m: *mut c_void = null_mut();
    if GetModuleHandleExW(FROM_ADDR_NOREF, addr as *const c_void, &mut m) == 0 || m.is_null() {
        return ("?".to_string(), addr);
    }
    let base = m as usize;
    let mut buf = [0u16; 260];
    let n = GetModuleFileNameW(m, buf.as_mut_ptr(), buf.len() as u32) as usize;
    let full = if n > 0 { String::from_utf16_lossy(&buf[..n.min(buf.len())]) } else { "?".to_string() };
    let name = full.rsplit(['\\', '/']).next().unwrap_or("?").to_string();
    (name, addr.wrapping_sub(base))
}

/// First stack return address outside our own proxy module, as "module.dll+0xrva".
pub(crate) unsafe fn caller_desc() -> String {
    let own = own_module_base();
    let mut frames = [null_mut::<c_void>(); 8];
    let n = RtlCaptureStackBackTrace(1, 8, frames.as_mut_ptr(), null_mut()) as usize;
    for f in frames.iter().take(n) {
        let a = *f as usize;
        if own != 0 && a >= own && a < own + HEAP_VT_SLOP {
            continue;
        }
        let (m, rva) = module_of(a);
        return format!("{m}+{rva:#x}");
    }
    "?".to_string()
}

/// P-0027/P-0028: forward a real handle getter, but turn a NULL/non-exe target
/// into an honest NULLSLOT log + 0 instead of a rip=0 access violation.
/// The PC D3D12Core GetCPU/GetGPUDescriptorHandleForHeapStart write the handle
/// through a hidden out-param (rdx) and return rdx in rax: `mov rax,[rcx+off];
/// mov [rdx],rax; mov rax,rdx; ret`. So we MUST pass rdx=&out, not garbage.
unsafe fn call_slot(this: *mut c_void, slot: usize, console_slot: u32) -> usize {
    let w = &*(this as *const HeapWrap);
    if w.real.is_null() {
        log(&format!(
            "NULLSLOT kind=HEAP this={this:p} real=NULL console_slot={console_slot} pc_slot={slot} -> 0 (honest)"
        ));
        return 0;
    }
    let vt = *(w.real as *const *const usize);
    let target = if vt.is_null() { 0 } else { *vt.add(slot) as usize };
    if target == 0 || !crate::vt_audit::is_executable(target) {
        let rlen = crate::vt_audit::real_len(w.real, 256);
        log(&format!(
            "NULLSLOT kind=HEAP this={this:p} real={:p} console_slot={console_slot} pc_slot={slot} \
             target={target:#x} real_vt_len={rlen} caller={} -> 0 (honest, was rip=0)",
            w.real,
            caller_desc()
        ));
        return 0;
    }
    let f: unsafe extern "system" fn(*mut c_void, *mut usize) -> usize = core::mem::transmute(target);
    let mut out: usize = 0;
    f(w.real, &mut out);
    out
}

pub(crate) unsafe extern "system" fn heap_get_cpu_handle(this: *mut c_void) -> usize {
    // Console slot 9. With the console contract the handle is the heap base the TITLE expects
    // (its placement memory); otherwise forward to the real PC slot 9 (P-0028).
    let w = &*(this as *const HeapWrap);
    if w.start != 0 {
        log(&format!("HEAP GetCPUDescriptorHandleForHeapStart -> {:#x} (console base)", w.start));
        return w.start;
    }
    let handle = call_slot(this, 9, 9);
    log(&format!("HEAP GetCPUDescriptorHandleForHeapStart -> {:#x}", handle));
    handle
}

pub(crate) unsafe extern "system" fn heap_get_gpu_handle(this: *mut c_void) -> usize {
    let w = &*(this as *const HeapWrap);
    if w.start != 0 {
        log(&format!("HEAP GetGPUDescriptorHandleForHeapStart -> {:#x} (console base)", w.start));
        return w.start;
    }
    let handle = call_slot(this, 10, 10);
    log(&format!("HEAP GetGPUDescriptorHandleForHeapStart -> {:#x}", handle));
    handle
}

unsafe extern "system" fn heap_unknown(this: *mut c_void) -> i32 {
    log(&format!("HEAP slot past the PC interface this={:p} -> E_NOTIMPL", this));
    E_NOTIMPL
}

fn vtbl() -> *const usize {

    static V: OnceLock<[usize; 160]> = OnceLock::new();
    V.get_or_init(|| {
        let mut a = [heap_unknown as usize; 160];
        a[0] = heap_query_interface as usize;
        a[1] = heap_add_ref as usize;
        a[2] = heap_release as usize;
        a[3] = fwd_get_private_data as usize;
        a[4] = fwd_set_private_data as usize;
        a[5] = fwd_set_private_data_interface as usize;
        a[6] = fwd_set_name as usize;
        a[7] = fwd_get_device as usize;
        a[8] = heap_get_desc as usize;
        a[9] = heap_get_cpu_handle as usize;
        a[10] = heap_get_gpu_handle as usize;
        a
    })
    .as_ptr()
}

/// Classify the real object: (exe vtable length, is it a PC ID3D12DescriptorHeap?).
unsafe fn classify_real(real: *mut c_void) -> (usize, bool) {
    let len = crate::vt_audit::real_len(real, 64);
    let mut is_desc = false;
    if !real.is_null() {
        let vt = *(real as *const *const usize);
        let qi: unsafe extern "system" fn(*mut c_void, *const Guid, *mut *mut c_void) -> i32 =
            core::mem::transmute(*vt);
        let mut p: *mut c_void = null_mut();
        if qi(real, &IID_DESC_HEAP, &mut p) >= 0 && !p.is_null() {
            is_desc = true;
            let rvt = *(p as *const *const usize);
            let rel: unsafe extern "system" fn(*mut c_void) -> u32 = core::mem::transmute(*rvt.add(2));
            rel(p);
        }
    }
    (len, is_desc)
}

pub unsafe fn wrap(real: *mut c_void) -> *mut c_void {
    wrap_console(real, 0, [0; 4])
}

/// P-0036: `start` = the base the title must use (0 = forward to the real PC heap),
/// `desc` = the console descriptor the heap was created with.
pub unsafe fn wrap_console(real: *mut c_void, start: usize, desc: [u32; 4]) -> *mut c_void {
    if crate::vt_audit::is_on() {
        let (len, is_desc) = classify_real(real);
        log(&format!("HEAP REALTYPE real={real:p} vt_len={len} is_ID3D12DescriptorHeap={is_desc}"));
    }
    let w = Box::into_raw(Box::new(HeapWrap {
        vtbl: vtbl(),
        real,
        refs: AtomicU32::new(1),
        freed: AtomicU32::new(0),
        magic: HEAP_MAGIC,
        start,
        desc,
    }));
    log(&format!("HEAP wrap={:p} real={:p} vtbl={:p} pc_slots=11", w, real, vtbl()));
    crate::vt_audit::register(w as usize, real as usize, "HEAP");
    crate::vt_audit::audit("HEAP", w as usize, vtbl(), 160);
    w as *mut c_void
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn qi_answers_the_wrapper_for_base_iids_and_refuses_unknown() {
        let mut heap = HeapWrap {
            vtbl: core::ptr::null(),
            real: core::ptr::null_mut(),
            refs: AtomicU32::new(1),
            freed: AtomicU32::new(0),
            magic: HEAP_MAGIC,
            start: 0,
            desc: [0; 4],
        };
        let this = &mut heap as *mut HeapWrap as *mut c_void;
        let mut out: *mut c_void = core::ptr::null_mut();
        for iid in [
            IID_UNKNOWN,
            IID_DESC_HEAP,
            IID_D3D12_OBJECT,
            IID_D3D12_DEVICE_CHILD,
            IID_D3D12_PAGEABLE,
        ] {
            let hr = unsafe { heap_query_interface(this, &iid, &mut out) };
            assert_eq!(hr, S_OK);
            assert_eq!(out, this, "base IID must stay on the wrapper");
        }
        let unknown = Guid { d1: 1, d2: 2, d3: 3, d4: [4; 8] };
        let hr = unsafe { heap_query_interface(this, &unknown, &mut out) };
        assert_eq!(hr, E_NOINTERFACE);
        assert!(out.is_null(), "unknown IID must not expose the real heap");
    }
}
