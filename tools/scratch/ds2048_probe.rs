// J6-diag offline probe: which field makes PC CreateCommittedResource refuse
// the 2048x2048 depth=1 fmt=53 DS|UAV texture (ledger2 last create, E_INVALIDARG)
// while the 768x768 depth=6 sibling succeeds? Real PC device only, no game.
// Build: rustc -O tools/scratch/ds2048_probe.rs -o tools/scratch/ds2048_probe.exe
#![allow(non_snake_case, dead_code, improper_ctypes, unsafe_op_in_unsafe_fn)]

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

const IID_DEVICE: Guid = Guid { d1: 0x1898_19f1, d2: 0x1db6, d3: 0x4b57, d4: [0xbe, 0x54, 0x18, 0x21, 0x33, 0x9b, 0x85, 0xf7] };
const IID_RESOURCE: Guid = Guid { d1: 0x6964_42be, d2: 0xa72e, d3: 0x4059, d4: [0xbc, 0x79, 0x5b, 0x5c, 0x98, 0x04, 0x0f, 0xad] };

#[repr(C)]
struct Desc {
    dimension: u32,
    alignment: u64,
    width: u64,
    height: u32,
    depth_or_array: u16,
    mip_levels: u16,
    format: u32,
    sample_count: u32,
    sample_quality: u32,
    layout: u32,
    flags: u32,
}

const HEAP_DEFAULT: [u32; 5] = [1, 0, 0, 1, 1]; // DEFAULT, node masks 1/1 (zero masks are E_INVALIDARG here)
type CreateFn = unsafe extern "system" fn(*mut c_void, *const u32, u32, *const Desc, u32, *const c_void, *const Guid, *mut *mut c_void) -> i32;

fn try_create(dev: *mut c_void, label: &str, d: &Desc, state: u32) {
    unsafe {
        let vt = *(dev as *const *const usize);
        let f: CreateFn = core::mem::transmute(*vt.add(27)); // PC CreateCommittedResource
        let mut out: *mut c_void = null_mut();
        let hr = f(dev, HEAP_DEFAULT.as_ptr(), 1, d, state, null_mut(), &IID_RESOURCE, &mut out);
        println!("{label}: hr={hr:#x} out={out:p}");
        if !out.is_null() {
            let rvt = *(out as *const *const usize);
            let rel: unsafe extern "system" fn(*mut c_void) -> u32 = core::mem::transmute(*rvt.add(2));
            rel(out);
        }
    }
}

fn try_create_clear(dev: *mut c_void, label: &str, d: &Desc, clear_fmt: u32) {
    #[repr(C)]
    struct ClearVal {
        format: u32,
        rgba: [f32; 4],
    }
    let clear = ClearVal { format: clear_fmt, rgba: [0.0; 4] };
    unsafe {
        let vt = *(dev as *const *const usize);
        let f: CreateFn = core::mem::transmute(*vt.add(27));
        let mut out: *mut c_void = null_mut();
        let hr = f(
            dev,
            HEAP_DEFAULT.as_ptr(),
            1,
            d as *const Desc,
            0,
            &clear as *const ClearVal as *const c_void,
            &IID_RESOURCE,
            &mut out,
        );
        println!("{label}: hr={hr:#x} out={out:p}");
        if !out.is_null() {
            let rvt = *(out as *const *const usize);
            let rel: unsafe extern "system" fn(*mut c_void) -> u32 = core::mem::transmute(*rvt.add(2));
            rel(out);
        }
    }
}

fn main() {
    unsafe {
        let mut dev: *mut c_void = null_mut();
        let hr = D3D12CreateDevice(null_mut(), 0xC000, &IID_DEVICE, &mut dev);
        println!("device hr={hr:#x}");
        assert!(hr >= 0 && !dev.is_null(), "probe invalid without a device");
        // Sanity: plain buffer + the known-good sibling shape.
        let buf = Desc { dimension: 1, alignment: 0, width: 4096, height: 1, depth_or_array: 1, mip_levels: 1, format: 0, sample_count: 1, sample_quality: 0, layout: 1, flags: 0 };
        try_create(dev, "sanity buffer", &buf, 0);
        let ok768 = Desc { dimension: 3, alignment: 0, width: 768, height: 768, depth_or_array: 6, mip_levels: 1, format: 53, sample_count: 1, sample_quality: 0, layout: 0, flags: 0x2 };
        try_create(dev, "768x768x6 fmt53 DS dim3(T2D)", &ok768, 0);
        // The failing shape and single-field variations.
        let fail = Desc { dimension: 3, alignment: 0, width: 2048, height: 2048, depth_or_array: 1, mip_levels: 1, format: 53, sample_count: 1, sample_quality: 0, layout: 0, flags: 0x2 };
        try_create(dev, "2048x2048x1 fmt53 DS dim3", &fail, 0);
        let mut v = Desc { ..fail };
        v.flags = 0x6;
        try_create(dev, "2048 DS|UAV", &v, 0);
        let mut v = Desc { ..fail };
        v.dimension = 4;
        try_create(dev, "2048 DS dim4(T3D)", &v, 0);
        let mut v = Desc { ..fail };
        v.layout = 3;
        try_create(dev, "2048 DS layout=64KB_STANDARD_SWIZZLE", &v, 0);
        let mut v = Desc { ..fail };
        v.layout = 1;
        try_create(dev, "2048 DS layout=ROW_MAJOR", &v, 0);
        let mut v = Desc { ..fail };
        v.format = 0;
        try_create(dev, "2048 DS fmt0(UNKNOWN)", &v, 0);
        let mut v = Desc { ..fail };
        v.depth_or_array = 6;
        try_create(dev, "2048x2048x6 DS", &v, 0);
        let mut v = Desc { ..fail };
        v.width = 768;
        v.height = 768;
        try_create(dev, "768x768x1 DS", &v, 0);
        // OptimizedClearValue variants (title passes its clear struct through):
        #[repr(C)]
        struct ClearVal {
            format: u32,
            rgba: [f32; 4],
        }
        // Exact translated desc of in-game create #169 (s8-clear1): dim3
        // 2304x576 depth1 fmt42 flags=UAV(0x4) layout UNKNOWN state=0x8,
        // and the cross-adapter variant (0x14) as sent in-game.
        let d169 = Desc { dimension: 3, alignment: 0, width: 2304, height: 576, depth_or_array: 1, mip_levels: 1, format: 42, sample_count: 1, sample_quality: 0, layout: 0, flags: 0x4 };
        try_create(dev, "169-exact state=0x8", &d169, 0x8);
        try_create(dev, "169-exact state=0", &d169, 0);
        let mut v = Desc { ..d169 };
        v.flags = 0x14;
        try_create(dev, "169 flags=0x14(xadapter) state=0x8", &v, 0x8);
        let mut v = Desc { ..d169 };
        v.layout = 3;
        try_create(dev, "169 layout=64KB_STD state=0x8", &v, 0x8);
        // Scope: legit RT clear and legit depth-format clear.
        let mut rt = Desc { ..fail };
        rt.flags = 0x1;
        try_create_clear(dev, "2048 RT fmt53 clear53", &rt, 53);
        let mut ds = Desc { ..fail };
        ds.format = 40;
        try_create_clear(dev, "2048 DS fmt40(D32F) clear40", &ds, 40);
        try_create_clear(dev, "2048 DS fmt40 clear53(mismatch)", &ds, 53);
        for cf in [53u32, 0, 40, 46, 115] {
            let clear = ClearVal { format: cf, rgba: [0.0; 4] };
            unsafe {
                let vt = *(dev as *const *const usize);
                let f: CreateFn = core::mem::transmute(*vt.add(27));
                let mut out: *mut c_void = null_mut();
                let d = &fail;
                let hr = f(
                    dev,
                    HEAP_DEFAULT.as_ptr(),
                    1,
                    d as *const Desc,
                    0,
                    &clear as *const ClearVal as *const c_void,
                    &IID_RESOURCE,
                    &mut out,
                );
                println!("2048 DS clear_fmt={cf}: hr={hr:#x} out={out:p}");
                if !out.is_null() {
                    let rvt = *(out as *const *const usize);
                    let rel: unsafe extern "system" fn(*mut c_void) -> u32 = core::mem::transmute(*rvt.add(2));
                    rel(out);
                }
            }
        }
        // Release device.
        let vt = *(dev as *const *const usize);
        let rel: unsafe extern "system" fn(*mut c_void) -> u32 = core::mem::transmute(*vt.add(2));
        rel(dev);
    }
}
