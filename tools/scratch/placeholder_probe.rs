// J9 offline probe: which VirtualFree form releases a multi-page
// MapViewOfFile3 placeholder view (whole-view and interior-page) while
// preserving the placeholder? Mirrors phys_map's failing remap sequence.
// Build: rustc -O tools/scratch/placeholder_probe.rs -o tools/scratch/placeholder_probe.exe
#![allow(non_snake_case, dead_code, improper_ctypes, unsafe_op_in_unsafe_fn)]

use std::ffi::c_void;

#[link(name = "kernel32")]
unsafe extern "system" {
    fn VirtualFree(addr: *mut c_void, size: usize, free_type: u32) -> i32;
    fn VirtualQuery(addr: *const c_void, buf: *mut u8, len: usize) -> usize;
    fn GetLastError() -> u32;
    fn GetCurrentProcess() -> isize;
    fn CreateFileMappingW(file: isize, attrs: *mut c_void, protect: u32, max_hi: u32, max_lo: u32, name: *const u16) -> *mut c_void;
    fn UnmapViewOfFile(addr: *const c_void) -> i32;
    fn GetModuleHandleW(name: *const u16) -> *mut c_void;
    fn GetProcAddress(module: *mut c_void, name: *const u8) -> *mut c_void;
}

type VirtualAlloc2Fn = unsafe extern "system" fn(isize, *mut c_void, usize, u32, u32, *const c_void, u32) -> *mut c_void;
type MapViewOfFile3Fn = unsafe extern "system" fn(*mut c_void, isize, *mut c_void, u64, usize, u32, u32, *const c_void, u32) -> *mut c_void;

unsafe fn kernel32() -> *mut c_void {
    // Repo-measured: VirtualAlloc2/MapViewOfFile3 live in kernelbase.dll here.
    let name: Vec<u16> = "kernelbase.dll".encode_utf16().chain(std::iter::once(0)).collect();
    let m = GetModuleHandleW(name.as_ptr());
    if !m.is_null() {
        return m;
    }
    let name: Vec<u16> = "kernel32.dll".encode_utf16().chain(std::iter::once(0)).collect();
    GetModuleHandleW(name.as_ptr())
}

unsafe fn virtual_alloc2() -> VirtualAlloc2Fn {
    core::mem::transmute(GetProcAddress(kernel32(), b"VirtualAlloc2\0".as_ptr()))
}

unsafe fn map_view_of_file3() -> MapViewOfFile3Fn {
    core::mem::transmute(GetProcAddress(kernel32(), b"MapViewOfFile3\0".as_ptr()))
}

const MEM_RESERVE: u32 = 0x2000;
const MEM_RELEASE: u32 = 0x8000;
const MEM_RESERVE_PLACEHOLDER: u32 = 0x40000;
const MEM_REPLACE_PLACEHOLDER: u32 = 0x4000;
const MEM_PRESERVE_PLACEHOLDER: u32 = 0x2;
const PAGE_NOACCESS: u32 = 0x01;
const PAGE_READWRITE: u32 = 0x04;
const PAGE: usize = 0x10000;

#[repr(C)]
struct Mbi {
    base: usize,
    alloc_base: usize,
    alloc_protect: u32,
    partition_id: u16,
    _pad1: u16,
    region_size: usize,
    state: u32,
    protect: u32,
    ty: u32,
    _pad2: u32,
}

unsafe fn qstate(addr: usize) -> (u32, usize, usize) {
    let mut mbi = Mbi { base: 0, alloc_base: 0, alloc_protect: 0, partition_id: 0, _pad1: 0, region_size: 0, state: 0, protect: 0, ty: 0, _pad2: 0 };
    let got = VirtualQuery(addr as *const c_void, &mut mbi as *mut Mbi as *mut u8, core::mem::size_of::<Mbi>());
    if got == 0 {
        (0, 0, 0)
    } else {
        (mbi.state, mbi.alloc_base, mbi.region_size)
    }
}

unsafe fn setup() -> (*mut c_void, *mut c_void, *mut c_void) {
    eprintln!("setup: resolving VirtualAlloc2/MapViewOfFile3");
    let kh = kernel32();
    eprintln!("setup: kernel32 handle={kh:p} gle={}", GetLastError());
    let va2 = virtual_alloc2();
    let mv3 = map_view_of_file3();
    eprintln!("setup: va2={va2:p} mv3={mv3:p} gle={}", GetLastError());
    // Placeholder reservation 4 MiB.
    let ph = va2(-1, std::ptr::null_mut(), 0x40_0000, MEM_RESERVE | MEM_RESERVE_PLACEHOLDER, PAGE_NOACCESS, std::ptr::null(), 0);
    eprintln!("setup: placeholder={ph:p} gle={}", GetLastError());
    assert!(!ph.is_null(), "placeholder reserve failed gle={}", GetLastError());
    // Section 4 MiB.
    let sec = CreateFileMappingW(-1, std::ptr::null_mut(), 0x04, 0, 0x40_0000, std::ptr::null());
    eprintln!("setup: section={sec:p} gle={}", GetLastError());
    assert!(!sec.is_null(), "section failed");
    // Map 256 KiB view replacing placeholder at ph+0x10000 (interior).
    let view = mv3(sec, GetCurrentProcess(), ph.add(0x10000), 0, 0x4_0000, MEM_REPLACE_PLACEHOLDER, PAGE_READWRITE, std::ptr::null_mut(), 0);
    eprintln!("setup: view@ph+64KiB={view:p} gle={}", GetLastError());
    let view0 = mv3(sec, GetCurrentProcess(), ph, 0x1_0000, 0x4_0000, MEM_REPLACE_PLACEHOLDER, PAGE_READWRITE, std::ptr::null_mut(), 0);
    eprintln!("setup: view@ph+0 off=64KiB={view0:p} gle={}", GetLastError());
    // Variant: single-page view at ph (repo per-page shape).
    let view1p = mv3(sec, GetCurrentProcess(), ph, 0, PAGE, MEM_REPLACE_PLACEHOLDER, PAGE_READWRITE, std::ptr::null_mut(), 0);
    eprintln!("setup: view@ph 1page={view1p:p} gle={}", GetLastError());
    let view = if !view.is_null() {
        view
    } else if !view0.is_null() {
        view0
    } else {
        view1p
    };
    assert!(!view.is_null(), "mapview3 failed gle={}", GetLastError());
    (ph, sec, view)
}

fn main() {
    unsafe {
        // Variant A: whole-view preserve release dwSize=0 at view base.
        {
            let (ph, _sec, view) = setup();
            assert_eq!(view as usize, ph as usize + 0x10000);
            let r = VirtualFree(view, 0, MEM_RELEASE | MEM_PRESERVE_PLACEHOLDER);
            let gle = GetLastError();
            let (st, ab, rs) = qstate(view as usize);
            println!("A whole-view dwSize=0: r={r} gle={gle} state_after={st:#x} alloc_base={ab:#x} region={rs:#x}");
        }
        // Variant B: whole-view preserve release dwSize=view_size.
        {
            let (_ph, _sec, view) = setup();
            let r = VirtualFree(view, 0x4_0000, MEM_RELEASE | MEM_PRESERVE_PLACEHOLDER);
            let gle = GetLastError();
            let (st, _, _) = qstate(view as usize);
            println!("B whole-view dwSize=view: r={r} gle={gle} state_after={st:#x}");
        }
        // Variant C: interior page preserve release PAGE at view+PAGE.
        {
            let (_ph, _sec, view) = setup();
            let r = VirtualFree(view.add(PAGE), PAGE, MEM_RELEASE | MEM_PRESERVE_PLACEHOLDER);
            let gle = GetLastError();
            let (st, _, _) = qstate(view as usize + PAGE);
            println!("C interior PAGE: r={r} gle={gle} state_after={st:#x}");
        }
        // Variant D: UnmapViewOfFile interior page.
        {
            let (_ph, _sec, view) = setup();
            let r = UnmapViewOfFile(view.add(PAGE));
            let gle = GetLastError();
            let (st, _, _) = qstate(view as usize + PAGE);
            println!("D unmap interior: r={r} gle={gle} state_after={st:#x}");
        }
        // Variant E: UnmapViewOfFile whole view base.
        {
            let (_ph, _sec, view) = setup();
            let r = UnmapViewOfFile(view);
            let gle = GetLastError();
            let (st, _, _) = qstate(view as usize);
            println!("E unmap base: r={r} gle={gle} state_after={st:#x}");
        }
        // Variant F: interior PAGE preserve-release then MapViewOfFile3 same page (the remap we need).
        {
            let (ph, sec, view) = setup();
            let target = view.add(PAGE);
            let r = VirtualFree(target, PAGE, MEM_RELEASE | MEM_PRESERVE_PLACEHOLDER);
            let gle = GetLastError();
            let v2 = map_view_of_file3()(sec, GetCurrentProcess(), target, PAGE as u64, PAGE, MEM_REPLACE_PLACEHOLDER, PAGE_READWRITE, std::ptr::null_mut(), 0);
            let _ = v2;
            println!("F remap interior: free r={r} gle={gle} remap={v2:p} (want {target:p}) lastgle={}", GetLastError());
            let _ = ph;
        }
    }
}
