// J8-followup offline probe: why does PC CreatePlacedResource reject every
// dim=3 texture on our section heaps (in-game log: placed hr=0x80070057 ->
// committed fallback, thousands of times)? Matrix over layout and format on a
// plain committed heap. Slots are D3D12Core numbering (repo-measured):
// CreateHeap=28, CreatePlacedResource=29, CreateCommittedResource=27.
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
const IID_HEAP: Guid = Guid { d1: 0x6b3b_2502, d2: 0x6e51, d3: 0x45b3, d4: [0x90, 0xee, 0x98, 0x84, 0x26, 0x5e, 0x8d, 0xf3] };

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

fn main() {
    unsafe {
        let mut dev: *mut c_void = null_mut();
        let hr = D3D12CreateDevice(null_mut(), 0xC000, &IID_DEVICE, &mut dev);
        println!("device hr={hr:#x}");
        assert!(hr >= 0 && !dev.is_null());
        // Heap 512 MiB, DEFAULT, placement alignment default.
        let hd = HeapDesc { size: 0x2000_0000, typ: 1, cpu_page: 0, mem_pool: 0, creation_node: 1, visible_node: 1, alignment: 0x1_0000, flags: 0 };
        let create_heap: unsafe extern "system" fn(*mut c_void, *const HeapDesc, *const Guid, *mut *mut c_void) -> i32 = call(dev, 28);
        let mut heap: *mut c_void = null_mut();
        let hr = create_heap(dev, &hd, &IID_HEAP, &mut heap);
        println!("heap hr={hr:#x} p={heap:p}");
        assert!(hr >= 0 && !heap.is_null(), "heap create failed; probe invalid");

        let placed: unsafe extern "system" fn(*mut c_void, *mut c_void, u64, *const ResDesc, u32, *const c_void, *const Guid, *mut *mut c_void) -> i32 = call(dev, 29);
        let mut off: u64 = 0;
        let mut trial = |label: &str, d: &ResDesc, state: u32| {
            let mut res: *mut c_void = null_mut();
            let hr = placed(dev, heap, off, d, state, null_mut(), &IID_RESOURCE, &mut res);
            println!("{label}: hr={hr:#x} res={res:p} @off={off:#x}");
            if hr >= 0 {
                rel(res);
                off += 0x200_0000; // 32 MiB stride, stay inside the heap
            }
            hr
        };
        // Sanity: placed buffer must succeed (validates slot 29).
        let buf = ResDesc { dimension: 1, alignment: 0, width: 4096, height: 1, depth_or_array: 1, mip_levels: 1, format: 0, sample_count: 1, sample_quality: 0, layout: 1, flags: 0 };
        assert_eq!(trial("sanity placed buffer ROW_MAJOR", &buf, 0), 0, "slot 29 sanity failed");
        // Texture2D 2560x1440 R8G8B8A8_UNORM(28) across layouts.
        for (label, layout) in [("UNKNOWN", 0u32), ("ROW_MAJOR", 1), ("64KB_UNDEF_SWZ", 2), ("64KB_STD_SWZ", 3)] {
            let d = ResDesc { dimension: 3, alignment: 0, width: 2560, height: 1440, depth_or_array: 1, mip_levels: 1, format: 28, sample_count: 1, sample_quality: 0, layout, flags: 0 };
            trial(&format!("tex2d 2560x1440 fmt28 layout={label}"), &d, 0);
        }
        // The in-game shape: fmt42 2304x576 + fmt53 2048x2048, layout UNKNOWN and 64KB_STD.
        for (label, w, h, fmt, layout) in [
            ("2304x576 fmt42 UNKNOWN", 2304u64, 576u32, 42u32, 0u32),
            ("2304x576 fmt42 64KB_STD", 2304, 576, 42, 3),
            ("2048x2048 fmt53 UNKNOWN", 2048, 2048, 53, 0),
            ("2048x2048 fmt53 64KB_STD", 2048, 2048, 53, 3),
        ] {
            let d = ResDesc { dimension: 3, alignment: 0, width: w, height: h, depth_or_array: 1, mip_levels: 1, format: fmt, sample_count: 1, sample_quality: 0, layout, flags: 0 };
            trial(label, &d, 0);
        }
        rel(heap);
        rel(dev);
    }
}
