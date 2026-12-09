
use core::ffi::c_void;

use crate::page_pool;

const PAGE: usize = crate::page_pool::PAGE;
const FILE_MAP_ALL_ACCESS: u32 = 0x000F_001F;
const MEM_RELEASE: u32 = 0x8000;
const ERROR_INVALID_PARAMETER: u32 = 87;
const MEM_COMMIT: u32 = 0x1000;
const MEM_FREE: u32 = 0x1_0000;
const MEM_RESERVE: u32 = 0x2000;
const MEM_PRIVATE: u32 = 0x2_0000;
const MEM_DECOMMIT: u32 = 0x4000;
const MEM_RESERVE_PLACEHOLDER: u32 = 0x0004_0000;
const PAGE_NOACCESS: u32 = 0x01;
const PAGE_READWRITE: u32 = 0x04;
const ERROR_NOT_SUPPORTED: u32 = 50;
const ERROR_BUSY: u32 = 170;
const ERROR_INVALID_ADDRESS: u32 = 487;

const MEM_REPLACE_PLACEHOLDER: u32 = 0x0000_4000;

const MEM_PRESERVE_PLACEHOLDER: u32 = 0x0000_0002;

/// J9h DIAG (RTC_DIAG_REALDEV_HOOK=1): atomics ring of scatter operations
/// (6=map batch, 7=ensure entry, 8=unmap, 9=private-page free), dumped by the
/// devwatch flip branch in gfx_x. Names scatter activity inside the silent
/// window before the 0x887A0001 flip (no device-call channel sees it).
pub(crate) fn ring_enabled() -> bool {
    static ON: std::sync::OnceLock<bool> = std::sync::OnceLock::new();
    *ON.get_or_init(|| std::env::var("RTC_DIAG_REALDEV_HOOK").map(|v| v == "1").unwrap_or(false))
}

const RING_LEN: usize = 1024;
static RING_SEQ: std::sync::atomic::AtomicUsize = std::sync::atomic::AtomicUsize::new(0);
static RING_KIND: [std::sync::atomic::AtomicU32; RING_LEN] = [const { std::sync::atomic::AtomicU32::new(0) }; RING_LEN];
static RING_T: [std::sync::atomic::AtomicU64; RING_LEN] = [const { std::sync::atomic::AtomicU64::new(0) }; RING_LEN];
static RING_TID: [std::sync::atomic::AtomicU32; RING_LEN] = [const { std::sync::atomic::AtomicU32::new(0) }; RING_LEN];
static RING_A: [std::sync::atomic::AtomicU64; RING_LEN] = [const { std::sync::atomic::AtomicU64::new(0) }; RING_LEN];
static RING_B: [std::sync::atomic::AtomicU64; RING_LEN] = [const { std::sync::atomic::AtomicU64::new(0) }; RING_LEN];
static RING_HR: [std::sync::atomic::AtomicU64; RING_LEN] = [const { std::sync::atomic::AtomicU64::new(0) }; RING_LEN];

pub(crate) fn ring_note(kind: u32, a: u64, b: u64, hr: i32) {
    if !ring_enabled() {
        return;
    }
    use std::sync::atomic::Ordering::Relaxed;
    let k = RING_SEQ.fetch_add(1, Relaxed) % RING_LEN;
    RING_KIND[k].store(kind, Relaxed);
    RING_T[k].store(crate::typed_common::tick_ms(), Relaxed);
    RING_TID[k].store(crate::typed_common::current_tid(), Relaxed);
    RING_A[k].store(a, Relaxed);
    RING_B[k].store(b, Relaxed);
    RING_HR[k].store(hr as u32 as u64, Relaxed);
}

pub fn ring_dump() -> String {
    use std::sync::atomic::Ordering::Relaxed;
    let total = RING_SEQ.load(Relaxed);
    let n = total.min(512);
    let start = total - n;
    let mut s = format!("PHYSRING count={total} last[{start}..{total}]:");
    for k in start..total {
        let i = k % RING_LEN;
        s.push_str(&format!(
            " [k{} t={} tid={} a={:#x} b={:#x} hr={:#x}]",
            RING_KIND[i].load(Relaxed),
            RING_T[i].load(Relaxed),
            RING_TID[i].load(Relaxed),
            RING_A[i].load(Relaxed),
            RING_B[i].load(Relaxed),
            RING_HR[i].load(Relaxed)
        ));
    }
    s
}

const RUNS_ENV: &str = "RTC_PHYS_MAP_RUNS";

const ALIGN_ENV: &str = "RTC_PHYS_MAP_ALIGN";

// P-0049: batch-level serialization of physical map/clear operations. The mapping
// sequence (split placeholder -> MapViewOfFile3, release -> preserve placeholder) is
// not atomic; two threads can interleave in one VA range. The lock is taken by the
// typed export wrappers for the WHOLE call, never inside map_contiguous/unmap, so the
// scatter loop cannot deadlock itself. Default OFF; opt in with
// RTC_XMEM_SCATTER_LOCK=1 after a measured race.
const SERIALIZE_ENV: &str = "RTC_XMEM_SCATTER_LOCK";
static BATCH_LOCK: std::sync::Mutex<()> = std::sync::Mutex::new(());

fn serialize_requested(value: Option<&str>) -> bool {
    matches!(value, Some("1"))
}

pub fn batch_lock() -> Option<std::sync::MutexGuard<'static, ()>> {
    static ON: std::sync::OnceLock<bool> = std::sync::OnceLock::new();
    let on = *ON.get_or_init(|| {
        serialize_requested(std::env::var(SERIALIZE_ENV).ok().as_deref())
    });
    if !on {
        return None;
    }
    Some(BATCH_LOCK.lock().unwrap_or_else(|e| e.into_inner()))
}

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
    fn VirtualProtect(addr: *mut c_void, size: usize, new_protect: u32, old_protect: *mut u32) -> i32;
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

type UnmapViewOfFileExFn = unsafe extern "system" fn(*const c_void, u32) -> i32;

unsafe fn unmap_view_of_file_ex() -> Option<UnmapViewOfFileExFn> {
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
        f = unsafe { GetProcAddress(module, b"UnmapViewOfFileEx\0".as_ptr()) };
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
        // S5: dedup exact triples so repeated scatter batches cannot grow the
        // table without bound (a remap of the same VA records a new triple;
        // section_for_va resolves newest-first below).
        if !g.contains(&(base, first_page, count)) {
            g.push((base, first_page, count));
        }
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
    // S5: newest mapping wins — a scatter remap of the same VA must not resolve
    // to the stale first-recorded section.
    for &(base, first, count) in g.iter().rev() {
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

/// P-0051: the title sends a mixed page array (measured 149 zeros + 21 pages in
/// one 170-entry call). The map loop already treats a zero element as an unmap,
/// so the opt-in path reuses it instead of refusing the whole batch. OFF preserves
/// the honest P-0033 refusal.
pub fn plan_scatter_ex(kind: crate::abi_pages::ArrayKind, pages: usize, allow_mixed: bool) -> MapOp {
    if allow_mixed && kind == crate::abi_pages::ArrayKind::Mixed {
        MapOp::Map { pages }
    } else {
        plan_scatter(kind, pages)
    }
}

pub fn map_contiguous(base: *mut c_void, pages: &[usize]) -> Result<usize, u32> {
    ring_note(6, base as u64, pages.len() as u64, 0);
    if base.is_null() {
        return Err(ERROR_INVALID_PARAMETER);
    }
    if pages.is_empty() {
        return Ok(0);
    }

    let first = aligned_first_page(base as usize);
    let mut resolved = Vec::with_capacity(pages.len());
    for (i, number) in pages.iter().enumerate() {
        let desired = first.and_then(|d| d.checked_add(i));
        match page_pool::bind(*number, desired) {
            Some(r) => resolved.push(r),
            None => {
                crate::typed_common::trace(&format!(
                    "PHYS bind fail i={i} number={number:#x} va={:#x} desired={desired:?}",
                    base as usize
                ));
                return Err(ERROR_INVALID_PARAMETER);
            }
        }
    }

    if crate::typed_alloc_xmem::placeholder_enabled() {

        if let Some(rec) = crate::typed_alloc_xmem::enclosing_region_record(base as usize) {
            if rec.host_type & MEM_RESERVE_PLACEHOLDER == 0 && !was_converted(rec.base) {
                if let Err(e) = convert_reservation_to_placeholder(rec.base, rec.size) {
                    crate::typed_common::trace(&format!(
                        "PHYS convert fail base={:#x} size={:#x} host_type={:#x} gle={e} va={:#x}",
                        rec.base, rec.size, rec.host_type, base as usize
                    ));
                    return Err(e);
                }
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
                let mut split = unsafe { VirtualFree(target, PAGE, MEM_RELEASE | MEM_PRESERVE_PLACEHOLDER) };
                if split == 0 {
                    crate::typed_common::trace(&format!(
                        "PHYS split fail i={i} va={:#x} gle={}",
                        target as usize,
                        unsafe { GetLastError() }
                    ));
                }
                if split == 0 {
                    // The page is not a placeholder any more (a previous clear freed it).
                    // Rebuild a one-page placeholder instead of failing the whole batch.
                    match unsafe { ensure_placeholder_page(target as usize) } {
                        Ok(()) => split = 1,
                        Err(e) => {
                            // J9: remap-by-copy fallback — a committed interior
                            // page cannot be split/unmapped individually
                            // (gle=487/87 MEASURED); copying the desired pool
                            // page into the existing view preserves VA+content
                            // semantics for CPU and GPU readers.
                            if unsafe { remap_by_copy(target, *section, *index) } {
                                crate::typed_common::trace(&format!(
                                    "PHYS remap-by-copy ok i={i} va={:#x} (ensure gle={e})",
                                    target as usize
                                ));
                                continue;
                            }
                            let (st, ty) = unsafe { query_state(target as usize) };
                            crate::typed_common::trace_try(&format!(
                                "PHYSFAIL placeholder i={i} va={:#x} gle={e} vq_state={st:#x} vq_type={ty:#x}",
                                target as usize
                            ));
                            return Err(e);
                        }
                    }
                }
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
                    let err = unsafe { GetLastError() };
                    // P-0033: name the step that failed, not just the call.
                    let (st, ty) = unsafe { query_state(target as usize) };
                    crate::typed_common::trace_try(&format!(
                        "PHYSFAIL map3 i={i} va={:#x} off={:#x} split={split} gle={err} \
                         vq_state={st:#x} vq_type={ty:#x}",
                        target as usize,
                        index * PAGE
                    ));
                    return Err(err);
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

/// `(state, type, region size)` for a VA, used only in the failure path.
unsafe fn query_state_full(addr: usize) -> (u32, u32, usize) {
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
    if unsafe { VirtualQuery(addr as *const c_void, &mut mbi, core::mem::size_of::<Mbi>()) } == 0 {
        return (0, 0, 0);
    }
    (mbi.state, mbi.ty, mbi.region_size)
}

unsafe fn query_alloc_base(addr: usize) -> usize {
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
    if unsafe { VirtualQuery(addr as *const c_void, &mut mbi, core::mem::size_of::<Mbi>()) } == 0 {
        return 0;
    }
    mbi.alloc_base
}

unsafe fn query_state(addr: usize) -> (u32, u32) {
    let (s, t, _) = unsafe { query_state_full(addr) };
    (s, t)
}

unsafe fn query_region(addr: usize) -> (u32, usize, usize) {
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
    if unsafe { VirtualQuery(addr as *const c_void, &mut mbi, core::mem::size_of::<Mbi>()) } == 0 {
        return (0, 0, 0);
    }
    (mbi.state, mbi.base, mbi.region_size)
}

/// J9h canonical isolate (external pack #3 Q4 + offline matrices MEASURED):
/// VirtualFree split takes the CURRENT placeholder piece base with a prefix
/// size — split at page_start, then split the remainder at page_end. A direct
/// VirtualFree(target, PAGE) fails gle=487 when target is interior to a
/// coalesced piece (not the piece base).
unsafe fn split_isolate_page(target: usize) -> Result<(), u32> {
    let (state, base, size) = unsafe { query_region(target) };
    if state != MEM_RESERVE || base == 0 {
        return Err(ERROR_INVALID_ADDRESS);
    }
    if target > base
        && unsafe { VirtualFree(base as *mut c_void, target - base, MEM_RELEASE | MEM_PRESERVE_PLACEHOLDER) } == 0
    {
        return Err(unsafe { GetLastError() });
    }
    let rem = size - (target - base);
    if rem > PAGE
        && unsafe { VirtualFree(target as *mut c_void, PAGE, MEM_RELEASE | MEM_PRESERVE_PLACEHOLDER) } == 0
    {
        return Err(unsafe { GetLastError() });
    }
    Ok(())
}

/// P-0033: make `target` a one-page placeholder again. A plain unmap (or a `VirtualFree` that
/// did not preserve the placeholder) leaves MEM_FREE, and `MapViewOfFile3` with
/// `MEM_REPLACE_PLACEHOLDER` then fails with `ERROR_INVALID_ADDRESS` (MEASURED:
/// `split=0 ... vq_state=0x10000` at `IMG+0xf2cc4b`). Re-reserving one page restores the form.
/// J9: remap fallback for a committed interior page: copy the desired pool
/// page's contents into the existing view. Only when target is currently a
/// committed writable region (placeholder pages must go through MapViewOfFile3).
unsafe fn remap_by_copy(target: *mut c_void, section: usize, index: usize) -> bool {
    // J9 safety: copy only into a fully committed+writable page (a partially
    // mapped VA range AVs mid-copy — MEASURED memcpy_repmovs fault in
    // j9-e1k1). Region must cover the whole page from target.
    let (st, _ty, _) = unsafe { query_state_full(target as usize) };
    // J9h: a MEM_RESERVE page (title recommitted pool windows privately at low
    // commit) — commit this one page so the copy can land (MEASURED rowmaj10:
    // placeholder fail vq_state=0x2000 with copy fallback refusing RESERVE).
    if st == MEM_RESERVE {
        let c = unsafe { VirtualAlloc(target, PAGE, MEM_COMMIT, PAGE_READWRITE) };
        if c.is_null() {
            return false;
        }
    } else if st != MEM_COMMIT {
        return false;
    }
    {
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
        let got = unsafe { VirtualQuery(target, &mut mbi, core::mem::size_of::<Mbi>()) };
        if got == 0 || mbi.base + mbi.region_size < target as usize + PAGE {
            return false;
        }
        if mbi.protect & 0xFF != PAGE_READWRITE {
            let mut old = 0u32;
            if unsafe { VirtualProtect(target, PAGE, PAGE_READWRITE, &mut old) } == 0 {
                return false;
            }
        }
    }
    let src = unsafe {
        MapViewOfFileEx(
            section as *mut c_void,
            FILE_MAP_ALL_ACCESS,
            0,
            (index * PAGE) as u32,
            PAGE,
            core::ptr::null_mut(),
        )
    };
    if src.is_null() {
        return false;
    }
    unsafe {
        core::ptr::copy_nonoverlapping(src as *const u8, target as *mut u8, PAGE);
        UnmapViewOfFile(src);
    }
    true
}

unsafe fn ensure_placeholder_page(target: usize) -> Result<(), u32> {
    let (state, _ty, size) = unsafe { query_state_full(target) };
    ring_note(7, target as u64, state as u64, _ty as i32);
    match state {
        MEM_COMMIT => {
            // J9: remap of an interior page inside a multi-page view.
            // Correct primitive (probe-verified S8/S9, placeholder_probe2):
            // UnmapViewOfFileEx(view_base, UNMAP_VIEW_RELEASE_PRESERVE_PLACEHOLDER)
            // restores the placeholder over the whole view; the caller then
            // splits the interior page and MapViewOfFile3s it. Plain
            // UnmapViewOfFile(view_base) also works but leaves a FREE hole
            // (handled by the re-reserve below). Interior UnmapViewOfFile and
            // VirtualFree-preserve both fail (gle=487/87 MEASURED).
            let alloc_base = unsafe { query_alloc_base(target) };
            let unmap_at = if alloc_base != 0 { alloc_base } else { target };
            let mut preserved = false;
            if let Some(f) = unmap_view_of_file_ex() {
                // J9d: per-page views have target==view base (Ex there works,
                // S8 shape); merged-VAD alloc_base is NOT a view base (Ex
                // fails gle=487 MEASURED) — try target first, then alloc_base.
                if unsafe { f(target as *mut c_void, 0x2) } != 0 {
                    preserved = true;
                } else if unsafe { f(unmap_at as *mut c_void, 0x2) } != 0 {
                    preserved = true;
                }
            }
            if preserved {
                // J9h canonical order (offline matrices MEASURED): after the
                // whole-view unmap the target is an interior page of a restored
                // placeholder; isolate it with prefix splits
                // (split_isolate_page), never by freeing the whole region
                // (destroys neighbour pages the title's allocator still owns —
                // MEASURED allocator-null int3 IMG+0x2474680).
                return unsafe { split_isolate_page(target) };
            }
            if unsafe { UnmapViewOfFile(unmap_at as *mut c_void) } == 0 {
                let e = unsafe { GetLastError() };
                static UNMAPFAIL: std::sync::atomic::AtomicU32 = std::sync::atomic::AtomicU32::new(0);
                if UNMAPFAIL.fetch_add(1, std::sync::atomic::Ordering::Relaxed) < 16 {
                    crate::typed_common::trace_try(&format!(
                        "PHYSFAIL ensure-unmap target={target:#x} alloc_base={alloc_base:#x} gle={e} ty={_ty:#x}"
                    ));
                }
                // J9h: a MEM_PRIVATE committed page (never a placeholder view —
                // e.g. a title-recommitted page) cannot be unmapped; release it
                // plainly and let the rebuild below re-reserve the placeholder.
                if _ty == MEM_PRIVATE
                    && unsafe { VirtualFree(target as *mut c_void, PAGE, MEM_RELEASE) } != 0
                {
                    ring_note(9, target as u64, 0, 0);
                    // freed: fall through to rebuild
                } else {
                    // Interior private page: MEM_RELEASE fails gle=487 (MEASURED
                    // rowmaj9). MEM_DECOMMIT works interior; the caller's
                    // remap-by-copy then re-commits + copies into the RESERVE page.
                    if _ty == MEM_PRIVATE {
                        unsafe { VirtualFree(target as *mut c_void, PAGE, MEM_DECOMMIT) };
                    }
                    return Err(e);
                }
            }
            // Plain unmap left a FREE hole: fall through to the rebuild below.
        }
        MEM_RESERVE => {
            // J9h: isolate via prefix splits; a multi-page remainder does NOT
            // map directly (MapViewOfFile3 needs the exact one-page piece).
            match unsafe { split_isolate_page(target) } {
                Ok(()) => return Ok(()),
                Err(e) => {
                    if size > PAGE {
                        // Split refused on a multi-page remainder: honest Err
                        // (caller fallback), never free the containing region.
                        return Err(e);
                    }
                    // Exactly one page already isolated but split refused:
                    // free it for the clean rebuild below (P-0033 path).
                    if unsafe { VirtualFree(target as *mut c_void, 0, MEM_RELEASE) } == 0 {
                        return Err(unsafe { GetLastError() });
                    }
                }
            }
        }
        MEM_FREE => {}
        _ => return Err(ERROR_INVALID_ADDRESS),
    }
    let f = crate::typed_alloc_xmem::virtual_alloc2().ok_or(ERROR_NOT_SUPPORTED)?;
    let p = unsafe {
        f(
            -1isize,
            target as *mut c_void,
            PAGE,
            MEM_RESERVE | MEM_RESERVE_PLACEHOLDER,
            PAGE_NOACCESS,
            core::ptr::null_mut(),
            0,
        )
    };
    if p.is_null() {
        return Err(unsafe { GetLastError() });
    }
    if p as usize != target {
        unsafe { VirtualFree(p, 0, MEM_RELEASE) };
        return Err(ERROR_INVALID_ADDRESS);
    }
    Ok(())
}

/// P-0033: release one page view. When the view replaced a placeholder, `VirtualFree` with
/// `MEM_PRESERVE_PLACEHOLDER` puts the placeholder back, so the same VA can be mapped again.
/// A plain `UnmapViewOfFile` leaves a hole and the next `MapViewOfFile3` fails with
/// `ERROR_INVALID_ADDRESS` (MEASURED: map -> zero-page clear -> map failed at IMG+0xf2cc4b).
fn release_one(view: usize) -> Result<(), u32> {
    if crate::typed_alloc_xmem::placeholder_enabled() {
        if unsafe { VirtualFree(view as *mut c_void, PAGE, MEM_RELEASE | MEM_PRESERVE_PLACEHOLDER) } != 0 {
            return Ok(());
        }
        let first_err = unsafe { GetLastError() };
        if unsafe { UnmapViewOfFile(view as *mut c_void) } != 0 {
            return Ok(());
        }
        let second = unsafe { GetLastError() };
        return Err(if second != 0 { second } else { first_err });
    }
    if unsafe { UnmapViewOfFile(view as *mut c_void) } != 0 {
        Ok(())
    } else {
        Err(unsafe { GetLastError() })
    }
}

pub fn unmap(base: *mut c_void, pages: usize) -> Result<usize, u32> {
    ring_note(8, base as u64, pages as u64, 0);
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
            release_one(view as usize)?;
            offset += mbi.region_size;
        }
        return Ok(n);
    }

    for i in 0..n {
        release_one(unsafe { base.add(i * PAGE) } as usize)?;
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
    fn mixed_scatter_is_opt_in_and_uses_per_page_map_unmap() {
        use crate::abi_pages::ArrayKind;
        assert_eq!(
            plan_scatter_ex(ArrayKind::Mixed, 170, false),
            MapOp::Fail { gle: ERROR_INVALID_PARAMETER }
        );
        assert_eq!(plan_scatter_ex(ArrayKind::Mixed, 170, true), MapOp::Map { pages: 170 });
        assert_eq!(
            plan_scatter_ex(ArrayKind::AllZero, 4, true),
            MapOp::Unmap { pages: 4 }
        );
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
    fn serialize_flag_is_opt_in_only() {
        assert!(serialize_requested(Some("1")));
        assert!(!serialize_requested(Some("0")));
        assert!(!serialize_requested(Some("true")));
        assert!(!serialize_requested(None));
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
