// P-0027: NULL / non-executable vtable-slot audit (default OFF, RTC_VT_AUDIT=1).
//
// The rip=0 wall was symbolised (tools/resolve_rva.py) to
// heapwrap::heap_get_gpu_handle+0x10 -> an indirect call through a NULL real
// vtable slot. This module is the general instrument: it scans a wrapper vtable,
// logs every NULL/non-exe slot, and measures the executable prefix length of a
// real object's vtable. Pure data + VirtualQuery; no Direct3D.
#![allow(unsafe_op_in_unsafe_fn)]

use core::ffi::c_void;
use std::sync::atomic::{AtomicUsize, Ordering::Relaxed};
use std::sync::Mutex;

static ON: AtomicUsize = AtomicUsize::new(0);

pub fn enable() {
    ON.store(1, Relaxed);
}
fn on() -> bool {
    ON.load(Relaxed) != 0
}

/// Public: is the audit flag enabled?
pub fn is_on() -> bool {
    on()
}

#[link(name = "kernel32")]
unsafe extern "system" {
    fn VirtualQuery(a: *const c_void, b: *mut u8, l: usize) -> usize;
}

#[repr(C)]
#[derive(Default)]
struct Mbi {
    base: usize,
    alloc: usize,
    prot0: u32,
    part: u32,
    size: usize,
    state: u32,
    prot: u32,
    ty: u32,
}

unsafe fn is_exe(p: usize) -> bool {
    if p == 0 {
        return false;
    }
    let mut m: Mbi = core::mem::zeroed();
    if VirtualQuery(p as *const c_void, &mut m as *mut Mbi as *mut u8, 48) == 0 {
        return false;
    }
    m.state == 0x1000 && matches!(m.prot & 0xFF, 0x10 | 0x20 | 0x40 | 0x80)
}

/// Public predicate: is `p` a committed, executable address?
pub unsafe fn is_executable(p: usize) -> bool {
    is_exe(p)
}

/// Scans a wrapper vtable; logs each NULL/non-exe slot. Returns the exe-prefix length.
/// No-op (returns 0) unless RTC_VT_AUDIT is enabled, so production runs are untouched.
pub unsafe fn audit(kind: &str, this: usize, vt: *const usize, max: usize) -> usize {
    if !on() {
        return 0;
    }
    let mut len = 0;
    for i in 0..max {
        let p = *vt.add(i);
        if is_exe(p) {
            len = i + 1;
            continue;
        }
        if on() {
            crate::devwrap::log(&format!(
                "VTAUDIT {kind} this={this:#x} slot={i:#x} target={p:#x} NULL_OR_NONEXE (exe_prefix={len})"
            ));
        }
    }
    len
}

/// Measures the executable-prefix length of a real (PC) object's vtable.
pub unsafe fn real_len(real: *mut c_void, cap: usize) -> usize {
    if real.is_null() {
        return 0;
    }
    let vt = *(real as *const *const usize);
    if vt.is_null() {
        return 0;
    }
    let mut n = 0;
    for i in 0..cap {
        if is_exe(*vt.add(i)) {
            n = i + 1;
        } else {
            break;
        }
    }
    n
}

/// Registry so a guard can name the wrapper kind for a given real object.
static REG: Mutex<Vec<(usize, usize, &'static str)>> = Mutex::new(Vec::new());

pub fn register(this: usize, real: usize, kind: &'static str) {
    REG.lock().unwrap().push((this, real, kind));
}

pub fn kind_by_real(real: usize) -> Option<&'static str> {
    REG.lock().unwrap().iter().find(|(_, r, _)| *r == real).map(|(_, _, k)| *k)
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn registry_roundtrip() {
        register(0x1000, 0x2000, "HEAP");
        assert_eq!(kind_by_real(0x2000), Some("HEAP"));
        assert_eq!(kind_by_real(0x9999), None);
    }

    #[test]
    fn null_is_not_executable() {
        assert!(!unsafe { is_exe(0) });
    }
}