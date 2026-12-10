
#[cfg(windows)]
use core::ffi::c_void;
use core::mem::{offset_of, size_of};
use std::sync::OnceLock;

use crate::typed_common::*;

pub const CONSOLE_FLAG_MASK: u32 = 0xff00_0000;

#[repr(C)]
#[derive(Clone, Copy)]
pub struct RootSignatureDesc {
    pub num_parameters: u32,
    pub parameters: *const c_void,
    pub num_static_samplers: u32,
    pub static_samplers: *const c_void,
    pub flags: u32,
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct VersionedDesc {
    pub version: u32,
    pub _pad: u32,
    pub desc: RootSignatureDesc,
}

const _: () = {
    assert!(size_of::<RootSignatureDesc>() == 40);
    assert!(offset_of!(RootSignatureDesc, num_parameters) == 0);
    assert!(offset_of!(RootSignatureDesc, parameters) == 8);
    assert!(offset_of!(RootSignatureDesc, num_static_samplers) == 16);
    assert!(offset_of!(RootSignatureDesc, static_samplers) == 24);
    assert!(offset_of!(RootSignatureDesc, flags) == 32);
    assert!(size_of::<VersionedDesc>() == 48);
    assert!(offset_of!(VersionedDesc, version) == 0);
    assert!(offset_of!(VersionedDesc, desc) == 8);
    assert!(offset_of!(VersionedDesc, desc) + offset_of!(RootSignatureDesc, flags) == 0x28);
};

pub fn mask_console_flags(flags: u32) -> (u32, u32) {
    (flags & !CONSOLE_FLAG_MASK, flags & CONSOLE_FLAG_MASK)
}

// E8: cold field census at the forward point (<= 16 lines per process). No pointer is dereferenced
// here: readable_len uses VirtualQuery, and the byte counts are probe sizes derived from the
// public structs (root parameter 24 B, static sampler 52 B as laid out in d3d12_xs.h).
fn rootdesc_dump(desc: &VersionedDesc, stage: &str) {
    use core::sync::atomic::{AtomicU32, Ordering::Relaxed};
    static COUNT: AtomicU32 = AtomicU32::new(0);
    if COUNT.fetch_add(1, Relaxed) >= 16 {
        return;
    }
    let nparam = desc.desc.num_parameters as usize;
    let nsamp = desc.desc.num_static_samplers as usize;
    let pbytes = nparam.saturating_mul(24).min(4096);
    let sbytes = nsamp.saturating_mul(52).min(4096);
    trace_try(&format!(
        "ROOTDESC stage={stage} ver={:#x} nparam={} pparam={:#x} nsamp={} psamp={:#x} \
         flags={:#x} params_ok={}/{} samp_ok={}/{}",
        desc.version,
        nparam,
        desc.desc.parameters as usize,
        nsamp,
        desc.desc.static_samplers as usize,
        desc.desc.flags,
        readable_len(desc.desc.parameters as usize, pbytes),
        pbytes,
        readable_len(desc.desc.static_samplers as usize, sbytes),
        sbytes
    ));
}

const SYMBOL: &str = "D3D12SerializeVersionedRootSignature";

fn fwd_on() -> bool {
    crate::runtime::forward_enabled_for(SYMBOL)
}

#[cfg(windows)]
fn rs_dump_enabled() -> bool {
    static FLAG: OnceLock<bool> = OnceLock::new();
    *FLAG.get_or_init(|| {
        std::env::var("RTC_ROOT_SIG_DUMP").map(|v| v.trim() == "1").unwrap_or(false)
    })
}

#[cfg(windows)]
unsafe fn dump_root_sig_blob(pp_blob: *mut *mut c_void, hr: i32) {
    use core::sync::atomic::{AtomicU32, Ordering::Relaxed};
    static SEQ: AtomicU32 = AtomicU32::new(0);
    if !rs_dump_enabled() || hr < 0 || pp_blob.is_null() {
        return;
    }
    let blob = unsafe { *pp_blob };
    if blob.is_null() {
        return;
    }
    let vt = unsafe { *(blob as *const *const usize) };
    let get_ptr: unsafe extern "system" fn(*mut c_void) -> *const u8 =
        unsafe { core::mem::transmute(*vt.add(3)) };
    let get_size: unsafe extern "system" fn(*mut c_void) -> usize =
        unsafe { core::mem::transmute(*vt.add(4)) };
    let p = unsafe { get_ptr(blob) };
    let n = unsafe { get_size(blob) };
    if p.is_null() || n == 0 || n > 0x1_0000 {
        return;
    }
    let dir = std::env::var("RTC_PROXY_TRACE_DIR")
        .ok()
        .filter(|d| !d.is_empty())
        .or_else(|| std::env::var("LOCALAPPDATA").ok().map(|d| format!("{d}\\rtc\\logs")));
    let Some(dir) = dir else { return };
    let _ = std::fs::create_dir_all(&dir);
    let seq = SEQ.fetch_add(1, Relaxed) + 1;
    let bytes = unsafe { core::slice::from_raw_parts(p, n) };
    let path = format!("{dir}\\rs-{seq}-{n:#x}.bin");
    let _ = std::fs::write(&path, bytes);
    trace(&format!("CALL typed D3D12SerializeVersionedRootSignature blob dumped size={n:#x} to {path}"));
}

#[cfg(windows)]
type SerializeVersioned =
    unsafe extern "system" fn(*const VersionedDesc, *mut *mut c_void, *mut *mut c_void) -> i32;

#[cfg(windows)]
fn host_serialize() -> Option<SerializeVersioned> {

    static FN: OnceLock<Option<usize>> = OnceLock::new();
    let addr = *FN.get_or_init(|| {
        crate::runtime::resolve_system32_export("d3d12.dll", b"D3D12SerializeVersionedRootSignature\0")
    });
    addr.map(|a| unsafe { core::mem::transmute::<usize, SerializeVersioned>(a) })
}

#[cfg(windows)]
#[cfg(rtc_module = "gfx_x")]
#[no_mangle]
pub unsafe extern "system" fn rtc_typed_d3d12_serialize_versioned_root_signature(
    desc: *const VersionedDesc,
    pp_blob: *mut *mut c_void,
    pp_error_blob: *mut *mut c_void,
) -> i32 {
    let _pol = ensure_init();
    let seq = set_last_call(CALL_GFX_ROOT_SIG);

    if desc.is_null() {
        trace("CALL typed D3D12SerializeVersionedRootSignature a0=0x0 | E_INVALIDARG (null desc)");
        ledger_ret(seq, E_INVALIDARG as i64);
        return E_INVALIDARG;
    }

    let raw = read_bytes_guarded(desc as usize, size_of::<VersionedDesc>());
    if raw.len() < size_of::<VersionedDesc>() {
        trace(&format!(
            "CALL typed D3D12SerializeVersionedRootSignature a0={:#x} | E_INVALIDARG \
             (desc unreadable: {} of {} bytes) | caller={}",
            desc as usize,
            raw.len(),
            size_of::<VersionedDesc>(),
            crate::diag_veh::backtrace_string(0, 4),
        ));
        ledger_ret(seq, E_INVALIDARG as i64);
        return E_INVALIDARG;
    }

    let d: VersionedDesc = unsafe { core::ptr::read_unaligned(desc) };
    let (flags_pc, flags_dropped) = mask_console_flags(d.desc.flags);
    rootdesc_dump(&d, "console");

    let mut masked = d;
    masked.desc.flags = flags_pc;
    let masked_ptr: *const VersionedDesc = &masked;

    let head = format!(
        "version={:#x} num_params={} params={:#x} num_samplers={} samplers={:#x} \
         flags={:#x}->{:#x} dropped={:#x}",
        d.version,
        d.desc.num_parameters,
        d.desc.parameters as usize,
        d.desc.num_static_samplers,
        d.desc.static_samplers as usize,
        d.desc.flags,
        flags_pc,
        flags_dropped,
    );

    if !fwd_on() {

        trace(&format!(
            "CALL typed D3D12SerializeVersionedRootSignature a0={:#x} | {head} | forward=OFF \
             grade=UNKNOWN hr={:#010x} reason=\"RTC_PROXY_FWD_GFX_X_D3D12SERIALIZEVERSIONEDROOTSIGNATURE is off; masked forward not taken, \
             out-params untouched\" | caller={}",
            desc as usize,
            E_NOTIMPL as u32,
            crate::diag_veh::backtrace_string(0, 4),
        ));
        ledger_ret(seq, E_NOTIMPL as i64);
        return E_NOTIMPL;
    }

    let Some(f) = host_serialize() else {
        trace(&format!(
            "CALL typed D3D12SerializeVersionedRootSignature a0={:#x} | {head} | forward=ON \
             grade=UNKNOWN hr={:#010x} reason=\"System32 d3d12.dll has no such export\"",
            desc as usize,
            E_NOTIMPL as u32,
        ));
        ledger_ret(seq, E_NOTIMPL as i64);
        return E_NOTIMPL;
    };

    let hr = unsafe { f(masked_ptr, pp_blob, pp_error_blob) };
    unsafe { dump_root_sig_blob(pp_blob, hr) };
    trace(&format!(
        "CALL typed D3D12SerializeVersionedRootSignature a0={:#x} | {head} | forward=ON \
         grade=MEASURED hr={:#010x} blob_out={:#x} err_out={:#x} reason=\"console flag bits dropped in a \
         copy, then System32 d3d12.dll; nested structures passed through unchanged (UNKNOWN)\" | caller={}",
        desc as usize,
        hr as u32,
        if pp_blob.is_null() { 0 } else { unsafe { *pp_blob as usize } },
        if pp_error_blob.is_null() { 0 } else { unsafe { *pp_error_blob as usize } },
        crate::diag_veh::backtrace_string(0, 4),
    ));
    ledger_ret(seq, hr as i64);
    hr
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn layout_matches_the_versioned_desc() {
        assert_eq!(size_of::<VersionedDesc>(), 48);
        assert_eq!(offset_of!(VersionedDesc, desc), 8);
        assert_eq!(offset_of!(VersionedDesc, desc) + offset_of!(RootSignatureDesc, flags), 0x28);
    }

    #[test]
    fn console_bits_are_dropped_and_the_rest_kept() {

        assert_eq!(mask_console_flags(0x0300_0000), (0x0000_0000, 0x0300_0000));

        assert_eq!(mask_console_flags(0x0000_0001), (0x0000_0001, 0));

        assert_eq!(mask_console_flags(0x0300_0201), (0x0000_0201, 0x0300_0000));
        assert_eq!(mask_console_flags(0), (0, 0));
        assert_eq!(CONSOLE_FLAG_MASK, 0xff00_0000);
    }

    #[test]
    fn forward_flag_is_opt_in_only() {

        use crate::runtime::forward_flag_accepts;
        assert!(!forward_flag_accepts(None));
        assert!(!forward_flag_accepts(Some("")));
        assert!(!forward_flag_accepts(Some("0")));
        assert!(!forward_flag_accepts(Some("true")));
        assert!(forward_flag_accepts(Some("1")));
        assert!(forward_flag_accepts(Some(" 1 ")));
    }
}
