// C2 follow-up: controlled PC probe for OpenExistingHeapFromAddress (Device3 slot 87) on a
// reserved region. Names which page must be committed for the PC heap open to succeed.
// No game, no proxy. Build: rustc -O tools/scratch/heap_open_probe.rs -o heap_open_probe.exe
#![allow(non_snake_case, dead_code, improper_ctypes, unsafe_op_in_unsafe_fn)]

use std::ffi::c_void;
use std::ptr::null_mut;

#[link(name = "d3d12")]
unsafe extern "system" {
    fn D3D12CreateDevice(adapter: *mut c_void, min_fl: u32, iid: *const Guid, out: *mut *mut c_void) -> i32;
    fn D3D12GetDebugInterface(iid: *const Guid, out: *mut *mut c_void) -> i32;
}
#[link(name = "kernel32")]
unsafe extern "system" {
    fn VirtualAlloc(addr: *mut c_void, size: usize, ty: u32, protect: u32) -> *mut c_void;
    fn VirtualFree(addr: *mut c_void, size: usize, ty: u32) -> i32;
}

#[repr(C)]
#[derive(Clone, Copy)]
struct Guid {
    d1: u32,
    d2: u16,
    d3: u16,
    d4: [u8; 8],
}
const IID_DEVICE: Guid = Guid { d1: 0x1898_19f1, d2: 0x1db6, d3: 0x4b57, d4: [0xbe,0x54,0x18,0x21,0x33,0x9b,0x85,0xf7] };
const IID_DEBUG: Guid = Guid { d1: 0x3444_88b7, d2: 0x6846, d3: 0x474b, d4: [0xb9,0x89,0xf0,0x27,0x44,0x82,0x45,0xe0] };
const IID_DEVICE3: Guid = Guid { d1: 0x81da_dc15, d2: 0x2bad, d3: 0x4392, d4: [0x93,0xc5,0x10,0x13,0x45,0xc4,0xaa,0x98] };
const IID_HEAP: Guid = Guid { d1: 0x6b3b_2502, d2: 0x6e51, d3: 0x45b3, d4: [0x90,0xee,0x98,0x84,0x26,0x5e,0x8d,0xf3] };

const MEM_RESERVE: u32 = 0x2000;
const MEM_COMMIT: u32 = 0x1000;
const MEM_RELEASE: u32 = 0x8000;
const PAGE_READWRITE: u32 = 0x04;
const REGION: usize = 64 * 1024 * 1024;
const OFFSET: usize = 32 * 1024 * 1024;
const WINDOW: usize = 64 * 1024;

type QiFn = unsafe extern "system" fn(*mut c_void, *const Guid, *mut *mut c_void) -> i32;
type OpenFn = unsafe extern "system" fn(*mut c_void, *const c_void, *const Guid, *mut *mut c_void) -> i32;

unsafe fn release(p: *mut c_void) {
    if p.is_null() { return; }
    let vt = *(p as *const *const usize);
    let rel: unsafe extern "system" fn(*mut c_void) -> u32 = std::mem::transmute(*vt.add(2));
    rel(p);
}

unsafe fn try_open(dev3: *mut c_void, open: OpenFn, label: &str, commit_base: bool, commit_va: bool) {
    let base = VirtualAlloc(null_mut(), REGION, MEM_RESERVE, PAGE_READWRITE);
    if base.is_null() {
        println!("{label:36} reserve FAILED");
        return;
    }
    if commit_base {
        let r = VirtualAlloc(base, WINDOW, MEM_COMMIT, PAGE_READWRITE);
        println!("{label:36} commit base -> {r:p}");
    }
    if commit_va {
        let va = base.add(OFFSET);
        let r = VirtualAlloc(va, WINDOW, MEM_COMMIT, PAGE_READWRITE);
        println!("{label:36} commit va   -> {r:p}");
    }
    let mut heap: *mut c_void = null_mut();
    let hr = open(dev3, base, &IID_HEAP, &mut heap);
    println!("{label:36} OpenExistingHeapFromAddress(base) hr={hr:#x} heap={heap:p}");
    release(heap);
    VirtualFree(base, 0, MEM_RELEASE);
}

unsafe fn run() -> i32 {
    let mut dbg: *mut c_void = null_mut();
    let hr_dbg = D3D12GetDebugInterface(&IID_DEBUG, &mut dbg);
    if hr_dbg >= 0 && !dbg.is_null() {
        let vt = *(dbg as *const *const usize);
        let enable: unsafe extern "system" fn(*mut c_void) = std::mem::transmute(*vt.add(2));
        enable(dbg); // keep alive
    }
    let mut dev: *mut c_void = null_mut();
    let hr = D3D12CreateDevice(null_mut(), 0xC000, &IID_DEVICE, &mut dev);
    println!("D3D12CreateDevice hr={hr:#x} dev={dev:p}");
    if hr < 0 || dev.is_null() { return 1; }
    let dvt = *(dev as *const *const usize);
    let qi: QiFn = std::mem::transmute(*dvt);
    let mut dev3: *mut c_void = null_mut();
    let hr3 = qi(dev, &IID_DEVICE3, &mut dev3);
    println!("QI(ID3D12Device3) hr={hr3:#x} dev3={dev3:p}");
    if hr3 < 0 || dev3.is_null() { return 2; }
    let v3 = *(dev3 as *const *const usize);
    let open: OpenFn = std::mem::transmute(*v3.add(87));

    try_open(dev3, open, "RESERVE only", false, false);
    try_open(dev3, open, "COMMIT base 64K", true, false);
    try_open(dev3, open, "COMMIT va 64K", false, true);
    try_open(dev3, open, "COMMIT base + va", true, true);

    // Full-region control: the successful in-game opens were on MEM_COMMIT regions, not on a
    // 64 KiB window. Commit the whole reservation and open again.
    let base = VirtualAlloc(null_mut(), REGION, MEM_RESERVE, PAGE_READWRITE);
    let committed = VirtualAlloc(base, REGION, MEM_COMMIT, PAGE_READWRITE);
    let mut heap: *mut c_void = null_mut();
    let hr = open(dev3, base, &IID_HEAP, &mut heap);
    println!("{:<36} commit whole -> {committed:p} open hr={hr:#x} heap={heap:p}", "COMMIT FULL REGION");
    release(heap);
    VirtualFree(base, 0, MEM_RELEASE);
    release(dev3);
    release(dev);
    0
}

fn main() { std::process::exit(unsafe { run() }); }
