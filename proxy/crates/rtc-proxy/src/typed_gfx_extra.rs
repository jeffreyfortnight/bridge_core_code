
#[cfg(windows)]
use core::ffi::c_void;
use crate::typed_common::*;

const SLOT_QI: usize = 0;

const SLOT_RELEASE: usize = 1;

const SLOT_COPY: usize = 8;

// P-0044, from the trusted local GDKX xg_xs.h `XGTextureAddressComputer`
// (vendored in gdkx/): AddRef 0, Release 1, GetResourceLayout 2,
// GetResourceSizeBytes 3, GetResourceBaseAlignmentBytes 4,
// GetMipLevelOffsetBytes 5, GetTexelElementOffsetBytes 6, GetTexelCoordinate 7,
// CopyIntoSubresource 8, CopyFromSubresource 9, GetResourceTiling 10,
// GetTextureViewDescriptor 11, IsTiledResource 12, GetSwizzlePatternInfo 13.
// Our current table has only 9 slots, so slot 10 is an out-of-bounds read.
const XG_SLOT_GET_RESOURCE_TILING: usize = 10;
const XG_EXPECTED_VTBL_SLOTS: usize = 14;

const COPY_CAP: usize = 64 << 20;

#[repr(C)]
pub struct Computer {
    vtbl: *const usize,
}

extern "system" fn notimpl(_this: *mut c_void) -> u64 {
    E_NOTIMPL as u32 as u64
}

extern "system" fn release(_this: *mut Computer) -> u64 {
    0
}

extern "system" fn qi(_this: *mut Computer, iid: *const u8, out: *mut *mut c_void) -> u64 {
    let bytes = read_bytes_guarded(iid as usize, 16);
    trace(&format!(
        "TEX_COMPUTER QueryInterface iid={} out={out:p} -> E_NOINTERFACE (own IID not documented)",
        hex(&bytes)
    ));
    if !out.is_null() && writable_len(out as usize, 8) >= 8 {
        unsafe { core::ptr::write(out, core::ptr::null_mut()) };
    }
    E_NOINTERFACE as u32 as u64
}

fn copy_plan(total: usize, row: usize) -> (usize, usize, usize) {
    if row == 0 || total < row {
        return (total, 0, 0);
    }
    let rows = total / row;
    (rows * row, rows, total - rows * row)
}

extern "system" fn copy_linear(
    _this: *mut Computer,
    dst: *mut u8,
    x: u64,
    y: u64,
    src: *const u8,

    row_bytes: u32,
    total_bytes: u32,
) -> u64 {
    let total = (total_bytes as usize).min(COPY_CAP);
    let (want, _, tail) = copy_plan(total, row_bytes as usize);
    let readable = readable_len(src as usize, want);
    let writable = if dst.is_null() { 0 } else { writable_len(dst as usize, want) };
    let n = want.min(readable).min(writable);
    trace(&format!(
        "TEX_COMPUTER copy dst={dst:p} x={x} y={y} src={src:p} row=0x{row_bytes:x} total=0x{total_bytes:x} \
         plan=0x{want:x} tail=0x{tail:x} readable=0x{readable:x} writable=0x{writable:x} copied=0x{n:x}"
    ));
    if dst.is_null() {
        trace("TEX_COMPUTER copy dst=null -> E_POINTER (nothing written)");
        return E_POINTER as u32 as u64;
    }
    if want == 0 {
        return 0;
    }
    if readable < want || writable < want {
        trace(&format!(
            "TEX_COMPUTER copy refused: want=0x{want:x} readable=0x{readable:x} writable=0x{writable:x}; nothing written"
        ));
        return E_INVALIDARG as u32 as u64;
    }
    if y != 0 {
        trace(&format!(
            "TEX_COMPUTER copy surface index y={y}: src is treated as that surface's base (HYPOTHESIS)"
        ));
    }
    let row = row_bytes as usize;
    let rows = if row == 0 { 0 } else { want / row };
    if rows > 1 {
        for i in 0..rows {
            unsafe { core::ptr::copy_nonoverlapping(src.add(i * row), dst.add(i * row), row) };
        }
    } else {
        unsafe { core::ptr::copy_nonoverlapping(src, dst, want) };
    }
    0
}

fn vtbl() -> &'static [usize; SLOT_COPY + 1] {
    static V: std::sync::OnceLock<[usize; SLOT_COPY + 1]> = std::sync::OnceLock::new();
    V.get_or_init(|| {
        let mut v = [notimpl as usize; SLOT_COPY + 1];
        v[SLOT_QI] = qi as usize;
        v[SLOT_RELEASE] = release as usize;
        v[SLOT_COPY] = copy_linear as usize;
        v
    })
}

#[no_mangle]
pub extern "system" fn rtc_typed_xg_create_texture_computer(
    state: *mut c_void,
    out: *mut *mut Computer,
    desc: *const u8,
) -> i32 {
    let _ = ensure_init();
    set_last_call(CALL_XG_TEX_COMPUTER);
    let linear = std::env::var("RTC_TEX_COMPUTER").map(|v| v == "linear").unwrap_or(false);
    let bytes = read_bytes_guarded(desc as usize, 0x30);
    trace(&format!(
        "CALL XGCreateTextureComputer state={state:p} out={out:p} desc={desc:p} mode={} desc_bytes={}",
        if linear { "linear" } else { "notimpl" },
        hex(&bytes)
    ));
    if !linear {
        return E_NOTIMPL;
    }
    if out.is_null() {
        return E_POINTER;
    }

    let obj = Box::into_raw(Box::new(Computer { vtbl: vtbl().as_ptr() }));
    unsafe { *out = obj };
    trace(&format!("XGCreateTextureComputer -> obj={obj:p} vtbl={:p}", vtbl().as_ptr()));
    S_OK
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn header_contract_puts_get_resource_tiling_at_plus_0x50() {
        assert_eq!(XG_EXPECTED_VTBL_SLOTS, 14);
        assert_eq!(XG_SLOT_GET_RESOURCE_TILING * core::mem::size_of::<usize>(), 0x50);
    }

    #[test]
    fn vtable_is_honest() {
        assert_eq!(vtbl()[SLOT_QI], qi as usize);
        assert_eq!(vtbl()[SLOT_RELEASE], release as usize);
        assert_eq!(vtbl()[SLOT_COPY], copy_linear as usize);
        assert!(vtbl().iter().all(|&p| p != 0));
        for (i, &p) in vtbl().iter().enumerate() {
            if i != SLOT_QI && i != SLOT_RELEASE && i != SLOT_COPY {
                assert_eq!(p, notimpl as usize, "slot {i} must be an honest E_NOTIMPL");
            }
        }
    }

    #[test]
    fn copy_plan_counts_whole_rows_and_tail() {
        assert_eq!(copy_plan(0x8000, 0x100), (0x8000, 128, 0));
        assert_eq!(copy_plan(0x8010, 0x100), (0x8000, 128, 0x10));
        assert_eq!(copy_plan(0x80, 0x100), (0x80, 0, 0));
        assert_eq!(copy_plan(0x8000, 0), (0x8000, 0, 0));
    }

    #[test]
    fn copy_plan_never_exceeds_the_input() {
        for total in [0usize, 1, 0xFF, 0x100, 0x8000, 0x8010] {
            for row in [0usize, 1, 0x100, 0x1000] {
                let (n, rows, tail) = copy_plan(total, row);
                assert!(n + tail <= total);
                if row != 0 && total >= row {
                    assert_eq!(n, rows * row);
                } else {
                    assert_eq!((n, rows), (total, 0));
                }
            }
        }
    }
}
