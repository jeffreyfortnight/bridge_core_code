// J9b offline probe 2: remap an interior page of a multi-page placeholder
// view. Sequence per variant on fresh setup (split -> map 4 pages -> remap
// page 1). Build: rustc -O tools/scratch/placeholder_probe2.rs -o tools/scratch/placeholder_probe2.exe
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
    fn UnmapViewOfFileEx(addr: *const c_void, flags: u32) -> i32;
    fn GetModuleHandleW(name: *const u16) -> *mut c_void;
    fn GetProcAddress(module: *mut c_void, name: *const u8) -> *mut c_void;
    fn CloseHandle(h: *mut c_void) -> i32;
}

type VirtualAlloc2Fn = unsafe extern "system" fn(isize, *mut c_void, usize, u32, u32, *const c_void, u32) -> *mut c_void;
type MapViewOfFile3Fn = unsafe extern "system" fn(*mut c_void, isize, *mut c_void, u64, usize, u32, u32, *const c_void, u32) -> *mut c_void;

fn kern() -> *mut c_void {
    for dll in ["kernelbase.dll", "kernel32.dll"] {
        let name: Vec<u16> = dll.encode_utf16().chain(std::iter::once(0)).collect();
        let m = unsafe { GetModuleHandleW(name.as_ptr()) };
        if !m.is_null() {
            return m;
        }
    }
    std::ptr::null_mut()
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
    if VirtualQuery(addr as *const c_void, &mut mbi as *mut Mbi as *mut u8, core::mem::size_of::<Mbi>()) == 0 {
        (0, 0, 0)
    } else {
        (mbi.state, mbi.alloc_base, mbi.region_size)
    }
}

unsafe fn setup(va2: VirtualAlloc2Fn, mv3: MapViewOfFile3Fn) -> (*mut c_void, *mut c_void, *mut c_void) {
    let ph = va2(-1, std::ptr::null_mut(), 16 * PAGE, MEM_RESERVE | MEM_RESERVE_PLACEHOLDER, PAGE_NOACCESS, std::ptr::null(), 0);
    assert!(!ph.is_null(), "placeholder gle={}", GetLastError());
    let sec = CreateFileMappingW(-1, std::ptr::null_mut(), PAGE_READWRITE, 0, (16 * PAGE) as u32, std::ptr::null());
    assert!(!sec.is_null(), "section gle={}", GetLastError());
    // Repo-measured sequence: split the 4-page range, then map 4 pages at ph.
    let sp = VirtualFree(ph, 4 * PAGE, MEM_RELEASE | MEM_PRESERVE_PLACEHOLDER);
    eprintln!("setup split4 r={sp} gle={}", GetLastError());
    let view = mv3(sec, GetCurrentProcess(), ph, 0, 4 * PAGE, MEM_REPLACE_PLACEHOLDER, PAGE_READWRITE, std::ptr::null_mut(), 0);
    eprintln!("setup map4 view={view:p} gle={}", GetLastError());
    assert!(!view.is_null());
    (ph, sec, view)
}

fn main() {
    unsafe {
        let va2: VirtualAlloc2Fn = core::mem::transmute(GetProcAddress(kern(), b"VirtualAlloc2\0".as_ptr()));
        let mv3: MapViewOfFile3Fn = core::mem::transmute(GetProcAddress(kern(), b"MapViewOfFile3\0".as_ptr()));
        assert!(!core::ptr::null::<c_void>().is_null() || true);
        // S1: whole-view preserve release (dwSize=0) then split+remap interior.
        {
            let (ph, sec, view) = setup(va2, mv3);
            let r = VirtualFree(view, 0, MEM_RELEASE | MEM_PRESERVE_PLACEHOLDER);
            let gle = GetLastError();
            let (st, _, _) = qstate(view as usize);
            let sp = VirtualFree(view.add(PAGE), PAGE, MEM_RELEASE | MEM_PRESERVE_PLACEHOLDER);
            let v2 = mv3(sec, GetCurrentProcess(), view.add(PAGE), PAGE as u64, PAGE, MEM_REPLACE_PLACEHOLDER, PAGE_READWRITE, std::ptr::null_mut(), 0);
            eprintln!("S1 whole dw0: free={r} gle={gle} st={st:#x} split={sp} remap={v2:p} gle2={}", GetLastError());
            let _ = ph;
        }
        // S2: whole-view preserve release (dwSize=view size) then split+remap.
        {
            let (_ph, sec, view) = setup(va2, mv3);
            let r = VirtualFree(view, 4 * PAGE, MEM_RELEASE | MEM_PRESERVE_PLACEHOLDER);
            let gle = GetLastError();
            let (st, _, _) = qstate(view as usize);
            let sp = VirtualFree(view.add(PAGE), PAGE, MEM_RELEASE | MEM_PRESERVE_PLACEHOLDER);
            let v2 = mv3(sec, GetCurrentProcess(), view.add(PAGE), PAGE as u64, PAGE, MEM_REPLACE_PLACEHOLDER, PAGE_READWRITE, std::ptr::null_mut(), 0);
            eprintln!("S2 whole dwSize: free={r} gle={gle} st={st:#x} split={sp} remap={v2:p} gle2={}", GetLastError());
        }
        // S3: UnmapViewOfFile whole view then split+remap.
        {
            let (_ph, sec, view) = setup(va2, mv3);
            let r = UnmapViewOfFile(view);
            let gle = GetLastError();
            let (st, _, _) = qstate(view as usize);
            let sp = VirtualFree(view.add(PAGE), PAGE, MEM_RELEASE | MEM_PRESERVE_PLACEHOLDER);
            let v2 = mv3(sec, GetCurrentProcess(), view.add(PAGE), PAGE as u64, PAGE, MEM_REPLACE_PLACEHOLDER, PAGE_READWRITE, std::ptr::null_mut(), 0);
            eprintln!("S3 unmap whole: r={r} gle={gle} st={st:#x} split={sp} remap={v2:p} gle2={}", GetLastError());
        }
        // S4: interior preserve-free PAGE directly (expect fail), then map3 directly (expect fail gle=487?).
        {
            let (_ph, sec, view) = setup(va2, mv3);
            let target = view.add(PAGE);
            let r = VirtualFree(target, PAGE, MEM_RELEASE | MEM_PRESERVE_PLACEHOLDER);
            let gle = GetLastError();
            let v2 = mv3(sec, GetCurrentProcess(), target, PAGE as u64, PAGE, MEM_REPLACE_PLACEHOLDER, PAGE_READWRITE, std::ptr::null_mut(), 0);
            eprintln!("S4 interior direct: free={r} gle={gle} map3={v2:p} gle2={}", GetLastError());
        }
        // S6: whole-view preserve-release (dwSize=0), then split from placeholder
        // START covering target, then map interior page.
        {
            let (ph, sec, view) = setup(va2, mv3);
            let r = VirtualFree(view, 0, MEM_RELEASE | MEM_PRESERVE_PLACEHOLDER);
            let gle = GetLastError();
            let sp = VirtualFree(ph, 2 * PAGE, MEM_RELEASE | MEM_PRESERVE_PLACEHOLDER);
            let spgle = GetLastError();
            let v2 = mv3(sec, GetCurrentProcess(), view.add(PAGE), PAGE as u64, PAGE, MEM_REPLACE_PLACEHOLDER, PAGE_READWRITE, std::ptr::null_mut(), 0);
            eprintln!("S6 start-split: free={r} gle={gle} split={sp} spgle={spgle} remap={v2:p} gle2={}", GetLastError());
        }
        // S7: whole-view preserve-release, then map interior WITHOUT split.
        {
            let (_ph, sec, view) = setup(va2, mv3);
            let r = VirtualFree(view, 0, MEM_RELEASE | MEM_PRESERVE_PLACEHOLDER);
            let gle = GetLastError();
            let v2 = mv3(sec, GetCurrentProcess(), view.add(PAGE), PAGE as u64, PAGE, MEM_REPLACE_PLACEHOLDER, PAGE_READWRITE, std::ptr::null_mut(), 0);
            eprintln!("S7 nosplit: free={r} gle={gle} remap={v2:p} gle2={}", GetLastError());
        }
        // S8: UnmapViewOfFileEx whole view with PRESERVE_PLACEHOLDER flag (0x2),
        // then split interior + remap.
        {
            let (_ph, sec, view) = setup(va2, mv3);
            let r = UnmapViewOfFileEx(view, 0x2);
            let gle = GetLastError();
            let (st, _, _) = qstate(view as usize);
            let sp = VirtualFree(view.add(PAGE), PAGE, MEM_RELEASE | MEM_PRESERVE_PLACEHOLDER);
            let spgle = GetLastError();
            let v2 = mv3(sec, GetCurrentProcess(), view.add(PAGE), PAGE as u64, PAGE, MEM_REPLACE_PLACEHOLDER, PAGE_READWRITE, std::ptr::null_mut(), 0);
            eprintln!("S8 unmapex preserve: r={r} gle={gle} st={st:#x} split={sp} spgle={spgle} remap={v2:p} gle2={}", GetLastError());
        }
        // S9: fresh placeholder, interior split+map (no prior view).
        {
            let ph = va2(-1, std::ptr::null_mut(), 16 * PAGE, MEM_RESERVE | MEM_RESERVE_PLACEHOLDER, PAGE_NOACCESS, std::ptr::null(), 0);
            let sec = CreateFileMappingW(-1, std::ptr::null_mut(), PAGE_READWRITE, 0, (16 * PAGE) as u32, std::ptr::null());
            let target = unsafe { ph.add(PAGE) };
            let sp = VirtualFree(target, PAGE, MEM_RELEASE | MEM_PRESERVE_PLACEHOLDER);
            let spgle = GetLastError();
            let v2 = mv3(sec, GetCurrentProcess(), target, PAGE as u64, PAGE, MEM_REPLACE_PLACEHOLDER, PAGE_READWRITE, std::ptr::null_mut(), 0);
            eprintln!("S9 fresh interior split: split={sp} spgle={spgle} map={v2:p} gle={}", GetLastError());
        }
        // S5: whole-view preserve dwSize=0 at ALLOC BASE from VirtualQuery.
        {
            let (_ph, sec, view) = setup(va2, mv3);
            let (_, ab, rs) = qstate(view.add(PAGE) as usize);
            let r = VirtualFree(ab as *mut c_void, rs, MEM_RELEASE | MEM_PRESERVE_PLACEHOLDER);
            let gle = GetLastError();
            let sp = VirtualFree(view.add(PAGE), PAGE, MEM_RELEASE | MEM_PRESERVE_PLACEHOLDER);
            let v2 = mv3(sec, GetCurrentProcess(), view.add(PAGE), PAGE as u64, PAGE, MEM_REPLACE_PLACEHOLDER, PAGE_READWRITE, std::ptr::null_mut(), 0);
            eprintln!("S5 allocbase dwSize=region: ab={ab:#x} rs={rs:#x} free={r} gle={gle} split={sp} remap={v2:p} gle2={}", GetLastError());
            let _ = sec;
        }
    }
}
