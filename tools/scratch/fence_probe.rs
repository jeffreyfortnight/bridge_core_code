// F3: controlled local PC probe for ID3D12Fence::GetCompletedValue.
// No game, no proxy. Read-only against a real PC device except for a fence we create ourselves.
//
// d3d12.h vtable arithmetic:
//   IUnknown 3 + ID3D12Object 4 + ID3D12DeviceChild 1 = 8;
//   ID3D12Fence[0] = GetCompletedValue (slot 8), [2] = Signal (slot 10).
//   ID3D12Device::CreateFence is slot 36 in the current PC SDK (production uses 36).
//
// Build: rustc -O tools/scratch/fence_probe.rs -o fence_probe.exe
// Run:   .\fence_probe.exe
#![allow(non_snake_case, improper_ctypes, unsafe_op_in_unsafe_fn)]

use std::ffi::c_void;
use std::ptr::null_mut;

#[link(name = "d3d12")]
unsafe extern "system" {
    fn D3D12CreateDevice(adapter: *mut c_void, min_fl: u32, iid: *const Guid, out: *mut *mut c_void) -> i32;
}

#[repr(C)]
#[derive(Clone, Copy)]
struct Guid {
    d1: u32,
    d2: u16,
    d3: u16,
    d4: [u8; 8],
}
const IID_DEVICE: Guid = Guid {
    d1: 0x1898_19f1, d2: 0x1db6, d3: 0x4b57,
    d4: [0xbe, 0x54, 0x18, 0x21, 0x33, 0x9b, 0x85, 0xf7],
};
// Verified against objwrap::IID_PC_FENCE (ID3D12Fence, not Fence1).
const IID_FENCE: Guid = Guid {
    d1: 0x0a75_3dcf, d2: 0xc4d8, d3: 0x4b91,
    d4: [0xad, 0xf6, 0xbe, 0x5a, 0x60, 0xd9, 0x5a, 0x76],
};

type CreateFenceFn = unsafe extern "system" fn(
    *mut c_void, u64, u32, *const Guid, *mut *mut c_void,
) -> i32;
type GetCompletedFn = unsafe extern "system" fn(*mut c_void) -> u64;
type SignalFn = unsafe extern "system" fn(*mut c_void, u64) -> i32;
type ReleaseFn = unsafe extern "system" fn(*mut c_void) -> u32;

fn main() {
    unsafe {
        let mut dev: *mut c_void = null_mut();
        let hr = D3D12CreateDevice(null_mut(), 0xc000, &IID_DEVICE, &mut dev);
        println!("D3D12CreateDevice hr={hr:#x} dev={dev:p}");
        if hr < 0 || dev.is_null() {
            return;
        }
        let dvt = *(dev as *const *const usize);
        let create: CreateFenceFn = std::mem::transmute(*dvt.add(36));
        for (label, value, flags) in [("initial0_flags1", 0u64, 1u32), ("initial0_flags0", 0u64, 0u32)] {
            let mut fence: *mut c_void = null_mut();
            let hrf = create(
                dev,
                value,
                flags,
                &IID_FENCE,
                &mut fence,
            );
            println!("{label}: CreateFence(flags={flags:#x}) hr={hrf:#x} fence={fence:p}");
            if hrf < 0 || fence.is_null() {
                continue;
            }
            let fvt = *(fence as *const *const usize);
            let completed: GetCompletedFn = std::mem::transmute(*fvt.add(8));
            let signal: SignalFn = std::mem::transmute(*fvt.add(10));
            let before = completed(fence);
            let hrs = signal(fence, 7);
            let after = completed(fence);
            println!("{label}: vt={fvt:p} GetCompletedValue before={before:#x} Signal(7) hr={hrs:#x} after={after:#x}");
            let rel: ReleaseFn = std::mem::transmute(*fvt.add(2));
            rel(fence);
        }
        let rel_dev: ReleaseFn = std::mem::transmute(*(*(dev as *const *const usize)).add(2));
        rel_dev(dev);
    }
}
