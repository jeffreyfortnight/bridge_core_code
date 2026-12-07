// P-0038: standalone probe of PC `ID3D12Device3::OpenExistingHeapFromAddress` behaviour.
// Answers one question with measurement instead of a guess: which VirtualAlloc shapes does the
// PC runtime accept as an "existing heap", and what HRESULT does it give for the shapes the title
// actually produces (a small placed buffer inside a multi-GB MEM_PRIVATE region)?
// No game, no proxy, read-only (it allocates its own memory and frees it).
//
// Build: rustc -O tools/scratch/addr_heap_probe.rs -o addr_heap_probe.exe
// Run:   .\addr_heap_probe.exe
#![allow(non_snake_case, dead_code, improper_ctypes, unsafe_op_in_unsafe_fn)]

use std::ffi::c_void;
use std::ptr::null_mut;

#[link(name = "d3d12")]
unsafe extern "system" {
    fn D3D12CreateDevice(adapter: *mut c_void, min_feature_level: u32, iid: *const Guid, out: *mut *mut c_void) -> i32;
}
#[link(name = "kernel32")]
unsafe extern "system" {
    fn VirtualAlloc(base: *mut c_void, size: usize, ty: u32, protect: u32) -> *mut c_void;
    fn VirtualFree(base: *mut c_void, size: usize, ty: u32) -> i32;
    fn VirtualQuery(a: *const c_void, b: *mut u8, l: usize) -> usize;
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
const IID_DEVICE3: Guid = Guid { d1: 0x81da_dc15, d2: 0x2bad, d3: 0x4392, d4: [0x93, 0xc5, 0x10, 0x13, 0x45, 0xc4, 0xaa, 0x98] };
const IID_HEAP: Guid = Guid { d1: 0x6b3b_2502, d2: 0x6e51, d3: 0x45b3, d4: [0x90, 0xee, 0x98, 0x84, 0x26, 0x5e, 0x8d, 0xf3] };

const MEM_COMMIT: u32 = 0x1000;
const MEM_RESERVE: u32 = 0x2000;
const MEM_RELEASE: u32 = 0x8000;
const PAGE_READWRITE: u32 = 0x04;
const SLOT_OPEN_ADDR: usize = 48;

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

type QiFn = unsafe extern "system" fn(*mut c_void, *const Guid, *mut *mut c_void) -> i32;
type OpenFn = unsafe extern "system" fn(*mut c_void, *const c_void, *const Guid, *mut *mut c_void) -> i32;

unsafe fn describe(p: usize) -> String {
    let mut m: Mbi = std::mem::zeroed();
    if VirtualQuery(p as *const c_void, &mut m as *mut Mbi as *mut u8, 48) == 0 {
        return "unmapped".into();
    }
    format!(
        "alloc={:#x} region={:#x} state={:#x} type={:#x} prot={:#x}",
        m.alloc, m.size, m.state, m.ty, m.prot
    )
}

unsafe fn try_open(dev3: *mut c_void, addr: usize, label: &str) {
    let vt = *(dev3 as *const *const usize);
    let open: OpenFn = std::mem::transmute(*vt.add(SLOT_OPEN_ADDR));
    let mut heap: *mut c_void = null_mut();
    let hr = open(dev3, addr as *const c_void, &IID_HEAP, &mut heap);
    println!("  {label:<46} addr={addr:#x} hr={hr:#x} heap={heap:p}");
    if !heap.is_null() {
        // release the heap so later probes are not affected by its budget
        let hvt = *(heap as *const *const usize);
        let rel: unsafe extern "system" fn(*mut c_void) -> u32 = std::mem::transmute(*hvt.add(2));
        rel(heap);
    }
}

unsafe fn run() -> i32 {
    let mut dev: *mut c_void = null_mut();
    let hr = D3D12CreateDevice(null_mut(), 0xC000, &IID_DEVICE, &mut dev);
    println!("D3D12CreateDevice hr={hr:#x} dev={dev:p}");
    if hr < 0 || dev.is_null() {
        return 1;
    }
    let dvt = *(dev as *const *const usize);
    let qi: QiFn = std::mem::transmute(*dvt);
    let mut dev3: *mut c_void = null_mut();
    let hr3 = qi(dev, &IID_DEVICE3, &mut dev3);
    println!("QI(ID3D12Device3) hr={hr3:#x} dev3={dev3:p}");
    if hr3 < 0 || dev3.is_null() {
        return 2;
    }

    // A) one VirtualAlloc per size: MEM_RESERVE|MEM_COMMIT, PAGE_READWRITE.
    for mb in [0u64, 1, 16, 256, 1024, 2305] {
        let size = if mb == 0 { 0x8000usize } else { (mb as usize) << 20 };
        let p = VirtualAlloc(null_mut(), size, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE) as usize;
        println!("\nA size={size:#x} ({mb} MiB) at {p:#x}  [{}]", describe(p));
        if p != 0 {
            try_open(dev3, p, "open at allocation base");
            try_open(dev3, p + 0x1c20, "open at base+0x1c20 (title's offset)");
            VirtualFree(p as *mut c_void, 0, MEM_RELEASE);
        }
    }

    // B) reserve 3 GiB, commit only the first 2.3 GiB (the shape a sub-allocating pool produces).
    let total = 3usize << 30;
    let part = 2305usize << 20;
    let p = VirtualAlloc(null_mut(), total, MEM_RESERVE, PAGE_READWRITE) as usize;
    println!("\nB reserve {total:#x} at {p:#x}");
    if p != 0 {
        let c = VirtualAlloc(p as *mut c_void, part, MEM_COMMIT, PAGE_READWRITE) as usize;
        println!("  commit {part:#x} -> {c:#x} [{}]", describe(p));
        try_open(dev3, p, "open at reservation base (part committed)");
        try_open(dev3, p + 0x1c20, "open at base+0x1c20 (part committed)");
        VirtualFree(p as *mut c_void, 0, MEM_RELEASE);
    }

    // C) reserve 3 GiB, commit a window in the MIDDLE (base page stays reserved only).
    let p = VirtualAlloc(null_mut(), total, MEM_RESERVE, PAGE_READWRITE) as usize;
    println!("\nC reserve {total:#x} at {p:#x}, commit a middle window");
    if p != 0 {
        let off = 0x4000_0000usize;
        let c = VirtualAlloc((p + off) as *mut c_void, part, MEM_COMMIT, PAGE_READWRITE) as usize;
        println!("  commit at +{off:#x} -> {c:#x} [{}]", describe(p + off));
        try_open(dev3, p, "open at reservation base (base NOT committed)");
        try_open(dev3, p + off, "open at committed window base");
        VirtualFree(p as *mut c_void, 0, MEM_RELEASE);
    }

    // D) the size of the whole thing vs. only the sub-range: does the runtime use the reservation
    //    or the committed region? Compare the same VA queried after a 2.3 GiB commit.
    let p = VirtualAlloc(null_mut(), part, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE) as usize;
    println!("\nD exact 2305 MiB single VirtualAlloc at {p:#x} [{}]", describe(p));
    if p != 0 {
        try_open(dev3, p, "open exact-size allocation");
        VirtualFree(p as *mut c_void, 0, MEM_RELEASE);
    }

    // E) budget: keep a 1.75 GiB heap alive, then ask for 2.3 GiB (the game's #34..#38 sequence).
    let small = VirtualAlloc(null_mut(), 1795usize << 20, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE) as usize;
    let big = VirtualAlloc(null_mut(), 2305usize << 20, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE) as usize;
    println!("\nE budget test small={small:#x} big={big:#x}");
    if small != 0 && big != 0 {
        let vt = *(dev3 as *const *const usize);
        let open: OpenFn = std::mem::transmute(*vt.add(SLOT_OPEN_ADDR));
        let mut h1: *mut c_void = null_mut();
        let hr1 = open(dev3, small as *const c_void, &IID_HEAP, &mut h1);
        println!("  open 1.75 GiB (kept alive) hr={hr1:#x} heap={h1:p}");
        try_open(dev3, big, "open 2.3 GiB while 1.75 GiB is alive");
        try_open(dev3, big, "open 2.3 GiB a second time (dedupe?)");
        try_open(dev3, small, "re-open the same 1.75 GiB address (dedupe?)");
        if !h1.is_null() {
            let hvt = *(h1 as *const *const usize);
            let rel: unsafe extern "system" fn(*mut c_void) -> u32 = std::mem::transmute(*hvt.add(2));
            rel(h1);
        }
    }
    // F) does the heap DESC (size / alignment / flags) change when the same base is opened at
    //    different committed sizes? The game does exactly this as its pool grows, and our cache
    //    reuses a heap opened at an older size.
    let total = 3usize << 30;
    let p = VirtualAlloc(null_mut(), total, MEM_RESERVE, PAGE_READWRITE) as usize;
    println!("\nF grow-in-place base={p:#x} reserve={total:#x}");
    if p != 0 {
        let vt = *(dev3 as *const *const usize);
        let open: OpenFn = std::mem::transmute(*vt.add(SLOT_OPEN_ADDR));
        for (i, mb) in [1795usize, 1925, 2305].iter().enumerate() {
            let want = mb << 20;
            let c = VirtualAlloc(p as *mut c_void, want, MEM_COMMIT, PAGE_READWRITE) as usize;
            println!("  commit up to {mb} MiB -> {c:#x} [{}]", describe(p));
            let mut heap: *mut c_void = null_mut();
            let hr = open(dev3, p as *const c_void, &IID_HEAP, &mut heap);
            if hr < 0 || heap.is_null() {
                println!("    open#{i} hr={hr:#x} heap=NULL");
                continue;
            }
            let hvt = *(heap as *const *const usize);
            let get_desc: unsafe extern "system" fn(*mut c_void, *mut u8) =
                std::mem::transmute(*hvt.add(8));
            let mut w = [0u64; 6];
            get_desc(heap, w.as_mut_ptr() as *mut u8);
            println!(
                "    open#{i} heap={heap:p} desc size={:#x} align={:#x} flags={:#x}",
                w[0], w[4], w[5] as u32
            );
            // keep every heap alive so the later opens see the same conditions as the game
        }
        VirtualFree(p as *mut c_void, 0, MEM_RELEASE);
    }
    // G) does AddRef actually keep a heap alive after the creator's reference is dropped?
    //    This is the exact question P-0042 depends on.
    let p = VirtualAlloc(null_mut(), 1795usize << 20, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE) as usize;
    println!("\nG refcount base={p:#x} [{}]", describe(p));
    if p != 0 {
        let vt = *(dev3 as *const *const usize);
        let open: OpenFn = std::mem::transmute(*vt.add(SLOT_OPEN_ADDR));
        let mut heap: *mut c_void = null_mut();
        let hr = open(dev3, p as *const c_void, &IID_HEAP, &mut heap);
        println!("  open hr={hr:#x} heap={heap:p}");
        if hr >= 0 && !heap.is_null() {
            let hvt = *(heap as *const *const usize);
            let get_desc: unsafe extern "system" fn(*mut c_void, *mut u8) = std::mem::transmute(*hvt.add(8));
            let add: unsafe extern "system" fn(*mut c_void) -> u32 = std::mem::transmute(*hvt.add(1));
            let rel: unsafe extern "system" fn(*mut c_void) -> u32 = std::mem::transmute(*hvt.add(2));
            let mut w = [0u64; 6];
            get_desc(heap, w.as_mut_ptr() as *mut u8);
            println!("  before: size={:#x} flags={:#x}", w[0], w[5] as u32);
            let n1 = add(heap);
            println!("  addref -> refs={n1}");
            let n2 = rel(heap);
            println!("  release -> refs={n2}   (1 = the cache still owns it)");
            let mut w2 = [0u64; 6];
            get_desc(heap, w2.as_mut_ptr() as *mut u8);
            println!("  after addref+release: size={:#x} flags={:#x} SAME={}", w2[0], w2[5] as u32, w2[0] == w[0]);
            // the game's shape: open the same base twice -> is it the same object?
            let mut heap2: *mut c_void = null_mut();
            let hr2 = open(dev3, p as *const c_void, &IID_HEAP, &mut heap2);
            println!("  second open hr={hr2:#x} heap={heap2:p} same_object={}", heap2 == heap);
            if !heap2.is_null() {
                let mut w3 = [0u64; 6];
                get_desc(heap2, w3.as_mut_ptr() as *mut u8);
                println!("  second desc size={:#x}", w3[0]);
                rel(heap2);
                let mut w4 = [0u64; 6];
                get_desc(heap, w4.as_mut_ptr() as *mut u8);
                println!("  after releasing the second: first still size={:#x} alive={}", w4[0], w4[0] == w[0]);
            }
        }
        VirtualFree(p as *mut c_void, 0, MEM_RELEASE);
    }
    if small != 0 {
        VirtualFree(small as *mut c_void, 0, MEM_RELEASE);
    }
    if big != 0 {
        VirtualFree(big as *mut c_void, 0, MEM_RELEASE);
    }
    0
}

#[link(name = "dxgi")]
unsafe extern "system" {
    fn CreateDXGIFactory1(iid: *const Guid, out: *mut *mut c_void) -> i32;
}

const IID_FACTORY1: Guid = Guid { d1: 0x770a_a8e6, d2: 0xe8d8, d3: 0x4bd0, d4: [0xa5, 0xcc, 0x2b, 0x99, 0x2e, 0x3c, 0x92, 0x50] };
const IID_ADAPTER: Guid = Guid { d1: 0x2411_e33a, d2: 0x2627, d3: 0x487d, d4: [0xaa, 0x44, 0x45, 0x8c, 0x0b, 0x4e, 0x9d, 0x0e] };

#[repr(C)]
struct AdapterDesc {
    description: [u16; 128],
    vendor: u32,
    device: u32,
    sub_sys: u32,
    revision: u32,
    dedicated_video: usize,
    dedicated_system: usize,
    shared_system: usize,
    luid: [u8; 8],
    flags: u32,
    dedicated_video_memory: usize,
    dedicated_system_memory: usize,
    shared_system_memory: usize,
}

unsafe fn adapter_report() {
    let mut f: *mut c_void = null_mut();
    let hr = CreateDXGIFactory1(&IID_FACTORY1, &mut f);
    println!("CreateDXGIFactory1 hr={hr:#x}");
    if hr < 0 || f.is_null() {
        return;
    }
    let fvt = *(f as *const *const usize);
    // IDXGIFactory::EnumAdapters = slot 7
    let enum_adapters: unsafe extern "system" fn(*mut c_void, u32, *mut *mut c_void) -> i32 =
        std::mem::transmute(*fvt.add(7));
    let mut a: *mut c_void = null_mut();
    let hr2 = enum_adapters(f, 0, &mut a);
    println!("EnumAdapters(0) hr={hr2:#x}");
    if hr2 < 0 || a.is_null() {
        return;
    }
    let avt = *(a as *const *const usize);
    let qi: QiFn = std::mem::transmute(*avt);
    let mut a1: *mut c_void = null_mut();
    if qi(a, &IID_ADAPTER, &mut a1) >= 0 && !a1.is_null() {
        let a1vt = *(a1 as *const *const usize);
        // IDXGIAdapter::GetDesc = slot 8 (IDXGIObject 3 + EnumOutputs/GetDesc/CheckInterfaceSupport)
        let get_desc: unsafe extern "system" fn(*mut c_void, *mut AdapterDesc) -> i32 = std::mem::transmute(*a1vt.add(8));
        let mut d: AdapterDesc = std::mem::zeroed();
        let hr3 = get_desc(a1, &mut d);
        let name = String::from_utf16_lossy(&d.description[..d.description.iter().position(|&c| c == 0).unwrap_or(0)]);
        println!(
            "ADAPTER name={name:?} vendor={:#x} device={:#x} dedicated_video={} MiB shared={} MiB budget_hint_dedicated={} MiB hr={hr3:#x}",
            d.vendor, d.device, d.dedicated_video >> 20, d.shared_system >> 20, d.dedicated_video_memory >> 20
        );
    }
}

fn main() {
    unsafe {
        adapter_report();
        std::process::exit(run())
    }
}
