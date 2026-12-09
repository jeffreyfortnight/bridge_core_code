// J5 offline probe: which DRED interfaces does the System32 d3d12 runtime +
// this machine's driver expose on a fresh device? Manual rustc build:
//   rustc -O tools/scratch/dred_probe.rs -o tools/scratch/dred_probe.exe
// No game files touched; creates and releases one device.
#![allow(non_snake_case, dead_code)]
use std::ffi::c_void;
use std::os::raw::c_char;

#[repr(C)]
#[derive(Clone, Copy)]
struct Guid {
    d1: u32,
    d2: u16,
    d3: u16,
    d4: [u8; 8],
}

const IID_DEVICE: Guid = Guid { d1: 0x189819F1, d2: 0x1DB6, d3: 0x4B57, d4: [0xBE, 0x54, 0x18, 0x21, 0x33, 0x9B, 0x85, 0xF7] }; // ID3D12Device (d3d12.h)
const IID_SETTINGS: Guid = Guid { d1: 0x82BC481C, d2: 0x6B9B, d3: 0x4030, d4: [0xAE, 0xDB, 0x7E, 0xE3, 0xD1, 0xDF, 0x1E, 0x63] };
const IID_SETTINGS1: Guid = Guid { d1: 0xDBD5AE51, d2: 0x3317, d3: 0x4F0A, d4: [0xAD, 0xF9, 0x1D, 0x7C, 0xED, 0xCA, 0xAE, 0x0B] };
const IID_EXTDATA: Guid = Guid { d1: 0x98931D33, d2: 0x5AE8, d3: 0x4791, d4: [0xAA, 0x3C, 0x1A, 0x73, 0xA2, 0x93, 0x4E, 0x71] };

unsafe fn qi(obj: *mut c_void, iid: &Guid) -> (i32, *mut c_void) {
    let vt = *(obj as *const *const usize);
    let f: unsafe extern "system" fn(*mut c_void, *const Guid, *mut *mut c_void) -> i32 =
        core::mem::transmute(*vt.add(0));
    let mut out: *mut c_void = std::ptr::null_mut();
    let hr = f(obj, iid, &mut out);
    (hr, out)
}

unsafe fn rel(obj: *mut c_void) {
    if obj.is_null() {
        return;
    }
    let vt = *(obj as *const *const usize);
    let f: unsafe extern "system" fn(*mut c_void) -> u32 = core::mem::transmute(*vt.add(2));
    f(obj);
}

fn main() {
    unsafe {
        #[link(name = "d3d12")]
        extern "system" {
            fn D3D12CreateDevice(adapter: *mut c_void, level: u32, riid: *const Guid, dev: *mut *mut c_void) -> i32;
        }
        let mut dev: *mut c_void = std::ptr::null_mut();
        let hr = D3D12CreateDevice(std::ptr::null_mut(), 0xC000, &IID_DEVICE, &mut dev);
        println!("create hr={hr:#x} dev={dev:p}");
        if hr < 0 || dev.is_null() {
            return;
        }
        for (name, iid) in [("SETTINGS", &IID_SETTINGS), ("SETTINGS1", &IID_SETTINGS1), ("EXTDATA", &IID_EXTDATA)] {
            let (hr, p) = qi(dev, iid);
            println!("QI {name} hr={hr:#x} p={p:p}");
            if !p.is_null() {
                if name != "EXTDATA" {
                    let vt = *(p as *const *const usize);
                    for slot in [3usize, 4] {
                        let f: unsafe extern "system" fn(*mut c_void, u32) =
                            core::mem::transmute(*vt.add(slot));
                        f(p, 2);
                        println!("  slot {slot} FORCED_ON called");
                    }
                }
                rel(p);
            }
        }
        // Dump attempt on a healthy device: expect NOT_CURRENTLY_AVAILABLE or empty.
        let (hr, ext) = qi(dev, &IID_EXTDATA);
        if !ext.is_null() {
            let vt = *(ext as *const *const usize);
            let f: unsafe extern "system" fn(*mut c_void, *mut *const c_void) -> i32 =
                core::mem::transmute(*vt.add(3));
            let mut head: *const c_void = std::ptr::null();
            let hr2 = f(ext, &mut head);
            println!("GetAutoBreadcrumbsOutput (healthy dev) hr={hr2:#x} head={head:p}");
            rel(ext);
        }
        let _ = hr;
        rel(dev);
        let _ = c_char::default();
    }
}
