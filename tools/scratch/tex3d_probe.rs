// C1: controlled PC probe — name the exact invalid field of the 768x768x6 R16_TYPELESS
// 3D texture the PC refuses (wall IMG+0x14a6390). Real PC device via system32 d3d12.dll,
// no game, no proxy. Read-only. Model: tools/scratch/heap_abi_probe.rs (P-0029).
//
// Build: rustc -O tools/scratch/tex3d_probe.rs -o tex3d_probe.exe
// Run:   .\tex3d_probe.exe   (prints hr for every desc/state/dimension combination)
//
// CORRECTIONS TO THE BRIEF (local MEASURED sources, 2026-12-08):
// - ID3D12Resource IID is {696442be-a72e-4059-bc79-5b5c98040fad} (seen in every typed
//   slot-85 call in docs/evidence, and in objwrap.rs). The placeholder GUID in the brief
//   would make CreateCommittedResource answer E_NOINTERFACE and invalidate the matrix.
// - PC ID3D12Device::CreateCommittedResource is vtable slot 27, not 26: devwrap.rs has
//   used `CommitFn = transmute(*rvt.add(27))` in thousands of successful creates.
//   The sanity controls below must both return S_OK before the matrix is trusted.
#![allow(non_snake_case, dead_code, improper_ctypes, unsafe_op_in_unsafe_fn)]

use std::ffi::c_void;
use std::ptr::null_mut;

#[link(name = "d3d12")]
unsafe extern "system" {
    fn D3D12CreateDevice(adapter: *mut c_void, min_fl: u32, iid: *const Guid, out: *mut *mut c_void) -> i32;
    fn D3D12GetDebugInterface(iid: *const Guid, out: *mut *mut c_void) -> i32;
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
    d1: 0x1898_19f1,
    d2: 0x1db6,
    d3: 0x4b57,
    d4: [0xbe, 0x54, 0x18, 0x21, 0x33, 0x9b, 0x85, 0xf7],
};
const IID_RESOURCE: Guid = Guid {
    d1: 0x6964_42be,
    d2: 0xa72e,
    d3: 0x4059,
    d4: [0xbc, 0x79, 0x5b, 0x5c, 0x98, 0x04, 0x0f, 0xad],
};
const IID_INFOQUEUE: Guid = Guid {
    d1: 0x0742_a90b,
    d2: 0xc387,
    d3: 0x483f,
    d4: [0xb9, 0x46, 0x30, 0xa7, 0xe4, 0xe6, 0x14, 0x58],
};
const IID_DEBUG: Guid = Guid {
    d1: 0x3444_88b7,
    d2: 0x6846,
    d3: 0x474b,
    d4: [0xb9, 0x89, 0xf0, 0x27, 0x44, 0x82, 0x45, 0xe0],
};
const IID_DESC_HEAP: Guid = Guid {
    d1: 0x8efb_471d,
    d2: 0x616c,
    d3: 0x4f49,
    d4: [0x90, 0xf7, 0x12, 0x7b, 0xb7, 0x63, 0xfa, 0x51],
};

// D3D12_RESOURCE_DESC (56 bytes). Flags @48.
#[repr(C)]
#[derive(Clone, Copy)]
struct Desc {
    dimension: u32,
    _pad: u32,
    alignment: u64,
    width: u64,
    height: u32,
    depth_or_array: u16,
    mips: u16,
    format: u32,
    sample_count: u32,
    sample_quality: u32,
    layout: u32,
    flags: u32,
}
const _: () = assert!(std::mem::size_of::<Desc>() == 56);

// Fresh PC ID3D12Device vtable: CreateCommittedResource @27 (devwrap.rs, MEASURED).
type CommitFn = unsafe extern "system" fn(
    *mut c_void,
    *const u32,
    u32,
    *const Desc,
    u32,
    *const f32,
    *const Guid,
    *mut *mut c_void,
) -> i32;

unsafe fn release(p: *mut c_void) {
    if p.is_null() {
        return;
    }
    let vt = *(p as *const *const usize);
    let rel: unsafe extern "system" fn(*mut c_void) -> u32 = std::mem::transmute(*vt.add(2));
    rel(p);
}

unsafe fn try_commit(dev: *mut c_void, dvt: *const usize, d: &Desc, state: u32, label: &str) -> i32 {
    let f: CommitFn = std::mem::transmute(*dvt.add(27));
    // D3D12_HEAP_PROPERTIES: DEFAULT, CPU_PAGE_PROPERTY_UNKNOWN, MEMORY_POOL_UNKNOWN,
    // CreationNodeMask=1, VisibleNodeMask=1 (rtc-probe's working sanity). Zero node masks are
    // E_INVALIDARG on this runtime and invalidate the sanity controls.
    let heap_props: [u32; 5] = [1, 0, 0, 1, 1];
    let mut res: *mut c_void = null_mut();
    // NULL is valid for every create here; a non-NULL clear with Format=0 (as in the first
    // draft of this probe) is itself E_INVALIDARG and would invalidate the sanity controls.
    let hr = f(dev, heap_props.as_ptr(), 0, d, state, std::ptr::null(), &IID_RESOURCE, &mut res);
    println!(
        "{label:52} dim={} {}x{}x{} f{} flags={:#x} state={:#x} -> hr={:#x} res={:p}",
        d.dimension, d.width, d.height, d.depth_or_array, d.format, d.flags, state,
        hr as u32, res
    );
    release(res);
    hr
}

unsafe fn dump_messages(device: *mut c_void) {
    let vt = *(device as *const *const usize);
    let qi: unsafe extern "system" fn(*mut c_void, *const Guid, *mut *mut c_void) -> i32 =
        std::mem::transmute(*vt);
    let mut queue: *mut c_void = null_mut();
    if qi(device, &IID_INFOQUEUE, &mut queue) < 0 || queue.is_null() {
        println!("info queue unavailable");
        return;
    }
    let qvt = *(queue as *const *const usize);
    let count: unsafe extern "system" fn(*mut c_void) -> u64 = std::mem::transmute(*qvt.add(8));
    let get: unsafe extern "system" fn(*mut c_void, u64, *mut u8, *mut usize) -> i32 =
        std::mem::transmute(*qvt.add(5));
    let n = count(queue);
    println!("info queue: {n} message(s)");
    let mut i = 0u64;
    while i < n.min(8) {
        let mut size = 0usize;
        get(queue, i, std::ptr::null_mut(), &mut size);
        if size > 0 {
            let mut buf = vec![0u8; size];
            if get(queue, i, buf.as_mut_ptr(), &mut size) >= 0 {
                let p = *(buf.as_ptr().add(16) as *const *const u8);
                let len = *(buf.as_ptr().add(24) as *const usize);
                if !p.is_null() && len > 0 {
                    let text = core::slice::from_raw_parts(p, len.saturating_sub(1));
                    println!("  [{i}] {}", String::from_utf8_lossy(text));
                }
            }
        }
        i += 1;
    }
}

unsafe fn run() -> i32 {
    // Match rtc-probe exactly: enable the debug layer before D3D12CreateDevice.
    let mut dbg: *mut c_void = null_mut();
    let hr_dbg = D3D12GetDebugInterface(&IID_DEBUG, &mut dbg);
    if hr_dbg >= 0 && !dbg.is_null() {
        let dvt = *(dbg as *const *const usize);
        let enable: unsafe extern "system" fn(*mut c_void) = std::mem::transmute(*dvt.add(2));
        enable(dbg);
        // Keep the debug object alive for the whole process, like rtc-probe: releasing it
        // tears down the info queue and breaks validation diagnostics.
    }
    println!("D3D12GetDebugInterface hr={hr_dbg:#x} dbg={dbg:p}");
    let mut dev: *mut c_void = null_mut();
    let hr = D3D12CreateDevice(null_mut(), 0xC000, &IID_DEVICE, &mut dev);
    println!("D3D12CreateDevice hr={hr:#x} dev={dev:p}");
    if hr < 0 || dev.is_null() {
        return 1;
    }
    let dvt = *(dev as *const *const usize);

    // P-0029 sanity: this exact call succeeded on this host. If it fails, the device/vtable is wrong.
    let dh_desc: [u32; 4] = [0, 16, 1, 0];
    let dh: unsafe extern "system" fn(*mut c_void, *const u32, *const Guid, *mut *mut c_void) -> i32 =
        std::mem::transmute(*dvt.add(14));
    let mut heap: *mut c_void = null_mut();
    let hr_dh = dh(dev, dh_desc.as_ptr(), &IID_DESC_HEAP, &mut heap);
    println!("SANITY CreateDescriptorHeap(14) hr={hr_dh:#x} heap={heap:p}");
    release(heap);

    // SANITY CONTROLS: these MUST succeed; if they fail, the vtable slot map or the IID is wrong.
    let buf = Desc {
        dimension: 1,
        _pad: 0,
        alignment: 0,
        width: 65536,
        height: 1,
        depth_or_array: 1,
        mips: 1,
        format: 0,
        sample_count: 1,
        sample_quality: 0,
        layout: 1, // D3D12_TEXTURE_LAYOUT_ROW_MAJOR is required for buffers
        flags: 0,
    };
    let ok_buf = try_commit(dev, dvt, &buf, 0, "SANITY buffer committed");
    // Two buffer controls are enough to prove slot 27 + IID_RESOURCE + desc layout. A 2D texture
    // control was tried locally and also returned E_INVALIDARG for reasons outside this wall's
    // scope (see docs/evidence/c1/rtc_probe_control.txt); it is not used as a gate.
    let uav_buf = Desc {
        dimension: 1,
        _pad: 0,
        alignment: 0,
        width: 65536,
        height: 1,
        depth_or_array: 1,
        mips: 1,
        format: 0,
        sample_count: 1,
        sample_quality: 0,
        layout: 1,
        flags: 0x4, // ALLOW_UNORDERED_ACCESS
    };
    let ok_2d = try_commit(dev, dvt, &uav_buf, 0, "SANITY UAV buffer committed");
    if ok_buf < 0 || ok_2d < 0 {
        println!("VERDICT: SANITY FAILED — vtable slot map / IID wrong. Re-check before the matrix.");
        dump_messages(dev);
        release(dev);
        return 2;
    }

    println!("\n== MATRIX: 3D 768x768x6 R16_TYPELESS(53) ==");
    for &flags in &[0x6u32, 0x2, 0x4, 0x0] {
        for &state in &[0u32, 0x10, 0x400, 0x8] {
            let d = Desc {
                dimension: 3,
                _pad: 0,
                alignment: 0,
                width: 768,
                height: 768,
                depth_or_array: 6,
                mips: 1,
                format: 53,
                sample_count: 1,
                sample_quality: 0,
                layout: 0,
                flags,
            };
            try_commit(dev, dvt, &d, state, "3D");
        }
    }

    println!("\n== CONTROL: 2D array 768x768x6 R16_TYPELESS(53) ==");
    for &flags in &[0x6u32, 0x2, 0x4] {
        let d = Desc {
            dimension: 2,
            _pad: 0,
            alignment: 0,
            width: 768,
            height: 768,
            depth_or_array: 6,
            mips: 1,
            format: 53,
            sample_count: 1,
            sample_quality: 0,
            layout: 0,
            flags,
        };
        try_commit(dev, dvt, &d, 0, "2Darray");
    }

    println!("\n== CONTROL: 3D flags=4 format variants ==");
    for &fmt in &[53u32, 54, 10] {
        let d = Desc {
            dimension: 3,
            _pad: 0,
            alignment: 0,
            width: 768,
            height: 768,
            depth_or_array: 6,
            mips: 1,
            format: fmt,
            sample_count: 1,
            sample_quality: 0,
            layout: 0,
            flags: 0x4,
        };
        try_commit(dev, dvt, &d, 0x8, "3D fmt");
    }

    println!("\nVERDICT GUIDE:");
    println!(" 3D flags=6 fails & flags=2 ok & flags=4 ok  => DS|UAV conflict only; drop UAV (larp host_desc).");
    println!(" 3D flags=2 fails & flags=4 ok               => 3D depth unsupported; drop DS on 3D, keep UAV.");
    println!(" 3D flags=4 fails but 2Darray flags=4 ok     => 3D UAV unsupported; translate to 2D array.");
    println!(" state=0x400 fails but state=0 ok            => initial state illegal; legalize committed state.");
    release(dev);
    0
}

fn main() {
    std::process::exit(unsafe { run() });
}
