// P-0050: opt-in call trace for every slot of the 14-slot XG computer table.
//
// This is a table trampoline, not an image patch. The flag is read once; with the
// flag OFF the wrappers only forward the call. Return kinds are taken from the
// trusted local GDKX `xg_xs.h` (XGTextureAddressComputer, 14 virtual slots).
//
//   RTC_DIAG_XG_TRACE=1   enable the per-call line

use std::sync::OnceLock;

const E_NOTIMPL_RAW: u64 = 0x8000_4001;

/// Return kind by vtable slot, per `xg_xs.h` class XGTextureAddressComputer.
pub fn ret_kind(slot: usize) -> &'static str {
    match slot {
        0 | 1 => "ULONG",
        2 | 7 | 8 | 9 | 10 | 11 | 13 => "HRESULT",
        3 | 4 | 5 | 6 => "UINT64",
        12 => "bool",
        _ => "?",
    }
}

/// Slot names, in vtable order, per `xg_xs.h`.
pub fn slot_name(slot: usize) -> &'static str {
    match slot {
        0 => "AddRef",
        1 => "Release",
        2 => "GetResourceLayout",
        3 => "GetResourceSizeBytes",
        4 => "GetResourceBaseAlignmentBytes",
        5 => "GetMipLevelOffsetBytes",
        6 => "GetTexelElementOffsetBytes",
        7 => "GetTexelCoordinate",
        8 => "CopyIntoSubresource",
        9 => "CopyFromSubresource",
        10 => "GetResourceTiling",
        11 => "GetTextureViewDescriptor",
        12 => "IsTiledResource",
        13 => "GetSwizzlePatternInfo",
        _ => "?",
    }
}

/// An HRESULT returned through a UINT64 slot is a definite contract violation:
/// the title reads ~2.1 GiB where it asked for a byte count.
pub fn is_poison(slot: usize, ret: u64) -> bool {
    ret_kind(slot) == "UINT64" && ret == E_NOTIMPL_RAW
}

pub fn enabled() -> bool {
    static ON: OnceLock<bool> = OnceLock::new();
    *ON.get_or_init(|| {
        matches!(std::env::var("RTC_DIAG_XG_TRACE").ok().as_deref(), Some("1"))
    })
}

pub fn log_call<const N: usize>(this: *mut core::ffi::c_void, a1: u64, a2: u64, ret: u64) {
    if !enabled() {
        return;
    }
    let kind = ret_kind(N);
    crate::typed_common::trace(&format!(
        "XG_CALL slot={N} ({}) this={:#x} a1={a1:#x} a2={a2:#x} ret={ret:#x} kind={kind}",
        slot_name(N),
        this as usize
    ));
    if is_poison(N, ret) {
        crate::typed_common::trace(&format!("XG_POISON slot={N} kind={kind} ret={ret:#x}"));
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn header_slot_names_are_in_vtable_order() {
        let names: Vec<_> = (0..14).map(slot_name).collect();
        assert_eq!(
            names,
            [
                "AddRef",
                "Release",
                "GetResourceLayout",
                "GetResourceSizeBytes",
                "GetResourceBaseAlignmentBytes",
                "GetMipLevelOffsetBytes",
                "GetTexelElementOffsetBytes",
                "GetTexelCoordinate",
                "CopyIntoSubresource",
                "CopyFromSubresource",
                "GetResourceTiling",
                "GetTextureViewDescriptor",
                "IsTiledResource",
                "GetSwizzlePatternInfo",
            ]
        );
    }

    #[test]
    fn header_return_kinds_match_the_documented_slots() {
        for s in [3, 4, 5, 6] {
            assert_eq!(ret_kind(s), "UINT64");
        }
        for s in [2, 7, 8, 9, 10, 11, 13] {
            assert_eq!(ret_kind(s), "HRESULT");
        }
        assert_eq!(ret_kind(0), "ULONG");
        assert_eq!(ret_kind(12), "bool");
    }

    #[test]
    fn e_notimpl_in_a_uint64_slot_is_poison_but_inside_hresult_is_not() {
        assert!(is_poison(3, E_NOTIMPL_RAW));
        assert!(!is_poison(2, E_NOTIMPL_RAW));
        assert!(!is_poison(3, 0));
    }
}
