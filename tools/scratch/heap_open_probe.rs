// D1: controlled PC probe for ID3D12Device3::OpenExistingHeapFromAddress.
// No game, no proxy. Read-only against the real PC device (system32 d3d12.dll).
//
// The C2 version of this probe called vtable slot 87 — that is the CONSOLE slot from our
// table_map, not the PC one. A PC ID3D12Device3 vtable has ~50 entries, so slot 87 read past
// the table and returned garbage (0xc200); its "a reserved region cannot be opened at all"
// verdict was an artifact of that bug, not a measurement. This version calls the PC slot.
//
// d3d12.h vtable arithmetic (ID3D12Device3 inherits the whole chain):
//   IUnknown 3 (0..2) + ID3D12Object 4 (3..6) + ID3D12Device 37 (7..43)
//   + ID3D12Device1 3 (44..46) + ID3D12Device2 1 (47) + ID3D12Device3[0] = 48.
// Production code agrees: devwrap.rs PC_OPEN_EXISTING_HEAP_FROM_ADDRESS = 48.
//
// Build: rustc -O tools/scratch/heap_open_probe.rs -o heap_open_probe.exe
// Run:   .\heap_open_probe.exe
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
    fn VirtualQuery(addr: *const c_void, mbi: *mut Mbi, len: usize) -> usize;
    fn GetLastError() -> u32;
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
const PAGE_NOACCESS: u32 = 0x01;
const REGION: usize = 64 * 1024 * 1024;
const WINDOW: usize = 64 * 1024;
const OFFSET: usize = 32 * 1024 * 1024;

/// `_MEMORY_BASIC_INFORMATION` on x64 is 48 bytes (PartitionId sits in the padding).
#[repr(C)]
struct Mbi {
    base_address: *mut c_void,
    allocation_base: *mut c_void,
    allocation_protect: u32,
    partition_id: u16,
    _pad: u16,
    region_size: usize,
    state: u32,
    protect: u32,
    type_: u32,
}
const _: () = assert!(std::mem::size_of::<Mbi>() == 48);

type QiFn = unsafe extern "system" fn(*mut c_void, *const Guid, *mut *mut c_void) -> i32;
type OpenFn = unsafe extern "system" fn(*mut c_void, *const c_void, *const Guid, *mut *mut c_void) -> i32;

unsafe fn release(p: *mut c_void) {
    if p.is_null() { return; }
    let vt = *(p as *const *const usize);
    let rel: unsafe extern "system" fn(*mut c_void) -> u32 = std::mem::transmute(*vt.add(2));
    rel(p);
}

unsafe fn dump_mbi(label: &str, addr: *const c_void) {
    let mut m: Mbi = std::mem::zeroed();
    let n = VirtualQuery(addr, &mut m, std::mem::size_of::<Mbi>());
    if n == 0 {
        println!("  {label:22} VirtualQuery FAILED err={}", GetLastError());
        return;
    }
    println!(
        "  {label:22} base={:p} alloc_base={:p} state={:#x} protect={:#x} type={:#x} region={:#x}",
        m.base_address, m.allocation_base, m.state, m.protect, m.type_, m.region_size
    );
}

/// One matrix cell: reserve a fresh 64 MiB region, apply the commit shape, open it as a PC heap.
/// Returns the HRESULT so the caller can summarise the verdict.
unsafe fn try_open(dev3: *mut c_void, open: OpenFn, label: &str, commit: &str) -> i32 {
    println!("\n== {label} ==");
    let base = VirtualAlloc(null_mut(), REGION, MEM_RESERVE, PAGE_READWRITE);
    if base.is_null() {
        println!("  reserve FAILED err={}", GetLastError());
        return -1;
    }
    match commit {
        "none" => {}
        "base" => {
            let r = VirtualAlloc(base, WINDOW, MEM_COMMIT, PAGE_READWRITE);
            println!("  commit base 64K        -> {r:p} err={}", GetLastError());
        }
        "window" => {
            let va = base.add(OFFSET);
            let r = VirtualAlloc(va, WINDOW, MEM_COMMIT, PAGE_READWRITE);
            println!("  commit window @32M     -> {r:p} err={}", GetLastError());
        }
        "full" => {
            let r = VirtualAlloc(base, REGION, MEM_COMMIT, PAGE_READWRITE);
            println!("  commit full region     -> {r:p} err={}", GetLastError());
        }
        _ => {}
    }
    dump_mbi("MBI at base", base as *const c_void);
    dump_mbi("MBI at +32M", base.add(OFFSET) as *const c_void);

    let mut heap: *mut c_void = null_mut();
    let hr = open(dev3, base, &IID_HEAP, &mut heap);
    let gle = GetLastError();
    println!(
        "  OpenExistingHeapFromAddress(base) hr={:#x} (i32={}) heap={heap:p} gle={gle}",
        hr as u32, hr
    );
    if !heap.is_null() {
        dump_mbi("MBI after open", base as *const c_void);
        release(heap);
    }
    VirtualFree(base, 0, MEM_RELEASE);
    hr
}

unsafe fn run() -> i32 {
    let mut dbg: *mut c_void = null_mut();
    let hr_dbg = D3D12GetDebugInterface(&IID_DEBUG, &mut dbg);
    if hr_dbg >= 0 && !dbg.is_null() {
        let vt = *(dbg as *const *const usize);
        // ID3D12Debug: IUnknown 3 (0..2), EnableDebugLayer = 3. (The C2 probe called slot 2,
        // which is Release — it freed the debug object instead of enabling the layer.)
        let enable: unsafe extern "system" fn(*mut c_void) = std::mem::transmute(*vt.add(3));
        enable(dbg);
        println!("D3D12GetDebugInterface hr={hr_dbg:#x}; EnableDebugLayer(slot 3) called");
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
    const PC_SLOT_OPEN_EXISTING_HEAP: usize = 48;
    let open: OpenFn = std::mem::transmute(*v3.add(PC_SLOT_OPEN_EXISTING_HEAP));
    println!("PC slot {PC_SLOT_OPEN_EXISTING_HEAP} fn={:p} (console slot 87 is NOT used)", open as *const c_void);

    // SANITY: one-call reserve+commit of a private PAGE_READWRITE region. This MUST return S_OK.
    // If it does not, the slot is still wrong and no matrix cell below means anything.
    println!("\n== SANITY: MEM_RESERVE|MEM_COMMIT one call, PAGE_READWRITE ==");
    let sanity_base = VirtualAlloc(null_mut(), REGION, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    if sanity_base.is_null() {
        println!("SANITY alloc FAILED err={}", GetLastError());
        return 3;
    }
    dump_mbi("MBI at base", sanity_base as *const c_void);
    let mut sanity_heap: *mut c_void = null_mut();
    let hr_sanity = open(dev3, sanity_base, &IID_HEAP, &mut sanity_heap);
    println!(
        "SANITY open hr={:#x} (i32={}) heap={sanity_heap:p} gle={}",
        hr_sanity as u32, hr_sanity, GetLastError()
    );
    release(sanity_heap);
    VirtualFree(sanity_base, 0, MEM_RELEASE);
    if hr_sanity < 0 {
        println!("VERDICT: SANITY FAILED — PC slot 48 is still wrong. Stop; calibrate against devwrap.rs.");
        release(dev3);
        release(dev);
        return 4;
    }

    let hr_reserve = try_open(dev3, open, "1. RESERVE only (protect=noaccess)", "none");
    let hr_base = try_open(dev3, open, "2. RESERVE + commit 64K at base", "base");
    let hr_window = try_open(dev3, open, "3. RESERVE + commit 64K at +32M", "window");
    let hr_full = try_open(dev3, open, "4. RESERVE + commit FULL region", "full");

    println!("\n== MATRIX RESULT ==");
    println!(" sanity one-call commit : {:#x}", hr_sanity as u32);
    println!(" reserve only           : {:#x}", hr_reserve as u32);
    println!(" commit 64K at base     : {:#x}", hr_base as u32);
    println!(" commit 64K at +32M     : {:#x}", hr_window as u32);
    println!(" commit full region     : {:#x}", hr_full as u32);
    println!("\nVERDICT GUIDE:");
    println!(" sanity S_OK + full-region S_OK + reserve fails => open needs the WHOLE region committed;");
    println!("   a 64 KiB window is not enough. (HYPOTHESIS confirmed/refuted by the rows above.)");

    release(dev3);
    release(dev);
    0
}

fn main() { std::process::exit(unsafe { run() }); }
