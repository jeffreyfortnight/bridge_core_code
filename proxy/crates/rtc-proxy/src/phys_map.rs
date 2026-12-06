
use core::ffi::c_void;

use crate::page_pool;

const PAGE: usize = crate::page_pool::PAGE;
const FILE_MAP_ALL_ACCESS: u32 = 0x000F_001F;
const MEM_RELEASE: u32 = 0x8000;
const ERROR_INVALID_PARAMETER: u32 = 87;
const MEM_COMMIT: u32 = 0x1000;
const MEM_RESERVE: u32 = 0x2000;
const MEM_RESERVE_PLACEHOLDER: u32 = 0x0004_0000;
const PAGE_NOACCESS: u32 = 0x01;
const PAGE_READWRITE: u32 = 0x04;
const ERROR_NOT_SUPPORTED: u32 = 50;
const ERROR_BUSY: u32 = 170;
const ERROR_INVALID_ADDRESS: u32 = 487;

const MEM_REPLACE_PLACEHOLDER: u32 = 0x0000_4000;

const MEM_PRESERVE_PLACEHOLDER: u32 = 0x0000_0002;

const RUNS_ENV: &str = "RTC_PHYS_MAP_RUNS";

const ALIGN_ENV: &str = "RTC_PHYS_MAP_ALIGN";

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

#[link(name = "kernel32")]
unsafe extern "system" {
    fn MapViewOfFileEx(
        section: *mut c_void,
        desired_access: u32,
        offset_high: u32,
        offset_low: u32,
        bytes: usize,
        base: *mut c_void,
    ) -> *mut c_void;
    fn VirtualFree(base: *mut c_void, size: usize, free_type: u32) -> i32;
    fn VirtualAlloc(addr: *mut c_void, size: usize, alloc_type: u32, protect: u32) -> *mut c_void;
    fn UnmapViewOfFile(base: *mut c_void) -> i32;
    fn VirtualQuery(addr: *const c_void, out: *mut Mbi, len: usize) -> usize;
    fn GetLastError() -> u32;
    fn GetCurrentProcess() -> *mut c_void;
    fn GetModuleHandleA(name: *const u8) -> *mut c_void;
    fn GetProcAddress(module: *mut c_void, name: *const u8) -> *const c_void;
    fn CreateFileMappingW(
        file: *mut c_void,
        sa: *const c_void,
        protect: u32,
        high: u32,
        low: u32,
        name: *const u16,
    ) -> *mut c_void;
    fn CloseHandle(h: *mut c_void) -> i32;
}

type MapViewOfFile3Fn = unsafe extern "system" fn(
    section: *mut c_void,
    process: *mut c_void,
    base: *mut c_void,
    offset: u64,
    view_size: usize,
    alloc_type: u32,
    protect: u32,
    params: *mut c_void,
    param_count: u32,
) -> *mut c_void;

unsafe fn map_view_of_file3() -> Option<MapViewOfFile3Fn> {
    use core::sync::atomic::{AtomicUsize, Ordering::Relaxed};
    static P: AtomicUsize = AtomicUsize::new(0);
    let p = P.load(Relaxed);
    if p != 0 {
        return Some(unsafe { core::mem::transmute(p) });
    }
    let mut f: *const c_void = core::ptr::null();
    for dll in [b"kernelbase.dll\0".as_slice(), b"kernel32.dll\0".as_slice()] {
        let module = unsafe { GetModuleHandleA(dll.as_ptr()) };
        if module.is_null() {
            continue;
        }
        f = unsafe { GetProcAddress(module, b"MapViewOfFile3\0".as_ptr()) };
        if !f.is_null() {
            break;
        }
    }
    if f.is_null() {
        return None;
    }
    P.store(f as usize, Relaxed);
    Some(unsafe { core::mem::transmute(f) })
}

fn runs_enabled() -> bool {
    matches!(std::env::var(RUNS_ENV).ok().as_deref(), Some("1"))
}

fn align_enabled() -> bool {
    matches!(std::env::var(ALIGN_ENV).ok().as_deref(), Some("reservation"))
}

fn aligned_first_page(va: usize) -> Option<usize> {
    if !align_enabled() {
        return None;
    }
    let (base, _) = crate::typed_alloc_xmem::enclosing_region(va)?;
    (va - base).checked_div(PAGE)
}

static MAPPINGS: std::sync::Mutex<Vec<(usize, usize, usize)>> = std::sync::Mutex::new(Vec::new());

fn record_mapping(base: usize, first_page: usize, count: usize) {
    if let Ok(mut g) = MAPPINGS.lock() {
        g.push((base, first_page, count));
    }
}

fn forget_mapping(base: usize) {
    if let Ok(mut g) = MAPPINGS.lock() {
        g.retain(|&(b, _, _)| b != base);
    }
}

pub fn page_index_in(base: usize, count: usize, va: usize) -> Option<usize> {
    if count == 0 {
        return None;
    }
    let end = base.checked_add(count.checked_mul(PAGE)?)?;
    if va < base || va >= end {
        return None;
    }
    Some((va - base) / PAGE)
}

pub fn section_for_va(va: usize) -> Option<(usize, usize)> {
    let g = MAPPINGS.lock().ok()?;
    for &(base, first, count) in g.iter() {
        let Some(i) = page_index_in(base, count, va) else { continue };
        let (section, index) = page_pool::lookup(first.checked_add(i)?)?;
        let offset = index.checked_mul(PAGE)? + (va - base) % PAGE;
        return Some((section, offset));
    }
    None
}

pub fn group_runs(resolved: &[(usize, usize)]) -> Vec<(usize, usize, usize)> {
    let mut out = Vec::new();
    let mut i = 0usize;
    while i < resolved.len() {
        let (section, index) = resolved[i];
        let mut count = 1usize;
        while i + count < resolved.len() {
            let (next_section, next_index) = resolved[i + count];
            if next_section != section || next_index != index + count {
                break;
            }
            count += 1;
        }
        out.push((i, section, count));
        i += count;
    }
    out
}

static CONVERTED: std::sync::Mutex<Vec<usize>> = std::sync::Mutex::new(Vec::new());

fn was_converted(base: usize) -> bool {
    CONVERTED.lock().map(|g| g.contains(&base)).unwrap_or(false)
}

fn mark_converted(base: usize) {
    if let Ok(mut g) = CONVERTED.lock() {
        g.push(base);
    }
}

fn convert_reservation_to_placeholder(base: usize, size: usize) -> Result<(), u32> {
    if base == 0 || size == 0 {
        return Err(ERROR_INVALID_PARAMETER);
    }
    if let Ok(g) = MAPPINGS.lock() {
        if g.iter().any(|&(b, _, _)| b >= base && b < base + size) {
            return Err(ERROR_BUSY);
        }
    }
    let regions = crate::typed_alloc_xmem::regions_snapshot();
    if regions.iter().any(|r| r.base > base && r.base < base + size) {
        return Err(ERROR_BUSY);
    }
    unsafe {
        if VirtualFree(base as *mut c_void, 0, MEM_RELEASE) == 0 {
            return Err(GetLastError());
        }
        let f = crate::typed_alloc_xmem::virtual_alloc2().ok_or(ERROR_NOT_SUPPORTED)?;
        let p = f(
            -1isize,
            base as *mut c_void,
            size,
            MEM_RESERVE | MEM_RESERVE_PLACEHOLDER,
            PAGE_NOACCESS,
            core::ptr::null_mut(),
            0,
        );
        if p.is_null() {
            return Err(GetLastError());
        }
        if p as usize != base {
            VirtualFree(p, 0, MEM_RELEASE);
            return Err(ERROR_INVALID_ADDRESS);
        }
    }
    Ok(())
}

/// P-0033: what a scatter request means, decided from the array shape alone.
#[derive(Copy, Clone, PartialEq, Eq, Debug)]
pub enum MapOp {
    Unmap { pages: usize },
    Map { pages: usize },
    Fail { gle: u32 },
}

/// Console semantics, measured here rather than assumed:
/// - NULL array = unmap the whole range (GDKX `xmem.h`: PageArray is optional).
/// - all-zero array = unmap (MEASURED, P-0027: answering FALSE here made the title assert
///   at `IMG+0xf2cc4b`; treating zeros as "clear" moved the wall away).
/// - fully filled = map.
/// - mixed = not a form the console produces; refuse honestly instead of guessing.
pub fn plan_scatter(kind: crate::abi_pages::ArrayKind, pages: usize) -> MapOp {
    use crate::abi_pages::ArrayKind;
    match kind {
        ArrayKind::Null | ArrayKind::AllZero => MapOp::Unmap { pages },
        ArrayKind::Filled => MapOp::Map { pages },
        ArrayKind::Mixed => MapOp::Fail { gle: ERROR_INVALID_PARAMETER },
    }
}

pub fn map_contiguous(base: *mut c_void, pages: &[usize]) -> Result<usize, u32> {    if base.is_null() {
        return Err(ERROR_INVALID_PARAMETER);
    }
    if pages.is_empty() {
        return Ok(0);
    }

    let first = aligned_first_page(base as usize);
    let mut resolved = Vec::with_capacity(pages.len());
    for (i, number) in pages.iter().enumerate() {
        let desired = first.and_then(|d| d.checked_add(i));
        resolved.push(page_pool::bind(*number, desired).ok_or(ERROR_INVALID_PARAMETER)?);
    }

    if crate::typed_alloc_xmem::placeholder_enabled() {

        if let Some(rec) = crate::typed_alloc_xmem::enclosing_region_record(base as usize) {
            if rec.host_type & MEM_RESERVE_PLACEHOLDER == 0 && !was_converted(rec.base) {
                convert_reservation_to_placeholder(rec.base, rec.size)?;
                mark_converted(rec.base);
                crate::typed_common::trace(&format!(
                    "PHYS convert base={:#x} size={:#x} -> placeholder",
                    rec.base, rec.size
                ));
            }
        }

        let f = unsafe { map_view_of_file3() }.ok_or(ERROR_NOT_SUPPORTED)?;
        let process = unsafe { GetCurrentProcess() };
        if runs_enabled() {
            for (first, section, count) in group_runs(&resolved) {
                let (_, index) = resolved[first];
                let target = unsafe { base.add(first * PAGE) };
                let bytes = count * PAGE;

                unsafe { VirtualFree(target, bytes, MEM_RELEASE | MEM_PRESERVE_PLACEHOLDER) };
                let view = unsafe {
                    f(
                        section as *mut c_void,
                        process,
                        target,
                        (index * PAGE) as u64,
                        bytes,
                        MEM_REPLACE_PLACEHOLDER,
                        PAGE_READWRITE,
                        core::ptr::null_mut(),
                        0,
                    )
                };
                if view.is_null() {
                    return Err(unsafe { GetLastError() });
                }
            }
        } else {
            for (i, (section, index)) in resolved.iter().enumerate() {
                let target = unsafe { base.add(i * PAGE) };
                unsafe { VirtualFree(target, PAGE, MEM_RELEASE | MEM_PRESERVE_PLACEHOLDER) };
                let view = unsafe {
                    f(
                        *section as *mut c_void,
                        process,
                        target,
                        (*index * PAGE) as u64,
                        PAGE,
                        MEM_REPLACE_PLACEHOLDER,
                        PAGE_READWRITE,
                        core::ptr::null_mut(),
                        0,
                    )
                };
                if view.is_null() {
                    return Err(unsafe { GetLastError() });
                }
            }
        }
        record_mapping(base as usize, pages[0], pages.len());
        return Ok(pages.len());
    }

    unsafe { VirtualFree(base, 0, MEM_RELEASE) };

    if runs_enabled() {

        for (first, section, count) in group_runs(&resolved) {
            let (_, index) = resolved[first];
            let target = unsafe { base.add(first * PAGE) };
            let view = unsafe {
                MapViewOfFileEx(
                    section as *mut c_void,
                    FILE_MAP_ALL_ACCESS,
                    0,
                    (index * PAGE) as u32,
                    count * PAGE,
                    target,
                )
            };
            if view.is_null() {
                return Err(unsafe { GetLastError() });
            }
        }
        record_mapping(base as usize, pages[0], pages.len());
        return Ok(pages.len());
    }

    for (i, (section, index)) in resolved.iter().enumerate() {
        let target = unsafe { base.add(i * PAGE) };
        let view = unsafe {
            MapViewOfFileEx(
                *section as *mut c_void,
                FILE_MAP_ALL_ACCESS,
                0,
                (*index * PAGE) as u32,
                PAGE,
                target,
            )
        };
        if view.is_null() {
            return Err(unsafe { GetLastError() });
        }
    }
    record_mapping(base as usize, pages[0], pages.len());
    Ok(pages.len())
}

pub fn unmap(base: *mut c_void, pages: usize) -> Result<usize, u32> {
    if base.is_null() {
        return Err(ERROR_INVALID_PARAMETER);
    }
    forget_mapping(base as usize);
    let n = pages.max(1);
    if runs_enabled() {

        let total = n * PAGE;
        let mut offset = 0usize;
        while offset < total {
            let view = unsafe { base.add(offset) };
            let mut mbi = Mbi {
                base: 0,
                alloc_base: 0,
                alloc_protect: 0,
                partition_id: 0,
                _pad1: 0,
                region_size: 0,
                state: 0,
                protect: 0,
                ty: 0,
                _pad2: 0,
            };
            let got = unsafe {
                VirtualQuery(view as *const c_void, &mut mbi, core::mem::size_of::<Mbi>())
            };
            if got == 0 || mbi.state != MEM_COMMIT || mbi.region_size == 0 {
                return Err(unsafe { GetLastError() });
            }
            let ok = unsafe { UnmapViewOfFile(view) };
            if ok == 0 {
                return Err(unsafe { GetLastError() });
            }
            offset += mbi.region_size;
        }
        return Ok(n);
    }

    for i in 0..n {
        let view = unsafe { base.add(i * PAGE) };
        let ok = unsafe { UnmapViewOfFile(view) };
        if ok == 0 {
            return Err(unsafe { GetLastError() });
        }
    }
    Ok(n)
}

#[no_mangle]
pub extern "system" fn rtc_xmem_section_for_va(
    va: usize,
    out_section: *mut usize,
    out_offset: *mut usize,
) -> i32 {
    if out_section.is_null() || out_offset.is_null() {
        return -1;
    }
    match section_for_va(va) {
        Some((section, offset)) => {
            unsafe {
                *out_section = section;
                *out_offset = offset;
            }
            1
        }
        None => 0,
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn empty_input_has_no_runs() {
        assert!(group_runs(&[]).is_empty());
    }

    #[test]
    fn scatter_plan_matches_the_measured_console_forms() {
        use crate::abi_pages::ArrayKind;
        assert_eq!(plan_scatter(ArrayKind::Null, 4), MapOp::Unmap { pages: 4 });
        assert_eq!(plan_scatter(ArrayKind::AllZero, 4136), MapOp::Unmap { pages: 4136 });
        assert_eq!(plan_scatter(ArrayKind::Filled, 2), MapOp::Map { pages: 2 });
        assert_eq!(plan_scatter(ArrayKind::Mixed, 3), MapOp::Fail { gle: ERROR_INVALID_PARAMETER });
        assert_eq!(plan_scatter(ArrayKind::Filled, 0), MapOp::Map { pages: 0 });
    }

    #[test]
    fn single_page_is_one_run() {
        assert_eq!(group_runs(&[(7, 3)]), vec![(0, 7, 1)]);
    }

    #[test]
    fn consecutive_pages_in_one_section_merge() {
        let pages = [(1, 10), (1, 11), (1, 12)];
        assert_eq!(group_runs(&pages), vec![(0, 1, 3)]);
    }

    #[test]
    fn a_gap_in_the_section_index_starts_a_new_run() {
        let pages = [(1, 10), (1, 11), (1, 20), (1, 21)];
        assert_eq!(group_runs(&pages), vec![(0, 1, 2), (2, 1, 2)]);
    }

    #[test]
    fn a_different_section_starts_a_new_run() {
        let pages = [(1, 10), (2, 11), (2, 12)];
        assert_eq!(group_runs(&pages), vec![(0, 1, 1), (1, 2, 2)]);
    }

    #[test]
    fn the_measured_432_page_piece_is_one_run() {

        let pages: Vec<(usize, usize)> = (0..432).map(|i| (3usize, 100 + i)).collect();
        assert_eq!(group_runs(&pages), vec![(0, 3, 432)]);
    }

    #[test]
    fn page_index_covers_the_whole_mapping() {
        let base = 0x1000_0000;
        assert_eq!(page_index_in(base, 4, base), Some(0));
        assert_eq!(page_index_in(base, 4, base + PAGE), Some(1));
        assert_eq!(page_index_in(base, 4, base + 4 * PAGE - 1), Some(3));
    }

    #[test]
    fn page_index_rejects_what_is_outside() {
        let base = 0x1000_0000;
        assert_eq!(page_index_in(base, 4, base - 1), None);
        assert_eq!(page_index_in(base, 4, base + 4 * PAGE), None);
        assert_eq!(page_index_in(base, 0, base), None);
    }

    #[test]
    fn page_index_refuses_to_overflow() {
        assert_eq!(page_index_in(usize::MAX - PAGE, 4, usize::MAX - 1), None);
    }

    #[cfg(windows)]
    #[test]
    fn a_reserved_section_maps_and_is_writable() {
        let mut out = [0usize; 2];
        page_pool::allocate(2, out.as_mut_ptr()).expect("section");

        let base = unsafe { VirtualAlloc(core::ptr::null_mut(), 2 * PAGE, 0x2000, PAGE_READWRITE) };
        assert!(!base.is_null(), "destination reservation");
        assert_eq!(map_contiguous(base, &out).expect("map"), 2);
        unsafe {
            let p = base as *mut u8;
            p.write(0x5a);
            p.add(PAGE).write(0xa5);
            assert_eq!(p.read(), 0x5a, "first page did not keep its bytes");
            assert_eq!(p.add(PAGE).read(), 0xa5, "second page did not keep its bytes");
        }
        unmap(base, 2).expect("unmap");
    }

    #[cfg(windows)]
    #[test]
    fn placeholder_mapping_requires_the_split() {
        unsafe {
            let f = crate::typed_alloc_xmem::virtual_alloc2().expect("VirtualAlloc2");
            let m3 = map_view_of_file3().expect("MapViewOfFile3");
            let ph_size = 2 * PAGE;
            let make_ph = || {
                f(
                    -1isize,
                    core::ptr::null_mut(),
                    ph_size,
                    MEM_RESERVE | MEM_RESERVE_PLACEHOLDER,
                    PAGE_NOACCESS,
                    core::ptr::null_mut(),
                    0,
                )
            };
            let sec = CreateFileMappingW(
                usize::MAX as *mut c_void,
                core::ptr::null(),
                PAGE_READWRITE,
                0,
                PAGE as u32,
                core::ptr::null(),
            );
            assert!(!sec.is_null(), "one-page section");

            let ph1 = make_ph();
            assert!(!ph1.is_null());
            let without = m3(
                sec,
                GetCurrentProcess(),
                ph1,
                0,
                PAGE,
                MEM_REPLACE_PLACEHOLDER,
                PAGE_READWRITE,
                core::ptr::null_mut(),
                0,
            );
            let err_without = if without.is_null() { GetLastError() } else { 0 };
            if !without.is_null() {
                UnmapViewOfFile(without);
            }
            VirtualFree(ph1, 0, MEM_RELEASE);

            let ph2 = make_ph();
            assert!(!ph2.is_null());
            assert_ne!(
                VirtualFree(ph2, PAGE, MEM_RELEASE | MEM_PRESERVE_PLACEHOLDER),
                0,
                "splitting the placeholder failed"
            );
            let with = m3(
                sec,
                GetCurrentProcess(),
                ph2,
                0,
                PAGE,
                MEM_REPLACE_PLACEHOLDER,
                PAGE_READWRITE,
                core::ptr::null_mut(),
                0,
            );
            let err_with = if with.is_null() { GetLastError() } else { 0 };
            println!("M1 probe: without split err={err_without}, with split err={err_with}");
            assert!(!with.is_null(), "mapping after the split must succeed (err={err_with})");
            UnmapViewOfFile(with);
            VirtualFree(ph2, 0, MEM_RELEASE);
            CloseHandle(sec);
        }
    }
}
