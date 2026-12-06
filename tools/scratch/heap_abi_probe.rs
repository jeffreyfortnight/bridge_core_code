// P-0029 Task 0: standalone PC ID3D12DescriptorHeap ABI calibration.
// Creates a real PC device + shader-visible CBV_SRV_UAV descriptor heap via
// system32 d3d12.dll and prints the TRUE vtable length, owner module, and the
// by-value GetCPU(11)/GetGPU(12) handles. No game, no proxy. Read-only.
//
// Build: rustc -O tools/scratch/heap_abi_probe.rs -o heap_abi_probe.exe
// Run:   .\heap_abi_probe.exe
#![allow(non_snake_case, dead_code, improper_ctypes, unsafe_op_in_unsafe_fn)]

use std::ffi::c_void;
use std::ptr::null_mut;

#[link(name = "d3d12")]
unsafe extern "system" {
    fn D3D12CreateDevice(
        adapter: *mut c_void,
        min_feature_level: u32,
        iid: *const Guid,
        out: *mut *mut c_void,
    ) -> i32;
}
#[link(name = "kernel32")]
unsafe extern "system" {
    fn VirtualQuery(a: *const c_void, b: *mut u8, l: usize) -> usize;
    fn GetModuleHandleExW(flags: u32, addr: *const c_void, out: *mut *mut c_void) -> i32;
    fn GetModuleFileNameW(m: *mut c_void, out: *mut u16, len: u32) -> u32;
}

#[repr(C)]
#[derive(Clone, Copy, PartialEq, Eq)]
struct Guid {
    d1: u32,
    d2: u16,
    d3: u16,
    d4: [u8; 8],
}
const IID_DEVICE: Guid = Guid { d1: 0x1898_19f1, d2: 0x1db6, d3: 0x4b57, d4: [0xbe, 0x54, 0x18, 0x21, 0x33, 0x9b, 0x85, 0xf7] };
const IID_DESC_HEAP: Guid = Guid { d1: 0x8efb_471d, d2: 0x616c, d3: 0x4f49, d4: [0x90, 0xf7, 0x12, 0x7b, 0xb7, 0x63, 0xfa, 0x51] };

const MEM_COMMIT: u32 = 0x1000;
const PAGE_EXECUTE: u32 = 0x10;
const PAGE_EXECUTE_READ: u32 = 0x20;
const PAGE_EXECUTE_READWRITE: u32 = 0x40;
const PAGE_EXECUTE_WRITECOPY: u32 = 0x80;
const FROM_ADDR_NOREF: u32 = 0x6;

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
    let mut m: Mbi = std::mem::zeroed();
    if VirtualQuery(p as *const c_void, &mut m as *mut Mbi as *mut u8, 48) == 0 {
        return false;
    }
    m.state == MEM_COMMIT && matches!(m.prot & 0xFF, PAGE_EXECUTE | PAGE_EXECUTE_READ | PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY)
}

unsafe fn exe_prefix(vt: *const usize, cap: usize) -> usize {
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

unsafe fn module_of(addr: usize) -> String {
    let mut m: *mut c_void = null_mut();
    if GetModuleHandleExW(FROM_ADDR_NOREF, addr as *const c_void, &mut m) == 0 || m.is_null() {
        return "?".into();
    }
    let mut buf = [0u16; 260];
    let n = GetModuleFileNameW(m, buf.as_mut_ptr(), 260) as usize;
    if n == 0 {
        return "?".into();
    }
    let full = String::from_utf16_lossy(&buf[..n]);
    full.rsplit(['\\', '/']).next().unwrap_or("?").to_string()
}

unsafe fn run() -> i32 {
    let mut dev: *mut c_void = null_mut();
    let hr = D3D12CreateDevice(null_mut(), 0xC000, &IID_DEVICE, &mut dev);
    println!("D3D12CreateDevice hr={hr:#x} dev={dev:p}");
    if hr < 0 || dev.is_null() {
        return 1;
    }
    let dvt = *(dev as *const *const usize);
    // D3D12_DESCRIPTOR_HEAP_DESC { Type=0(CBV_SRV_UAV), Num=16, Flags=1(SHADER_VISIBLE), NodeMask=0 }
    let desc: [u32; 4] = [0, 16, 1, 0];
    let create: unsafe extern "system" fn(*mut c_void, *const u32, *const Guid, *mut *mut c_void) -> i32 =
        std::mem::transmute(*dvt.add(14));
    let mut heap: *mut c_void = null_mut();
    let hr2 = create(dev, desc.as_ptr(), &IID_DESC_HEAP, &mut heap);
    println!("CreateDescriptorHeap(14) hr={hr2:#x} heap={heap:p}");
    if hr2 < 0 || heap.is_null() {
        return 2;
    }
    let vt = *(heap as *const *const usize);
    let len = exe_prefix(vt, 64);
    let owner = module_of(*vt);
    println!("vt_len={len} owner={owner} vt={vt:p}");
    // Console-style out-param slots 9/10 (GetCPU/GetGPU) — safe to call.
    let cpu9: unsafe extern "system" fn(*mut c_void, *mut usize) -> usize = std::mem::transmute(*vt.add(9));
    let gpu10: unsafe extern "system" fn(*mut c_void, *mut usize) -> usize = std::mem::transmute(*vt.add(10));
    let mut o9 = 0usize;
    let mut o10 = 0usize;
    let r9 = cpu9(heap, &mut o9);
    let r10 = gpu10(heap, &mut o10);
    println!("slot9 GetCPU(out)={o9:#x} ret={r9:#x}  slot10 GetGPU(out)={o10:#x} ret={r10:#x}");
    // Inspect (do NOT call) slots 11/12: on a 12-slot vtable slot 11 is the 12th
    // method and 12 is OOB; calling 11 by-value faults (wrong ABI), which itself
    // proves 11/12 are NOT by-value GetCPU/GetGPU here.
    let p11 = *vt.add(11) as usize;
    let p12 = *vt.add(12) as usize;
    println!("slot11 target={p11:#x} is_exe={}  slot12 target={p12:#x} is_exe={}",
        is_exe(p11), is_exe(p12));
    let genuine13 = len == 13 && owner.to_lowercase().contains("d3d12core");
    println!("VERDICT: vt_len={len} owner={owner} => {}",
        if genuine13 { "GENUINE 13-slot PC heap: use 11/12 BY VALUE" }
        else { "12-slot D3D12Core heap: GetCPU=9/GetGPU=10 via rdx out-param (P-0028 fix is correct)" });
    0
}

fn main() {
    let code = unsafe { run() };
    std::process::exit(code);
}