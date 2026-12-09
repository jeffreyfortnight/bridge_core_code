
use crate::abi::{Slot, KIND_FORWARD, RET_ARG0, RET_CONST, SAMPLES};
use crate::generated::SLOTS;
use std::ffi::c_void;
use std::ptr::null_mut;
use std::sync::atomic::{AtomicU32, AtomicUsize, Ordering::*};

#[link(name = "kernel32")]
extern "system" {
    pub(crate) fn GetModuleHandleW(name: *const u16) -> *mut c_void;
    fn GetProcAddress(m: *mut c_void, name: *const u8) -> *const c_void;
    fn LoadLibraryExW(name: *const u16, file: *mut c_void, flags: u32) -> *mut c_void;
    fn GetEnvironmentVariableW(name: *const u16, buf: *mut u16, size: u32) -> u32;
    fn CreateFileW(
        name: *const u16,
        access: u32,
        share: u32,
        sa: *const c_void,
        creation: u32,
        flags: u32,
        tmpl: *mut c_void,
    ) -> *mut c_void;
    fn WriteFile(
        file: *mut c_void,
        buf: *const c_void,
        n: u32,
        wrote: *mut u32,
        overlapped: *mut c_void,
    ) -> i32;
    fn CloseHandle(file: *mut c_void) -> i32;
}

#[link(name = "ntdll")]
extern "system" {
    fn RtlCaptureStackBackTrace(skip: u32, count: u32, trace: *mut *mut c_void, hash: *mut u32) -> u16;
}

pub const MODULE: &str = env!("RTC_PROXY_MODULE");
const LOAD_LIBRARY_SEARCH_SYSTEM32: u32 = 0x0000_0800;

static TRACE_FILE: AtomicUsize = AtomicUsize::new(0);
static TRACE_STATE: AtomicU32 = AtomicU32::new(0);

pub fn dispatch(idx: usize, args: [u64; 4]) -> u64 {
    let slot = &SLOTS[idx];
    let n = slot.calls.fetch_add(1, Relaxed);
    poke_layer();
    let ret = run(slot, args);
    sample(slot, n, args, ret);
    emit_trace(slot, args, ret);
    ret
}

pub fn note(idx: usize, args: [u64; 4], ret: u64) {
    let Some(slot) = SLOTS.get(idx) else { return };
    let n = slot.calls.fetch_add(1, Relaxed);
    poke_layer();
    sample(slot, n, args, ret);
    emit_trace(slot, args, ret);
}

fn push<const N: usize>(buf: &mut [u8; N], n: &mut usize, s: &[u8]) {
    for &b in s {
        if *n < N - 1 {
            buf[*n] = b;
            *n += 1;
        }
    }
}

fn push_hex<const N: usize>(buf: &mut [u8; N], n: &mut usize, v: u64) {
    const HEX: &[u8; 16] = b"0123456789abcdef";
    let mut shift = 60;
    let mut started = false;
    while shift >= 0 {
        let d = ((v >> shift) & 0xF) as usize;
        if d != 0 || started || shift == 0 {
            started = true;
            push(buf, n, &HEX[d..d + 1]);
        }
        if shift == 0 { break; }
        shift -= 4;
    }
}

pub fn trace_dir(override_dir: Option<&str>, local_appdata: Option<&str>) -> Option<String> {
    fn clean(s: &str) -> &str {
        s.trim()
            .trim_matches('"')
            .trim_end_matches(|c| c == '\\' || c == '/')
    }
    if let Some(d) = override_dir {
        let d = clean(d);
        if !d.is_empty() {
            return Some(d.to_string());
        }
    }
    let base = clean(local_appdata?);
    if base.is_empty() {
        return None;
    }
    Some(format!("{}\\rtc\\logs", base))
}

pub fn trace_path(dir: &str, module: &str) -> String {
    format!(
        "{}\\proxy-{}.log",
        dir.trim_end_matches(|c| c == '\\' || c == '/'),
        module
    )
}

fn to_wide(s: &str, buf: &mut [u16]) -> usize {
    let mut n = 0usize;
    for u in s.encode_utf16() {
        if n + 1 >= buf.len() {
            return 0;
        }
        buf[n] = u;
        n += 1;
    }
    buf[n] = 0;
    n
}

fn env_str(name: &str) -> Option<String> {
    std::env::var(name).ok()
}

fn open_trace() -> *mut c_void {
    let dir = match trace_dir(
        env_str("RTC_PROXY_TRACE_DIR").as_deref(),
        env_str("LOCALAPPDATA").as_deref(),
    ) {
        Some(d) => d,
        None => {
            TRACE_STATE.store(2, Release);
            return null_mut();
        }
    };

    if std::fs::create_dir_all(&dir).is_err() {
        TRACE_STATE.store(2, Release);
        return null_mut();
    }
    let path = trace_path(&dir, MODULE);
    let mut wide = [0u16; 512];
    if to_wide(&path, &mut wide) == 0 {
        TRACE_STATE.store(2, Release);
        return null_mut();
    }
    let file = unsafe {

        CreateFileW(wide.as_ptr(), 0x0010_0004, 3, std::ptr::null(), 2, 0x80, std::ptr::null_mut())
    };
    if file.is_null() {
        TRACE_STATE.store(2, Release);
        return std::ptr::null_mut();
    }
    TRACE_FILE.store(file as usize, Release);
    file
}

fn trace_handle() -> *mut c_void {
    let h = TRACE_FILE.load(Acquire);
    if h != 0 {
        return h as *mut c_void;
    }
    if TRACE_STATE.compare_exchange(0, 1, AcqRel, Acquire).is_err() {
        return TRACE_FILE.load(Acquire) as *mut c_void;
    }
    open_trace()
}

/// Per-call trace gate (`RTC_DIAG_TRACE`, default OFF): lives here because
/// runtime.rs compiles into every module (typed_common does not — cred_x).
/// Cold paths use `typed_common::trace_try`, which stays always-on.
fn trace_gate_on(v: Option<&str>) -> bool {
    v.map(str::trim) == Some("1")
}

pub fn trace_enabled() -> bool {
    static ON: std::sync::OnceLock<bool> = std::sync::OnceLock::new();
    *ON.get_or_init(|| trace_gate_on(std::env::var("RTC_DIAG_TRACE").ok().as_deref()))
}

fn emit_trace(slot: &Slot, args: [u64; 4], ret: u64) {
    if !trace_enabled() {
        return;
    }
    let h = trace_handle();
    if h.is_null() {
        return;
    }
    let mut buf = [0u8; 512];
    let mut n = 0usize;
    push(&mut buf, &mut n, b"CALL ");
    push(&mut buf, &mut n, MODULE.as_bytes());
    push(&mut buf, &mut n, b" ");
    push(&mut buf, &mut n, unsafe { cstr(slot.name) });
    for i in 0..4 {
        push(&mut buf, &mut n, b" a");
        push(&mut buf, &mut n, &[(b'0' + i as u8)]);
        push(&mut buf, &mut n, b"=0x");
        push_hex(&mut buf, &mut n, args[i]);
    }
    push(&mut buf, &mut n, b" ret=0x");
    push_hex(&mut buf, &mut n, ret);
    push(&mut buf, &mut n, b"\n");
    let mut wrote = 0u32;
    unsafe {
        WriteFile(h, buf.as_ptr() as *const c_void, n as u32, &mut wrote, std::ptr::null_mut());
    }
}

pub fn typed_ret(idx: usize, args: [u64; 4]) -> u64 {
    match SLOTS.get(idx) {
        Some(s) => effective_ret(s, args),
        None => 0,
    }
}

fn run(slot: &Slot, args: [u64; 4]) -> u64 {
    if slot.kind == KIND_FORWARD && fwd_enabled(slot) {
        if let Some(v) = forward(slot, args) {
            slot.fwd_hits.fetch_add(1, Relaxed);
            return v;
        }
    }
    effective_ret(slot, args)
}

fn effective_ret(slot: &Slot, args: [u64; 4]) -> u64 {
    if slot.ret_ready.load(Acquire) == 0 {
        let (k, v) = env_override(slot).unwrap_or((slot.default_ret_kind, slot.default_ret_val));
        slot.ret_kind.store(k, Relaxed);
        slot.ret_val.store(v, Relaxed);
        slot.ret_ready.store(1, Release);
    }
    match slot.ret_kind.load(Relaxed) {
        RET_ARG0 => args[0],
        _ => slot.ret_val.load(Relaxed),
    }
}

struct Buf16 {
    a: [u16; 192],
    n: usize,
}
impl Buf16 {
    fn push(&mut self, c: u8) {
        if self.n < 191 {
            self.a[self.n] = c as u16;
            self.n += 1;
        }
    }
}

fn sanitize(b: u8) -> u8 {
    if b.is_ascii_alphanumeric() {
        b.to_ascii_uppercase()
    } else {
        b'_'
    }
}

unsafe fn cstr<'a>(p: *const u8) -> &'a [u8] {
    if p.is_null() {
        return &[];
    }
    let mut n = 0usize;
    while *p.add(n) != 0 {
        n += 1;
    }
    std::slice::from_raw_parts(p, n)
}

fn slot_env(prefix: &[u8], slot: &Slot) -> Option<String> {
    let mut name = Buf16 { a: [0; 192], n: 0 };
    for b in prefix {
        name.push(*b);
    }
    for b in MODULE.bytes() {
        name.push(sanitize(b));
    }
    name.push(b'_');
    for &b in unsafe { cstr(slot.name) } {
        name.push(sanitize(b));
    }
    let mut val = [0u16; 48];
    let len = unsafe { GetEnvironmentVariableW(name.a.as_ptr(), val.as_mut_ptr(), 48) } as usize;
    if len == 0 || len >= 48 {
        return None;
    }
    let mut bytes = [0u8; 48];
    for i in 0..len {
        bytes[i] = if val[i] < 128 { val[i] as u8 } else { b'?' };
    }
    Some(String::from_utf8_lossy(&bytes[..len]).trim().to_string())
}

pub fn forward_flag_accepts(v: Option<&str>) -> bool {
    matches!(v.map(str::trim), Some("1"))
}

fn fwd_enabled(slot: &Slot) -> bool {
    forward_flag_accepts(slot_env(b"RTC_PROXY_FWD_", slot).as_deref())
}

pub fn forward_enabled_for(symbol: &str) -> bool {
    let mut name = String::from("RTC_PROXY_FWD_");
    for b in MODULE.bytes() {
        name.push(sanitize(b) as char);
    }
    name.push('_');
    for b in symbol.bytes() {
        name.push(sanitize(b) as char);
    }
    forward_flag_accepts(std::env::var(&name).ok().as_deref())
}

fn env_override(slot: &Slot) -> Option<(u32, u64)> {
    let s = slot_env(b"RTC_PROXY_RET_", slot)?;
    if s.eq_ignore_ascii_case("arg0") {
        return Some((RET_ARG0, 0));
    }
    if s.eq_ignore_ascii_case("zero") || s.eq_ignore_ascii_case("false") || s.eq_ignore_ascii_case("null") {
        return Some((RET_CONST, 0));
    }
    if s.eq_ignore_ascii_case("true") {
        return Some((RET_CONST, 1));
    }
    let v = if let Some(h) = s.strip_prefix("0x").or_else(|| s.strip_prefix("0X")) {
        u64::from_str_radix(h, 16).ok()?
    } else if s.starts_with('-') {
        s.parse::<i64>().ok()? as u64
    } else {
        s.parse::<u64>().ok()?
    };
    Some((RET_CONST, v))
}

fn dump_arg0_enabled() -> bool {
    forward_flag_accepts(std::env::var("RTC_PROXY_FWD_DUMP").ok().as_deref())
}

#[repr(C)]
struct Mbi {
    base: usize,
    alloc_base: usize,
    alloc_protect: u32,
    _pad0: u32,
    region_size: usize,
    state: u32,
    protect: u32,
    ty: u32,
    _pad1: u32,
}

#[link(name = "kernel32")]
extern "system" {
    fn VirtualQuery(addr: *const c_void, out: *mut Mbi, len: usize) -> usize;
}

fn readable_len(addr: usize, want: usize) -> usize {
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
        let readable = m.state == 0x1000 && (m.protect & 0x101) == 0 && (m.protect & 0xEE) != 0;
        if !readable {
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

fn emit_arg0_dump(slot: &Slot, args: [u64; 4]) {
    let p = args[0] as usize;
    let n = readable_len(p, 0x40);
    if n == 0 {
        emit_trace_line(slot, b" arg0_dump=<unreadable>");
        return;
    }

    let mut tail = [0u8; 160];
    let mut m = 0usize;
    push(&mut tail, &mut m, b" arg0_dump=");
    let bytes = unsafe { core::slice::from_raw_parts(p as *const u8, n) };
    for &b in bytes {
        const HEX: &[u8; 16] = b"0123456789abcdef";
        push(&mut tail, &mut m, &[HEX[(b >> 4) as usize]]);
        push(&mut tail, &mut m, &[HEX[(b & 0xF) as usize]]);
    }
    emit_trace_line(slot, &tail[..m]);
}

fn emit_trace_line(slot: &Slot, tail: &[u8]) {
    if !trace_enabled() {
        return;
    }
    let h = trace_handle();
    if h.is_null() {
        return;
    }
    let mut buf = [0u8; 512];
    let mut n = 0usize;
    push(&mut buf, &mut n, b"CALL ");
    push(&mut buf, &mut n, MODULE.as_bytes());
    push(&mut buf, &mut n, b" ");
    push(&mut buf, &mut n, unsafe { cstr(slot.name) });
    push(&mut buf, &mut n, tail);
    push(&mut buf, &mut n, b"\n");
    let mut wrote = 0u32;
    unsafe {
        WriteFile(h, buf.as_ptr() as *const c_void, n as u32, &mut wrote, std::ptr::null_mut());
    }
}

fn forward(slot: &Slot, args: [u64; 4]) -> Option<u64> {
    if dump_arg0_enabled() {
        emit_arg0_dump(slot, args);
    }
    let mut p = slot.fwd_fn.load(Relaxed);
    if p == usize::MAX {
        return None;
    }
    if p == 0 {
        p = resolve_fwd(slot);
        slot.fwd_fn.store(if p == 0 { usize::MAX } else { p }, Relaxed);
        if p == 0 {
            return None;
        }
    }
    let f: extern "system" fn(u64, u64, u64, u64) -> u64 = unsafe { std::mem::transmute(p) };
    Some(f(args[0], args[1], args[2], args[3]))
}

fn resolve_fwd(slot: &Slot) -> usize {
    let spec = unsafe { cstr(slot.fwd) };
    let Some(pos) = spec.iter().position(|&b| b == b'!') else { return 0 };
    let (dll, func) = (&spec[..pos], &spec[pos + 1..]);
    if dll.is_empty() || dll.len() > 100 || func.is_empty() || func.len() > 100 {
        return 0;
    }
    let mut wide = [0u16; 128];
    for (i, &b) in dll.iter().enumerate() {
        wide[i] = b as u16;
    }
    let mut fname = [0u8; 128];
    fname[..func.len()].copy_from_slice(func);
    unsafe {

        let h = LoadLibraryExW(wide.as_ptr(), null_mut(), LOAD_LIBRARY_SEARCH_SYSTEM32);
        if h.is_null() {
            return 0;
        }
        GetProcAddress(h, fname.as_ptr()) as usize
    }
}

pub fn resolve_system32_export(dll: &str, export: &[u8]) -> Option<usize> {
    if dll.is_empty() || dll.len() > 100 || export.is_empty() || export.len() > 120 {
        return None;
    }
    let mut wide = [0u16; 128];
    for (i, b) in dll.bytes().enumerate() {
        wide[i] = b as u16;
    }
    let mut fname = [0u8; 128];
    fname[..export.len()].copy_from_slice(export);
    unsafe {

        let h = LoadLibraryExW(wide.as_ptr(), null_mut(), LOAD_LIBRARY_SEARCH_SYSTEM32);
        if h.is_null() {
            return None;
        }
        let p = GetProcAddress(h, fname.as_ptr()) as usize;
        if p == 0 {
            None
        } else {
            Some(p)
        }
    }
}

fn sample(slot: &Slot, n: u64, args: [u64; 4], ret: u64) {
    let i = n as usize;
    if i >= SAMPLES {
        return;
    }
    let s = &slot.samples[i];
    for k in 0..4 {
        s.args[k].store(args[k], Relaxed);
    }
    s.ret.store(ret, Relaxed);
    s.caller_rva.store(caller_rva(), Relaxed);
}

static IMG_BASE: AtomicUsize = AtomicUsize::new(0);
static IMG_SIZE: AtomicUsize = AtomicUsize::new(0);

fn image_range() -> (usize, usize) {
    let b = IMG_BASE.load(Acquire);
    if b != 0 {
        return (b, IMG_SIZE.load(Relaxed));
    }
    unsafe {
        let base = GetModuleHandleW(std::ptr::null()) as usize;
        if base == 0 {
            return (0, 0);
        }
        let lfanew = ((base + 0x3C) as *const u32).read_unaligned() as usize;

        let size = ((base + lfanew + 24 + 56) as *const u32).read_unaligned() as usize;
        IMG_SIZE.store(size, Relaxed);
        IMG_BASE.store(base, Release);
        (base, size)
    }
}

#[inline(never)]
fn caller_rva() -> u64 {
    let (base, size) = image_range();
    if base == 0 {
        return 0;
    }
    let mut frames = [null_mut::<c_void>(); 12];
    let n = unsafe { RtlCaptureStackBackTrace(1, 12, frames.as_mut_ptr(), null_mut()) } as usize;
    for f in &frames[..n.min(12)] {
        let a = *f as usize;
        if a >= base && a < base + size {
            return (a - base) as u64;
        }
    }
    0
}

const fn wide_layer_name() -> [u16; 14] {
    let s = b"rtc_layer.dll\0";
    let mut out = [0u16; 14];
    let mut i = 0;
    while i < 14 {
        out[i] = s[i] as u16;
        i += 1;
    }
    out
}
static LAYER_DLL: [u16; 14] = wide_layer_name();
static LAYER_POKED: AtomicU32 = AtomicU32::new(0);
static LAYER_TRIES: AtomicU32 = AtomicU32::new(0);

fn poke_layer() {
    if LAYER_POKED.load(Relaxed) != 0 {
        return;
    }

    let t = LAYER_TRIES.fetch_add(1, Relaxed);
    if t >= 64 && t % 4096 != 0 {
        return;
    }
    unsafe {
        let h = GetModuleHandleW(LAYER_DLL.as_ptr());
        if h.is_null() {
            return;
        }

        if LAYER_POKED.compare_exchange(0, 1, AcqRel, Relaxed).is_err() {
            return;
        }
        let p = GetProcAddress(h, b"rtc_layer_poke\0".as_ptr());
        if !p.is_null() {
            let f: extern "C" fn() = std::mem::transmute(p);
            f();
        }
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn abi_copies_are_byte_identical() {
        let proxy = include_str!("../../../shared/proxy_abi.rs").replace("\r\n", "\n");
        let layer =
            include_str!("../../../../rtc/crates/shared/proxy_abi.rs").replace("\r\n", "\n");
        assert_eq!(proxy, layer, "proxy/shared/proxy_abi.rs and rtc/crates/shared/proxy_abi.rs diverged");
    }

    #[test]
    fn trace_gate_is_default_off() {
        assert!(!trace_gate_on(None));
        assert!(!trace_gate_on(Some("0")));
        assert!(!trace_gate_on(Some("anything")));
        assert!(trace_gate_on(Some("1")));
        assert!(trace_gate_on(Some(" 1 ")));
    }

    #[test]
    fn forward_is_opt_in_only() {
        assert!(!forward_flag_accepts(None));
        assert!(!forward_flag_accepts(Some("")));
        assert!(!forward_flag_accepts(Some("0")));
        assert!(!forward_flag_accepts(Some("true")));
        assert!(!forward_flag_accepts(Some("yes")));
        assert!(forward_flag_accepts(Some("1")));
        assert!(forward_flag_accepts(Some(" 1 ")));
    }

    #[test]
    fn override_directory_wins_and_trailing_separators_are_trimmed() {        assert_eq!(
            trace_dir(Some("D:\\traces\\"), Some("C:\\Users\\x\\AppData\\Local")).as_deref(),
            Some("D:\\traces")
        );
    }

    #[test]
    fn quoted_override_is_unquoted() {
        assert_eq!(
            trace_dir(Some("\"D:\\a b\\\""), None).as_deref(),
            Some("D:\\a b")
        );
    }

    #[test]
    fn blank_override_falls_back_to_local_appdata() {
        assert_eq!(
            trace_dir(Some("   "), Some("C:\\Users\\x\\AppData\\Local")).as_deref(),
            Some("C:\\Users\\x\\AppData\\Local\\rtc\\logs")
        );
    }

    #[test]
    fn no_directory_can_be_derived_means_trace_off() {
        assert_eq!(trace_dir(None, None), None);
        assert_eq!(trace_dir(Some(""), Some("")), None);
        assert_eq!(trace_dir(None, Some("  ")), None);
    }

    #[test]
    fn trace_path_is_one_file_per_module() {
        assert_eq!(trace_path("D:\\traces\\", "gfx_x"), "D:\\traces\\proxy-gfx_x.log");
        assert_eq!(trace_path("D:\\traces", "alloc_shim"), "D:\\traces\\proxy-alloc_shim.log");
    }

    #[test]
    fn wide_encoding_is_nul_terminated() {
        let mut buf = [0u16; 16];
        assert_eq!(to_wide("abc", &mut buf), 3);
        assert_eq!(buf[3], 0);
    }

    #[test]
    fn wide_encoding_reports_overflow_instead_of_truncating() {
        let mut buf = [0u16; 4];
        assert_eq!(to_wide("abcd", &mut buf), 0);
        let mut exact = [0u16; 4];
        assert_eq!(to_wide("abc", &mut exact), 3);
    }
}
