// J9h offline probe 2: fresh-placeholder split cases (interior vs last page)
// and the rebuild recovery sequence, gle logged per call.
// Build: rustc -O tools/scratch/placeholder_matrix2.rs -o tools/scratch/placeholder_matrix2.exe
#![allow(non_snake_case, dead_code, improper_ctypes, unsafe_op_in_unsafe_fn)]

use std::ffi::c_void;
use std::ptr::null_mut;

type Va2Fn = unsafe extern "system" fn(*mut c_void, *mut c_void, usize, u32, u32, *const c_void, u32) -> *mut c_void;
type Mv3Fn = unsafe extern "system" fn(*mut c_void, *mut c_void, *mut c_void, u64, usize, u32, u32, *const c_void, u32) -> *mut c_void;
static mut VA2: Option<Va2Fn> = None;
static mut MV3: Option<Mv3Fn> = None;

const MEM_RESERVE: u32 = 0x2000;
const MEM_RELEASE: u32 = 0x8000;
const MEM_RESERVE_PLACEHOLDER: u32 = 0x0004_0000;
const MEM_REPLACE_PLACEHOLDER: u32 = 0x0000_4000;
const MEM_PRESERVE_PLACEHOLDER: u32 = 0x0000_0002;
const PAGE_NOACCESS: u32 = 0x01;
const PAGE_READWRITE: u32 = 0x04;

#[link(name = "kernel32")]
unsafe extern "system" {
    fn GetModuleHandleW(name: *const u16) -> *mut c_void;
    fn GetProcAddress(module: *mut c_void, name: *const i8) -> *mut c_void;
    fn VirtualFree(addr: *mut c_void, size: usize, ty: u32) -> i32;
    fn UnmapViewOfFileEx(addr: *const c_void, flags: u32) -> i32;
    fn CreateFileMappingW(file: *mut c_void, attrs: *const c_void, prot: u32, hi: u32, lo: u32, name: *const u16) -> *mut c_void;
    fn GetLastError() -> u32;
    fn CloseHandle(h: *mut c_void) -> i32;
}
unsafe fn va2(p: *mut c_void, b: *mut c_void, s: usize, t: u32, pr: u32, x: *const c_void, n: u32) -> *mut c_void { (VA2.unwrap())(p, b, s, t, pr, x, n) }
unsafe fn mv3(s: *mut c_void, p: *mut c_void, b: *mut c_void, o: u64, vs: usize, f: u32, pr: u32, x: *const c_void, n: u32) -> *mut c_void { (MV3.unwrap())(s, p, b, o, vs, f, pr, x, n) }
fn gle() -> u32 { unsafe { GetLastError() } }
fn trylog(name: &str, ok: bool) { println!("{name:<52} ok={} gle={}", ok as u8, gle()); }

fn fresh_ph(sz: usize) -> *mut c_void {
    unsafe { va2(-1isize as *mut c_void, null_mut(), sz, MEM_RESERVE | MEM_RESERVE_PLACEHOLDER, PAGE_NOACCESS, null_mut(), 0) }
}

fn main() {
    unsafe {
        let kb_name: Vec<u16> = "kernelbase.dll".encode_utf16().chain(std::iter::once(0)).collect();
        let kb = GetModuleHandleW(kb_name.as_ptr());
        VA2 = Some(core::mem::transmute(GetProcAddress(kb, b"VirtualAlloc2\0".as_ptr() as *const i8)));
        MV3 = Some(core::mem::transmute(GetProcAddress(kb, b"MapViewOfFile3\0".as_ptr() as *const i8)));
        const MB: usize = 1 << 20;
        const SZ: usize = 2 * MB;
        let sec = CreateFileMappingW(-1isize as *mut c_void, null_mut(), PAGE_READWRITE, 0, SZ as u32, null_mut());
        assert!(!sec.is_null(), "section gle={}", gle());

        // A: fresh placeholder, interior split at +1MB
        let ph = fresh_ph(SZ);
        println!("A ph={ph:p} gle={}", gle());
        let mid = ph.add(MB);
        let ok = VirtualFree(mid, 64 * 1024, MEM_RELEASE | MEM_PRESERVE_PLACEHOLDER);
        trylog("A split interior +1MB (fresh)", ok != 0);
        let v = mv3(sec, -1isize as *mut c_void, mid, MB as u64, 64 * 1024, MEM_REPLACE_PLACEHOLDER, PAGE_READWRITE, null_mut(), 0);
        println!("A replace interior -> {v:p} gle={}", gle());
        if !v.is_null() { UnmapViewOfFileEx(v, MEM_PRESERVE_PLACEHOLDER); }
        VirtualFree(ph, 0, MEM_RELEASE);

        // B: fresh placeholder, LAST page split
        let ph = fresh_ph(SZ);
        let last = ph.add(SZ - 64 * 1024);
        println!("B ph={ph:p} last={last:p}");
        let ok = VirtualFree(last, 64 * 1024, MEM_RELEASE | MEM_PRESERVE_PLACEHOLDER);
        trylog("B split LAST page (fresh)", ok != 0);
        // C: recovery = free whole region, rebuild single-page placeholder at last, replace
        let ok = VirtualFree(ph, 0, MEM_RELEASE);
        trylog("C free whole placeholder region", ok != 0);
        let p2 = va2(-1isize as *mut c_void, last, 64 * 1024, MEM_RESERVE | MEM_RESERVE_PLACEHOLDER, PAGE_NOACCESS, null_mut(), 0);
        println!("C rebuild one-page placeholder -> {p2:p} gle={}", gle());
        let v2 = mv3(sec, -1isize as *mut c_void, last, (SZ - 64 * 1024) as u64, 64 * 1024, MEM_REPLACE_PLACEHOLDER, PAGE_READWRITE, null_mut(), 0);
        println!("C replace last -> {v2:p} gle={}", gle());
        if !v2.is_null() { UnmapViewOfFileEx(v2, MEM_PRESERVE_PLACEHOLDER); }
        VirtualFree(last, 0, MEM_RELEASE);
        CloseHandle(sec);
        println!("done");
    }
}
