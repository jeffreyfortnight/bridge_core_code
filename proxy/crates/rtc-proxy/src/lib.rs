
#![allow(
    non_snake_case,
    non_camel_case_types,
    dead_code,
    clashing_extern_declarations,
    function_casts_as_integer
)]

#[path = "../../../shared/proxy_abi.rs"]
pub mod abi;
pub mod region_bridge;
pub mod runtime;

pub mod generated {
    include!(concat!(env!("OUT_DIR"), "/generated.rs"));
}

#[cfg(rtc_module = "alloc_shim")]
mod typed_alloc;
#[cfg(rtc_module = "alloc_shim")]
mod typed_alloc_xmem;
#[cfg(any(
    rtc_module = "alloc_shim",
    rtc_module = "gfx_x",
    rtc_module = "gfx_extra",
    rtc_module = "apu_x",
    rtc_module = "audio_x",
    rtc_module = "chad_x"
))]
mod typed_common;
#[cfg(rtc_module = "gfx_extra")]
mod hash_trace;
#[cfg(rtc_module = "gfx_extra")]
mod xg_trace;
#[cfg(rtc_module = "gfx_extra")]
mod typed_gfx_extra;
#[cfg(any(
    rtc_module = "alloc_shim",
    rtc_module = "gfx_x",
    rtc_module = "gfx_extra",
    rtc_module = "apu_x",
    rtc_module = "audio_x",
    rtc_module = "chad_x"
))]
mod diag_veh;
#[cfg(rtc_module = "gfx_x")]
mod code_scan;
#[cfg(rtc_module = "gfx_x")]
mod devwrap;
#[cfg(rtc_module = "gfx_x")]
mod descalloc;
#[cfg(rtc_module = "gfx_x")]
mod verify_ctx;
#[cfg(rtc_module = "gfx_x")]
mod alloc_info;
#[cfg(rtc_module = "gfx_x")]
mod heapwrap;
#[cfg(rtc_module = "gfx_x")]
mod framepace;
#[cfg(rtc_module = "gfx_x")]
mod objwrap;
#[cfg(rtc_module = "gfx_x")]
mod stop_ring;
#[cfg(rtc_module = "gfx_x")]
mod typed_gfx;
#[cfg(rtc_module = "gfx_x")]
mod typed_gfx_device;
#[cfg(rtc_module = "gfx_x")]
mod typed_root_sig;
#[cfg(rtc_module = "gfx_x")]
mod vt_audit;
#[cfg(rtc_module = "gfx_x")]
mod null_ring;
#[cfg(rtc_module = "alloc_shim")]
mod page_pool;
#[cfg(rtc_module = "alloc_shim")]
mod abi_pages;
#[cfg(rtc_module = "alloc_shim")]
mod page_ledger;
#[cfg(rtc_module = "alloc_shim")]
mod phys_map;
#[cfg(rtc_module = "alloc_shim")]
mod typed_xmem_phys;
#[cfg(rtc_module = "cred_x")]
mod typed_cred;
#[cfg(rtc_module = "cred_x")]
mod inflate;
#[cfg(rtc_module = "apu_x")]
mod typed_apu;
#[cfg(rtc_module = "audio_x")]
mod typed_xapu;
#[cfg(rtc_module = "chad_x")]
mod typed_chad;

const MODULE_C: &str = concat!(env!("RTC_PROXY_MODULE"), "\0");

static INFO: abi::Info = abi::Info {
    abi: abi::ABI_VERSION,
    n: generated::SLOTS.len() as u32,
    module: MODULE_C.as_ptr(),
    slots: generated::SLOTS.as_ptr(),
};

#[no_mangle]
pub extern "C" fn rtc_proxy_info() -> *const abi::Info {
    &INFO
}
