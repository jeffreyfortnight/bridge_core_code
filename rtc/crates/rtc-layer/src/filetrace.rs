
use core::ffi::c_void;
use std::sync::atomic::{AtomicU32, AtomicUsize, Ordering::*};

use crate::framelog;

#[link(name = "kernel32")]
unsafe extern "system" {
    fn GetLastError() -> u32;
    fn SetLastError(code: u32);
    fn VirtualQuery(addr: *const c_void, out: *mut Mbi, len: usize) -> usize;
    fn VirtualProtect(addr: *mut c_void, n: usize, new: u32, old: *mut u32) -> i32;
}

#[repr(C)]
struct Mbi {
    base: usize,
    alloc_base: usize,
    alloc_prot: u32,
    partition: u16,
    _p1: u16,
    region_size: usize,
    state: u32,
    protect: u32,
    ty: u32,
    _p2: u32,
}
const _: () = assert!(core::mem::size_of::<Mbi>() == 48);

const MAX_PATH_WCHARS: usize = 512;

const MAX_LINES: u32 = 1500;

static LINES: AtomicU32 = AtomicU32::new(0);

fn readable(addr: usize, want: usize) -> usize {
    if addr == 0 || want == 0 {
        return 0;
    }
    let mut got = 0usize;
    let mut cur = addr;
    while got < want {
        let mut m: Mbi = unsafe { core::mem::zeroed() };
        let r = unsafe { VirtualQuery(cur as *const c_void, &mut m, core::mem::size_of::<Mbi>()) };
        if r == 0 {
            break;
        }
        let ok = m.state == 0x1000 && (m.protect & 0x101) == 0 && (m.protect & 0xEE) != 0;
        if !ok {
            break;
        }
        let end = m.base.saturating_add(m.region_size);
        if end <= cur {
            break;
        }
        let take = (want - got).min(end - cur);
        got += take;
        cur = cur.saturating_add(take);
    }
    got
}

fn wide_to_string(p: *const u16) -> String {
    if p.is_null() {
        return "<null>".to_string();
    }
    let bytes = readable(p as usize, MAX_PATH_WCHARS * 2);
    if bytes < 2 {
        return format!("<unreadable {:#x}>", p as usize);
    }
    let n = bytes / 2;
    let mut v = Vec::with_capacity(n);
    for i in 0..n {
        let c = unsafe { core::ptr::read_unaligned(p.add(i)) };
        if c == 0 {
            break;
        }
        v.push(c);
    }
    if v.is_empty() {
        return "<empty>".to_string();
    }
    let mut s = String::from_utf16_lossy(&v);
    if v.len() >= MAX_PATH_WCHARS {
        s.push_str("...");
    }
    s
}

fn record(kind: &str, path: *const u16, ret: usize, gle: u32, extra: &str) {
    let n = LINES.fetch_add(1, Relaxed);
    if n < MAX_LINES {
        framelog::note(&format!(
            "FILE {kind} path=\"{}\" ret={ret:#x} gle={gle}{extra}",
            wide_to_string(path)
        ));
    } else if n == MAX_LINES {
        framelog::note("FILE tracing cap reached; further accesses are not logged");
    }
}

type CreateFileWFn =
    unsafe extern "system" fn(*const u16, u32, u32, *const c_void, u32, u32, *mut c_void) -> *mut c_void;
type GetFileAttributesWFn = unsafe extern "system" fn(*const u16) -> u32;
type GetFileAttributesExWFn = unsafe extern "system" fn(*const u16, u32, *mut c_void, u32) -> i32;
type FindFirstFileWFn = unsafe extern "system" fn(*const u16, *mut c_void) -> *mut c_void;
type WfopenFn = unsafe extern "system" fn(*const u16, *const u16) -> *mut c_void;
type ReadFileFn = unsafe extern "system" fn(*mut c_void, *mut c_void, u32, *mut u32, *mut c_void) -> i32;

static ORIG_CREATE_FILE_W: AtomicUsize = AtomicUsize::new(0);
static ORIG_GET_ATTR_W: AtomicUsize = AtomicUsize::new(0);
static ORIG_GET_ATTR_EX_W: AtomicUsize = AtomicUsize::new(0);
static ORIG_FIND_FIRST_W: AtomicUsize = AtomicUsize::new(0);
static ORIG_WFOPEN: AtomicUsize = AtomicUsize::new(0);
static ORIG_READ_FILE: AtomicUsize = AtomicUsize::new(0);
static SHADERS_HANDLE: AtomicUsize = AtomicUsize::new(0);
static READ_DUMPS: AtomicU32 = AtomicU32::new(0);

fn dump_dir() -> Option<String> {
    std::env::var("RTC_PROXY_TRACE_DIR")
        .ok()
        .filter(|d| !d.is_empty())
        .or_else(|| std::env::var("LOCALAPPDATA").ok().map(|d| format!("{d}\\rtc\\logs")))
}

unsafe extern "system" fn hook_read_file(
    h: *mut c_void,
    buf: *mut c_void,
    n: u32,
    read: *mut u32,
    ov: *mut c_void,
) -> i32 {
    let orig = ORIG_READ_FILE.load(Acquire);
    if orig == 0 {
        return 0;
    }
    let f: ReadFileFn = unsafe { std::mem::transmute(orig) };
    let ret = unsafe { f(h, buf, n, read, ov) };
    // DIAG: capture DXIL from the shaders.rpf handle only (RTC_DXIL_DUMP).
    let sh = SHADERS_HANDLE.load(Relaxed);
    if sh != 0 && h as usize == sh && ret != 0 && !buf.is_null() {
        let got = if read.is_null() { n as usize } else { unsafe { *read as usize } };
        if got >= 4 && readable(buf as usize, got) >= got {
            let bytes = unsafe { core::slice::from_raw_parts(buf as *const u8, got) };
            let mut k = 0usize;
            let mut found = None;
            while k + 4 <= bytes.len() {
                if &bytes[k..k + 4] == b"DXIL" {
                    found = Some(k);
                    break;
                }
                k += 1;
            }
            if let Some(off) = found {
                let c = READ_DUMPS.fetch_add(1, Relaxed) + 1;
                framelog::note(&format!("DXIL read #{c} got={got:#x} at={off:#x}"));
                if c <= 4 {
                    if let Some(dir) = dump_dir() {
                        let _ = std::fs::create_dir_all(&dir);
                        let _ = std::fs::write(format!("{dir}\\dxil_read_{c}.bin"), bytes);
                    }
                }
            }
        }
    }
    ret
}

unsafe extern "system" fn hook_create_file_w(
    path: *const u16,
    access: u32,
    share: u32,
    sa: *const c_void,
    creation: u32,
    flags: u32,
    tmpl: *mut c_void,
) -> *mut c_void {
    let orig = ORIG_CREATE_FILE_W.load(Acquire);
    if orig == 0 {

        return usize::MAX as *mut c_void;
    }
    let f: CreateFileWFn = unsafe { std::mem::transmute(orig) };
    let ret = unsafe { f(path, access, share, sa, creation, flags, tmpl) };

    let gle = unsafe { GetLastError() };
    let failed = ret as usize == usize::MAX;
    if !failed && wide_to_string(path).to_ascii_lowercase().contains("shaders.rpf") {
        SHADERS_HANDLE.store(ret as usize, Release);
    }
    record(
        "CreateFileW",
        path,
        ret as usize,
        if failed { gle } else { 0 },
        &format!(" access={access:#x} creation={creation}"),
    );
    unsafe { SetLastError(gle) };
    ret
}

unsafe extern "system" fn hook_get_attributes_w(path: *const u16) -> u32 {
    let orig = ORIG_GET_ATTR_W.load(Acquire);
    if orig == 0 {
        return 0xFFFF_FFFF;
    }
    let f: GetFileAttributesWFn = unsafe { std::mem::transmute(orig) };
    let ret = unsafe { f(path) };
    let gle = unsafe { GetLastError() };
    record("GetFileAttributesW", path, ret as usize, if ret == 0xFFFF_FFFF { gle } else { 0 }, "");
    unsafe { SetLastError(gle) };
    ret
}

unsafe extern "system" fn hook_get_attributes_ex_w(
    path: *const u16,
    level: u32,
    info: *mut c_void,
    size: u32,
) -> i32 {
    let orig = ORIG_GET_ATTR_EX_W.load(Acquire);
    if orig == 0 {
        return 0;
    }
    let f: GetFileAttributesExWFn = unsafe { std::mem::transmute(orig) };
    let ret = unsafe { f(path, level, info, size) };
    let gle = unsafe { GetLastError() };
    record("GetFileAttributesExW", path, ret as usize, if ret == 0 { gle } else { 0 }, "");
    unsafe { SetLastError(gle) };
    ret
}

unsafe extern "system" fn hook_find_first_file_w(path: *const u16, data: *mut c_void) -> *mut c_void {
    let orig = ORIG_FIND_FIRST_W.load(Acquire);
    if orig == 0 {
        return usize::MAX as *mut c_void;
    }
    let f: FindFirstFileWFn = unsafe { std::mem::transmute(orig) };
    let ret = unsafe { f(path, data) };
    let gle = unsafe { GetLastError() };
    let invalid = ret as usize == usize::MAX;
    record("FindFirstFileW", path, ret as usize, if invalid { gle } else { 0 }, "");
    unsafe { SetLastError(gle) };
    ret
}

unsafe extern "system" fn hook_wfopen(path: *const u16, mode: *const u16) -> *mut c_void {
    let orig = ORIG_WFOPEN.load(Acquire);
    if orig == 0 {
        return core::ptr::null_mut();
    }
    let f: WfopenFn = unsafe { std::mem::transmute(orig) };
    let ret = unsafe { f(path, mode) };
    let gle = unsafe { GetLastError() };
    record(
        "_wfopen",
        path,
        ret as usize,
        if ret.is_null() { gle } else { 0 },
        &format!(" mode=\"{}\"", wide_to_string(mode)),
    );
    unsafe { SetLastError(gle) };
    ret
}

struct Target {
    symbol: &'static [u8],
    orig: &'static AtomicUsize,
    hook: *const (),
}

fn targets() -> [Target; 6] {
    [
        Target { symbol: b"CreateFileW", orig: &ORIG_CREATE_FILE_W, hook: hook_create_file_w as *const () },
        Target { symbol: b"GetFileAttributesW", orig: &ORIG_GET_ATTR_W, hook: hook_get_attributes_w as *const () },
        Target {
            symbol: b"GetFileAttributesExW",
            orig: &ORIG_GET_ATTR_EX_W,
            hook: hook_get_attributes_ex_w as *const (),
        },
        Target { symbol: b"FindFirstFileW", orig: &ORIG_FIND_FIRST_W, hook: hook_find_first_file_w as *const () },
        Target { symbol: b"_wfopen", orig: &ORIG_WFOPEN, hook: hook_wfopen as *const () },
        Target { symbol: b"ReadFile", orig: &ORIG_READ_FILE, hook: hook_read_file as *const () },
    ]
}

fn cstr_eq(p: usize, want: &[u8]) -> bool {
    let mut i = 0usize;
    loop {
        let b = unsafe { *((p + i) as *const u8) };
        if b == 0 {
            return i == want.len();
        }
        if i >= want.len() || b.to_ascii_lowercase() != want[i].to_ascii_lowercase() {
            return false;
        }
        i += 1;
    }
}

pub unsafe fn install(base: usize, dry: bool) -> Result<Vec<(String, u32)>, String> {
    let nt = base + unsafe { *(base as *const u32).add(0x3C / 4) } as usize;
    let imp_rva = unsafe { *((nt + 24 + 120) as *const u32) } as usize;
    if imp_rva == 0 {
        return Err("no import directory".into());
    }

    let mut done: Vec<(String, u32)> = Vec::new();
    let mut desc = base + imp_rva;
    loop {
        let name_rva = unsafe { *((desc + 12) as *const u32) } as usize;
        if name_rva == 0 {
            break;
        }
        {
            let oft = unsafe { *(desc as *const u32) } as usize;
            let ft = unsafe { *((desc + 16) as *const u32) } as usize;
            let int_base = base + if oft != 0 { oft } else { ft };
            let iat_base = base + ft;
            let mut i = 0usize;
            loop {
                let ent = unsafe { *((int_base + i * 8) as *const u64) };
                if ent == 0 {
                    break;
                }
                if ent >> 63 == 0 {
                    let sym = base + (ent as usize & 0x7FFF_FFFF) + 2;
                    for t in targets().iter() {
                        if cstr_eq(sym, t.symbol) {
                            let slot = iat_base + i * 8;
                            let orig = unsafe { *(slot as *const u64) } as usize;
                            if !dry {
                                t.orig.store(orig, Release);
                                let mut old = 0u32;
                                if unsafe { VirtualProtect(slot as *mut c_void, 8, 0x04, &mut old) } == 0 {
                                    return Err(format!(
                                        "VirtualProtect failed on slot 0x{:x}",
                                        slot - base
                                    ));
                                }
                                unsafe {
                                    (*(slot as *const AtomicUsize)).swap(t.hook as usize, SeqCst)
                                };
                                let mut tmp = 0u32;
                                unsafe { VirtualProtect(slot as *mut c_void, 8, old, &mut tmp) };
                            }
                            done.push((
                                String::from_utf8_lossy(t.symbol).into_owned(),
                                (slot - base) as u32,
                            ));
                        }
                    }
                }
                i += 1;
            }
        }
        desc += 20;
    }
    Ok(done)
}
