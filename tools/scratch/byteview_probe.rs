// J8 offline probe (reference byteviews.rs hypothesis): does plain
// CreateShaderResourceView for a buffer view ending past the buffer's first
// 4 GiB remove the device (DXGI_ERROR_INVALID_CALL) on this inbox runtime,
// and does ID3D12Device15::TryCreateShaderResourceView (slot 93) take it?
// Fresh device per case. Build: rustc -O tools/scratch/byteview_probe.rs -o tools/scratch/byteview_probe.exe
#![allow(non_snake_case, dead_code, improper_ctypes, unsafe_op_in_unsafe_fn)]

use std::ffi::c_void;
use std::ptr::null_mut;

#[link(name = "d3d12")]
unsafe extern "system" {
    fn D3D12CreateDevice(adapter: *mut c_void, min_fl: u32, iid: *const Guid, out: *mut *mut c_void) -> i32;
    fn D3D12GetDebugInterface(iid: *const Guid, out: *mut *mut c_void) -> i32;
}

const IID_DEBUG: Guid = Guid { d1: 0x3444_88b7, d2: 0x6846, d3: 0x474b, d4: [0xb9, 0x89, 0xf0, 0x27, 0x44, 0x82, 0x45, 0xe0] };
const IID_INFOQUEUE: Guid = Guid { d1: 0x0742_a90b, d2: 0xc387, d3: 0x483f, d4: [0xb9, 0x46, 0x30, 0xa7, 0xe4, 0xe6, 0x14, 0x58] };

static mut DBG_KEEP: *mut c_void = std::ptr::null_mut();

unsafe fn enable_debug_and_dump(dev: *mut c_void, tag: &str) {
    unsafe {
        let mut dbg: *mut c_void = std::ptr::null_mut();
        let hr = D3D12GetDebugInterface(&IID_DEBUG, &mut dbg);
        if hr >= 0 && !dbg.is_null() {
            let f: unsafe extern "system" fn(*mut c_void) = call(dbg, 3); // ID3D12Debug::EnableDebugLayer
            f(dbg);
            DBG_KEEP = dbg;
        }
        let _ = dev;
        println!("{tag}: debug enabled hr={hr:#x}");
    }
}

unsafe fn dump_infoqueue(dev: *mut c_void, tag: &str) {
    unsafe {
        let qi: unsafe extern "system" fn(*mut c_void, *const Guid, *mut *mut c_void) -> i32 = call(dev, 0);
        let mut q: *mut c_void = null_mut();
        if qi(dev, &IID_INFOQUEUE, &mut q) < 0 || q.is_null() {
            println!("{tag}: no infoqueue");
            return;
        }
        let count: unsafe extern "system" fn(*mut c_void) -> u64 = call(q, 8);
        let get: unsafe extern "system" fn(*mut c_void, u64, *mut u8, *mut usize) -> i32 = call(q, 5);
        let clear: unsafe extern "system" fn(*mut c_void) = call(q, 4);
        let n = count(q);
        println!("{tag}: infoqueue messages={n}");
        let mut i = 0u64;
        while i < n.min(6) {
            let mut size = 0usize;
            get(q, i, std::ptr::null_mut(), &mut size);
            if size > 0 {
                let mut buf = vec![0u8; size];
                if get(q, i, buf.as_mut_ptr(), &mut size) >= 0 {
                    let p = *(buf.as_ptr().add(16) as *const *const u8);
                    let len = *(buf.as_ptr().add(24) as *const usize);
                    if !p.is_null() && len > 0 {
                        let text = core::slice::from_raw_parts(p, len.saturating_sub(1));
                        println!("  [{i}] {}", String::from_utf8_lossy(text).replace('\n', " "));
                    }
                }
            }
            i += 1;
        }
        clear(q);
        rel(q);
    }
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
const IID_DHEAP: Guid = Guid { d1: 0x8efb_471d, d2: 0x616c, d3: 0x4f49, d4: [0x90, 0xf7, 0x12, 0x7b, 0xb7, 0x63, 0xfa, 0x51] };
const IID_DEVICE15: Guid = Guid { d1: 0x76cf_f76f, d2: 0x1e9b, d3: 0x4450, d4: [0x8c, 0xdc, 0x34, 0xf1, 0xaf, 0x78, 0x8e, 0x5b] };

unsafe fn call<T>(obj: *mut c_void, slot: usize) -> T {
    let vt = *(obj as *const *const usize);
    core::mem::transmute_copy(&*vt.add(slot))
}

unsafe fn rel(p: *mut c_void) {
    if p.is_null() {
        return;
    }
    let f: unsafe extern "system" fn(*mut c_void) -> u32 = call(p, 2);
    f(p);
}

unsafe fn get_gpu_handle(heap: *mut c_void) -> usize {
    let f: unsafe extern "system" fn(*mut c_void) -> usize = call(heap, 11);
    f(heap)
}

unsafe fn reason(dev: *mut c_void) -> i32 {
    let f: unsafe extern "system" fn(*mut c_void) -> i32 = call(dev, 37);
    f(dev)
}

#[repr(C)]
struct HeapDesc {
    size: u64,
    typ: i32,
    cpu_page: i32,
    mem_pool: i32,
    creation_node: u32,
    visible_node: u32,
    alignment: u64,
    flags: u32,
}

#[repr(C)]
struct ResDesc {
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

#[repr(C)]
struct SrvDesc {
    format: u32,
    dimension: u32,
    mapping: u32,
    _align_pad: u32, // union is 8-aligned: Buffer starts at 16
    first_element: u64, // UINT64 in current SDKs (D3D12_BUFFER_SRV)
    num_elements: u32,
    stride: u32,
    _pad: [u8; 4],
}
const _: () = assert!(std::mem::size_of::<SrvDesc>() == 40);

#[repr(C)]
struct SrvDescByte {
    format: u32,
    dimension: u32,
    mapping: u32,
    offset: u64,
    size: u64,
    stride: u32,
    flags: u32,
}

struct Ctx {
    dev: *mut c_void,
    buf: *mut c_void,
    heap_obj: *mut c_void,
    dheap: *mut c_void,
    handle: usize,
}

unsafe fn setup_sized(width: u64) -> Option<Ctx> {
    let mut dev: *mut c_void = null_mut();
    let hr = D3D12CreateDevice(null_mut(), 0xC000, &IID_DEVICE, &mut dev);
    if hr < 0 || dev.is_null() {
        println!("device create hr={hr:#x}");
        return None;
    }
    // OPTIONS22 (feature 65) via CheckFeatureSupport slot 13.
    let mut options = [0i32; 4];
    let funnel: unsafe extern "system" fn(*mut c_void, u32, *mut c_void, u32) -> i32 = call(dev, 13);
    let fhr = funnel(dev, 65, options.as_mut_ptr() as *mut c_void, 16);
    println!("OPTIONS22: hr={fhr:#x} CreateByteOffsetViewsSupported={} (all={options:?})", options[1]);
    // QI Device15.
    let qi: unsafe extern "system" fn(*mut c_void, *const Guid, *mut *mut c_void) -> i32 = call(dev, 0);
    let mut d15: *mut c_void = null_mut();
    let qhr = qi(dev, &IID_DEVICE15, &mut d15);
    println!("QI Device15 hr={qhr:#x} p={d15:p}");
    if !d15.is_null() {
        rel(d15);
    }
    // Committed buffer > 4 GiB (Width = 4 GiB + 128 KiB), DEFAULT heap.
    let desc = ResDesc {
        dimension: 1,
        alignment: 0,
        width,
        height: 1,
        depth_or_array: 1,
        mip_levels: 1,
        format: 0,
        sample_count: 1,
        sample_quality: 0,
        layout: 1,
        flags: 0,
    };
    let heap_props: [u32; 5] = [1, 0, 0, 1, 1];
    let create_buf: unsafe extern "system" fn(*mut c_void, *const u32, u32, *const ResDesc, u32, *const c_void, *const Guid, *mut *mut c_void) -> i32 = call(dev, 27);
    let mut buf: *mut c_void = null_mut();
    let hr = create_buf(dev, heap_props.as_ptr(), 1, &desc, 0, null_mut(), &IID_RESOURCE, &mut buf);
    println!("buffer width={width:#x} create hr={hr:#x} buf={buf:p}");
    if hr < 0 || buf.is_null() {
        rel(dev);
        return None;
    }
    // Descriptor heap CBV_SRV_UAV (type 0), 4 slots.
    let dh_desc: [u32; 4] = [0, 4, 0, 0];
    let create_dh: unsafe extern "system" fn(*mut c_void, *const u32, *const Guid, *mut *mut c_void) -> i32 = call(dev, 14);
    let mut dheap: *mut c_void = null_mut();
    println!("creating dheap...");
    let hr = create_dh(dev, dh_desc.as_ptr(), &IID_DHEAP, &mut dheap);
    println!("dheap hr={hr:#x} p={dheap:p}");
    if hr < 0 || dheap.is_null() {
        println!("dheap hr={hr:#x}");
        rel(buf);
        rel(dev);
        return None;
    }
    // PC D3D12Core GetCPUDescriptorHandleForHeapStart = slot 9, written through
    // a hidden out-param in rdx (repo heapwrap::call_slot, MEASURED in-game).
    let f: unsafe extern "system" fn(*mut c_void, *mut usize) -> usize = call(dheap, 9);
    let mut out: usize = 0;
    f(dheap, &mut out);
    let base = out;
    println!("get_cpu(slot9, hidden out) -> {base:#x}");
    // Identity probes: slot 11 as register-return (GetDesc?) and slot 10 hidden-out.
    unsafe {
        let f11: unsafe extern "system" fn(*mut c_void) -> u128 = call(dheap, 11);
        let v = f11(dheap);
        println!("slot11 as fn()->u128 = {v:#x}");
        let f10: unsafe extern "system" fn(*mut c_void, *mut usize) -> usize = call(dheap, 10);
        let mut o10: usize = 0;
        f10(dheap, &mut o10);
        println!("slot10 hidden-out -> {o10:#x}");
    }
    let inc_f: unsafe extern "system" fn(*mut c_void) -> u32 = call(dev, 15);
    let inc = inc_f(dev) as usize;
    println!("dheap base={base:#x} inc={inc}");
    Some(Ctx { dev, buf, heap_obj: null_mut(), dheap, handle: base + inc })
}

unsafe fn teardown(c: Ctx) {
    rel(c.dheap);
    rel(c.buf);
    rel(c.heap_obj);
    rel(c.dev);
}

unsafe fn setup() -> Option<Ctx> {
    setup_sized(0x1_0002_0000)
}

fn main() {
    unsafe {
        // Control variants on a SMALL buffer.
        enable_debug_and_dump(std::ptr::null_mut(), "dbg");
        for (label, slot, use_base, fmt, mapping) in [
            ("V1 SRV base+inc map0", 18usize, false, 2u32, 0u32),
            ("V2 SRV base map0", 18, true, 2, 0),
            ("V4 SRV base+inc map=0x1688", 18, false, 2, 0x1688),
            ("V5 SRV fmt0 map0x1688", 18, false, 0, 0x1688),
            ("V6 SRV fmt1(R32_TYPELESS) map0x1688", 18, false, 1, 0x1688),
        ] {
            if let Some(c) = setup_sized(4096) {
                let h = if use_base { c.handle - 32 } else { c.handle };
                let desc = SrvDesc { format: fmt, dimension: 1, mapping, _align_pad: 0, first_element: 0, num_elements: 16, stride: 0, _pad: [0; 4] };
                let f: unsafe extern "system" fn(*mut c_void, *mut c_void, *const SrvDesc, usize) = call(c.dev, slot);
                f(c.dev, c.buf, &desc, h);
                println!("{label} -> reason={:#x}", reason(c.dev) as u32);
                dump_infoqueue(c.dev, label);
                teardown(c);
            }
        }
        if let Some(c) = setup() {
            println!("CTRL reason after setup = {:#x}", reason(c.dev) as u32);
            let desc = SrvDesc { format: 41, dimension: 1, mapping: 0x1688, _align_pad: 0, first_element: 0, num_elements: 16, stride: 0, _pad: [0; 4] };
            let f: unsafe extern "system" fn(*mut c_void, *mut c_void, *const SrvDesc, usize) = call(c.dev, 18);
            f(c.dev, c.buf, &desc, c.handle);
            println!("CTRL tiny SRV FE=0 -> reason={:#x}", reason(c.dev) as u32);
            teardown(c);
        }
        // Boundary scan (fresh device each): end-exclusive byte values.
        for (label, fe, num) in [
            ("end=0x80000000", 0x1FFF_FFF0u32, 16u32),
            ("end=0xFFFF0000", 0x3FFF_CFF0u32, 16u32),
            ("end=0xFFFFF000", 0x3FFF_FBF0u32, 16u32),
            ("end=0xFFFFF800", 0x3FFF_FDF0u32, 16u32),
            ("end=0xFFFFFF00", 0x3FFF_FEF0u32, 16u32),
            ("end=0xFFFFFFC0", 0x3FFF_FFB0u32, 16u32),
            ("end=0xFFFFFFE0", 0x3FFF_FFC0u32, 16u32),
            ("end=0x100000000", 0x3FFF_FFE0u32, 16u32),
        ] {
            if let Some(c) = setup() {
                let desc = SrvDesc { format: 41, dimension: 1, mapping: 0x1688, _align_pad: 0, first_element: fe as u64, num_elements: num, stride: 0, _pad: [0; 4] };
                let f: unsafe extern "system" fn(*mut c_void, *mut c_void, *const SrvDesc, usize) = call(c.dev, 18);
                f(c.dev, c.buf, &desc, c.handle);
                println!("{label} FE={fe:#x} -> reason={:#x}", reason(c.dev) as u32);
                teardown(c);
            }
        }
        // Case A: plain SRV ending at 0x1_0000_0000.
        if let Some(c) = setup() {
            let desc = SrvDesc { format: 41, dimension: 1, mapping: 0x1688, _align_pad: 0, first_element: 0x3FFF_FFE0, num_elements: 16, stride: 0, _pad: [0; 4] };
            let f: unsafe extern "system" fn(*mut c_void, *mut c_void, *const SrvDesc, usize) = call(c.dev, 18);
            f(c.dev, c.buf, &desc, c.handle);
            println!("A plain SRV end=0x100000000 -> reason={:#x}", reason(c.dev) as u32);
            teardown(c);
        }
        // Case B: plain SRV ending at 0xFFFFFFF0 (reference: device removed INVALID_CALL).
        if let Some(c) = setup() {
            let desc = SrvDesc { format: 41, dimension: 1, mapping: 0x1688, _align_pad: 0, first_element: 0x3FFF_FFEC, num_elements: 16, stride: 0, _pad: [0; 4] };
            let f: unsafe extern "system" fn(*mut c_void, *mut c_void, *const SrvDesc, usize) = call(c.dev, 18);
            f(c.dev, c.buf, &desc, c.handle);
            println!("B plain SRV end=0xFFFFFFF0 -> reason={:#x}", reason(c.dev) as u32);
            teardown(c);
        }
        // Case C: TryCreate byte-offset view entirely past 4 GiB.
        if let Some(c) = setup() {
            let qi: unsafe extern "system" fn(*mut c_void, *const Guid, *mut *mut c_void) -> i32 = call(c.dev, 0);
            let mut d15: *mut c_void = null_mut();
            let qhr = qi(c.dev, &IID_DEVICE15, &mut d15);
            if qhr < 0 || d15.is_null() {
                println!("C no Device15 (hr={qhr:#x})");
            } else {
                let desc = SrvDescByte { format: 41, dimension: 12, mapping: 0, offset: 0x1_0000_0000, size: 0x1_0000, stride: 0, flags: 0 };
                let f: unsafe extern "system" fn(*mut c_void, *mut c_void, *const SrvDescByte, usize) -> i32 = call(d15, 93);
                let hr = f(d15, c.buf, &desc, c.handle);
                println!("C TryCreateSRV byte-offset@4GiB hr={hr:#x} -> reason={:#x}", reason(c.dev) as u32);
                rel(d15);
            }
            teardown(c);
        }
    }
}
