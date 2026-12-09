// J9h offline probe (external pack #4 Q4): canonical placeholder split/replace
// order with gle logged per call. Real kernel32 only, no game.
// Build: rustc -O tools/scratch/placeholder_matrix.rs -o tools/scratch/placeholder_matrix.exe
#![allow(non_snake_case, dead_code, improper_ctypes, unsafe_op_in_unsafe_fn)]

use std::ffi::c_void;
use std::ptr::null_mut;

const MEM_RESERVE: u32 = 0x2000;
const MEM_RELEASE: u32 = 0x8000;
const MEM_RESERVE_PLACEHOLDER: u32 = 0x0004_0000;
const MEM_REPLACE_PLACEHOLDER: u32 = 0x0000_4000;
const MEM_PRESERVE_PLACEHOLDER: u32 = 0x0000_0002;
const PAGE_NOACCESS: u32 = 0x01;
const PAGE_READWRITE: u32 = 0x04;
const MEM_COMMIT: u32 = 0x1000;
const MEM_MAPPED: u32 = 0x40000;

type Va2Fn = unsafe extern "system" fn(*mut c_void, *mut c_void, usize, u32, u32, *const c_void, u32) -> *mut c_void;
type Mv3Fn = unsafe extern "system" fn(*mut c_void, *mut c_void, *mut c_void, u64, usize, u32, u32, *const c_void, u32) -> *mut c_void;
static mut VA2: Option<Va2Fn> = None;
static mut MV3: Option<Mv3Fn> = None;

#[link(name = "kernel32")]
unsafe extern "system" {
    fn GetModuleHandleW(name: *const u16) -> *mut c_void;
    fn GetProcAddress(module: *mut c_void, name: *const i8) -> *mut c_void;
}

unsafe fn va2(p: *mut c_void, b: *mut c_void, s: usize, t: u32, pr: u32, x: *const c_void, n: u32) -> *mut c_void {
    (VA2.unwrap())(p, b, s, t, pr, x, n)
}
unsafe fn mv3(s: *mut c_void, p: *mut c_void, b: *mut c_void, o: u64, vs: usize, f: u32, pr: u32, x: *const c_void, n: u32) -> *mut c_void {
    (MV3.unwrap())(s, p, b, o, vs, f, pr, x, n)
}

#[link(name = "kernel32")]
unsafe extern "system" {
    fn VirtualFree(addr: *mut c_void, size: usize, ty: u32) -> i32;
    fn UnmapViewOfFileEx(addr: *const c_void, flags: u32) -> i32;
    fn CreateFileMappingW(file: *mut c_void, attrs: *const c_void, prot: u32, hi: u32, lo: u32, name: *const u16) -> *mut c_void;
    fn VirtualQuery(addr: *const c_void, mbi: *mut Mbi, len: usize) -> usize;
    fn GetLastError() -> u32;
    fn CloseHandle(h: *mut c_void) -> i32;
}

#[repr(C)]
struct Mbi {
    base: usize,
    alloc_base: usize,
    alloc_protect: u32,
    region_size: usize,
    state: u32,
    protect: u32,
    typ: u32,
    _pad: u32,
}

fn gle() -> u32 { unsafe { GetLastError() } }
fn trylog(name: &str, ok: bool) { println!("{name:<46} ok={} gle={}", ok as u8, gle()); }
fn state(p: *const c_void, tag: &str) {
    unsafe {
        let mut m = Mbi { base: 0, alloc_base: 0, alloc_protect: 0, region_size: 0, state: 0, protect: 0, typ: 0, _pad: 0 };
        let r = VirtualQuery(p, &mut m, std::mem::size_of::<Mbi>());
        let st = match m.state { 0x10000 => "FREE", MEM_COMMIT => "COMMIT", MEM_RESERVE => "RESERVE", MEM_MAPPED => "MAPPED", other => "?", };
        println!("  [{tag}] query={r} state={st} type={:#x} alloc_base={:#x} region_size={:#x}", m.typ, m.alloc_base, m.region_size);
    }
}

fn main() {
    unsafe {
        let kb_name: Vec<u16> = "kernelbase.dll".encode_utf16().chain(std::iter::once(0)).collect();
        let kb = GetModuleHandleW(kb_name.as_ptr());
        VA2 = Some(core::mem::transmute(GetProcAddress(kb, b"VirtualAlloc2\0".as_ptr() as *const i8)));
        MV3 = Some(core::mem::transmute(GetProcAddress(kb, b"MapViewOfFile3\0".as_ptr() as *const i8)));
        assert!(VA2.is_some() && MV3.is_some(), "kernelbase exports missing");
        const MB: usize = 1 << 20;
        const SZ: usize = 2 * MB;
        let ph = va2(-1isize as *mut c_void, null_mut(), SZ, MEM_RESERVE | MEM_RESERVE_PLACEHOLDER, PAGE_NOACCESS, null_mut(), 0);
        println!("placeholder base={ph:p} gle={}", gle());
        assert!(!ph.is_null());
        state(ph, "ph+0");
        let sec = CreateFileMappingW(-1isize as *mut c_void, null_mut(), PAGE_READWRITE, 0, SZ as u32, null_mut());
        println!("section={sec:p} gle={}", gle());
        assert!(!sec.is_null());
        let ok = VirtualFree(ph, MB, MEM_RELEASE | MEM_PRESERVE_PLACEHOLDER);
        trylog("split first half via VirtualFree(ph,1MB)", ok != 0);
        state(ph, "ph after split");
        let view1 = mv3(sec, -1isize as *mut c_void, ph, 0, MB, MEM_REPLACE_PLACEHOLDER, PAGE_READWRITE, null_mut(), 0);
        println!("view1={view1:p} gle={}", gle());
        assert!(!view1.is_null());
        let inner = ph.add(256 * 1024);
        state(inner, "inner before");
        // a) split attempt on mapped interior page: expect fail
        let ok = VirtualFree(inner, 64 * 1024, MEM_RELEASE | MEM_PRESERVE_PLACEHOLDER);
        trylog("a VirtualFree split on MAPPED page", ok != 0);
        // b) unmap at non-view-base interior address: expect 487
        let ok = UnmapViewOfFileEx(inner, MEM_PRESERVE_PLACEHOLDER);
        trylog("b UnmapViewOfFileEx(inner, not base)", ok != 0);
        // c) unmap whole view at its base
        let ok = UnmapViewOfFileEx(view1, MEM_PRESERVE_PLACEHOLDER);
        trylog("c UnmapViewOfFileEx(view_base)", ok != 0);
        state(inner, "inner after unmap");
        // d) split the now-placeholder page
        let ok = VirtualFree(inner, 64 * 1024, MEM_RELEASE | MEM_PRESERVE_PLACEHOLDER);
        trylog("d VirtualFree split on placeholder", ok != 0);
        state(inner, "inner after split");
        // e) replace exactly that page with a section view
        let v = mv3(sec, -1isize as *mut c_void, inner, 256 * 1024, 64 * 1024, MEM_REPLACE_PLACEHOLDER, PAGE_READWRITE, null_mut(), 0);
        println!("e MapViewOfFile3(inner)={v:p} gle={}", gle());
        state(inner, "inner after replace");
        if !v.is_null() {
            let ok = UnmapViewOfFileEx(v, MEM_PRESERVE_PLACEHOLDER);
            trylog("cleanup unmap replaced page", ok != 0);
        }
        // f) last page of the placeholder region: split attempt
        let last = ph.add(SZ - 64 * 1024);
        state(last, "last page before");
        let ok = VirtualFree(last, 64 * 1024, MEM_RELEASE | MEM_PRESERVE_PLACEHOLDER);
        trylog("f VirtualFree split last page", ok != 0);
        let g = gle();
        if ok == 0 && g == 487 {
            let p2 = va2(-1isize as *mut c_void, last, 64 * 1024, MEM_RESERVE | MEM_RESERVE_PLACEHOLDER, PAGE_NOACCESS, null_mut(), 0);
            println!("g VirtualAlloc2 rebuild at last={p2:p} gle={}", gle());
        }
        // h) replace last page with view
        let v2 = mv3(sec, -1isize as *mut c_void, last, (SZ - 64 * 1024) as u64, 64 * 1024, MEM_REPLACE_PLACEHOLDER, PAGE_READWRITE, null_mut(), 0);
        println!("h MapViewOfFile3(last)={v2:p} gle={}", gle());
        state(last, "last after");
        // cleanup
        if !v2.is_null() { UnmapViewOfFileEx(v2, MEM_PRESERVE_PLACEHOLDER); }
        VirtualFree(ph, 0, MEM_RELEASE);
        CloseHandle(sec);
        println!("done");
    }
}
