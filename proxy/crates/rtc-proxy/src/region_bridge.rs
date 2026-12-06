
#[cfg(rtc_module = "alloc_shim")]
pub fn regions_span() -> Option<(u64, u64)> {
    crate::typed_alloc_xmem::regions_span()
}

#[cfg(not(rtc_module = "alloc_shim"))]
pub fn regions_span() -> Option<(u64, u64)> {
    None
}
