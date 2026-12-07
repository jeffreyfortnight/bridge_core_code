
#[cfg(windows)]
use core::ffi::c_void;

#[cfg(windows)]
use crate::typed_alloc_xmem::regions_snapshot;
use crate::typed_alloc_xmem::{decode_xmem_flags, Region};
use crate::typed_common::*;

pub const PREVIEW_MAX: usize = 8;
pub const BOOL_FALSE: i32 = 0;

// P-0049: opt-in timeline of physical map/clear operations. One line per call plus
// one line per contiguous VA span inside a scatter call, keyed by thread id and
// monotonic nanoseconds. An offline script finds overlapping spans from different
// threads. Default OFF; the diagnostic never changes the production stack.
#[cfg(windows)]
use std::sync::atomic::{AtomicU64, Ordering};
#[cfg(windows)]
use std::sync::OnceLock;
#[cfg(windows)]
use std::time::Instant;

const RACE_PAGE: usize = crate::page_pool::PAGE;

#[cfg(windows)]
static RACE_BASE: OnceLock<Instant> = OnceLock::new();
#[cfg(windows)]
static RACE_SEQ: AtomicU64 = AtomicU64::new(0);
#[cfg(windows)]
static RACE_ON: OnceLock<bool> = OnceLock::new();

// Pure predicate: the offline/testable part of the flag check.
fn race_flag(value: Option<&str>) -> bool {
    matches!(value, Some("1"))
}

#[cfg(windows)]
fn race_enabled() -> bool {
    *RACE_ON.get_or_init(|| race_flag(std::env::var("RTC_DIAG_SCATTER_RACE").ok().as_deref()))
}

#[cfg(windows)]
fn mixed_enabled() -> bool {
    static ON: OnceLock<bool> = OnceLock::new();
    *ON.get_or_init(|| race_flag(std::env::var("RTC_XMEM_SCATTER_MIXED").ok().as_deref()))
}

#[cfg(windows)]
fn race_now_ns() -> u128 {
    RACE_BASE.get_or_init(Instant::now).elapsed().as_nanos()
}

#[cfg(windows)]
fn race_start() -> (u64, u32, u128) {
    (
        RACE_SEQ.fetch_add(1, Ordering::Relaxed),
        unsafe { GetCurrentThreadId() },
        race_now_ns(),
    )
}

// Group scattered VAs into half-open [start, end) spans of consecutive 64 KiB pages.
// This keeps the offline overlap check exact: a wide min/max over a sparse array
// would report false overlaps between disjoint pages of the same reservation.
fn race_spans(vas: &[usize]) -> Vec<(usize, usize, usize)> {
    let mut sorted = vas.to_vec();
    sorted.sort_unstable();
    sorted.dedup();
    let mut out: Vec<(usize, usize, usize)> = Vec::new();
    for va in sorted {
        let Some(end) = va.checked_add(RACE_PAGE) else { continue };
        if let Some(last) = out.last_mut() {
            if va == last.1 {
                last.1 = end;
                last.2 += 1;
                continue;
            }
        }
        out.push((va, end, 1));
    }
    out
}

#[cfg(windows)]
#[allow(clippy::too_many_arguments)]
fn race_log_call(
    op: &str,
    seq: u64,
    tid: u32,
    t0: u128,
    t1: u128,
    va_min: usize,
    va_max: usize,
    pages: usize,
    spans: usize,
    kind: &str,
    ok: bool,
    gle: u32,
    array: usize,
) {
    trace(&format!(
        "SCATTER_RACE seq={seq} op={op} tid={tid} t0={t0} t1={t1} \
         va_min={va_min:#x} va_max={va_max:#x} pages={pages} spans={spans} \
         kind={kind} ok={ok} gle={gle} array={array:#x}"
    ));
}

#[cfg(windows)]
#[allow(clippy::too_many_arguments)]
fn race_log_span(
    op: &str,
    seq: u64,
    tid: u32,
    t0: u128,
    t1: u128,
    va_min: usize,
    va_max: usize,
    pages: usize,
    ok: bool,
) {
    trace(&format!(
        "SCATTER_SPAN seq={seq} op={op} tid={tid} t0={t0} t1={t1} \
         va_min={va_min:#x} va_max={va_max:#x} pages={pages} ok={ok}"
    ));
}

pub fn find_region(va: usize, regions: &[Region]) -> Option<(Region, usize)> {
    regions
        .iter()
        .find(|r| r.base != 0 && va >= r.base && va - r.base < r.size)
        .map(|r| (*r, va - r.base))
}

pub fn describe_region(va: usize, regions: &[Region]) -> String {
    match find_region(va, regions) {
        Some((r, off)) => format!(
            "in_region(base={:#x} off={off:#x} size={:#x} xmem[{}] orig_type={:#x})",
            r.base,
            r.size,
            decode_xmem_flags(r.xmem_flags),
            r.orig_type
        ),
        None => "NOT_in_any_recorded_region".to_string(),
    }
}

pub fn read_all_words(ptr: usize, count: usize) -> Vec<usize> {
    if ptr == 0 || count == 0 || count > (1 << 20) {
        return Vec::new();
    }
    let bytes = read_bytes_guarded(ptr, count * core::mem::size_of::<usize>());
    bytes
        .chunks_exact(core::mem::size_of::<usize>())
        .map(|c| usize::from_le_bytes(c.try_into().unwrap()))
        .collect()
}

pub fn preview_words(words: &[usize], total: usize) -> String {
    let v: Vec<String> = words.iter().map(|w| format!("{w:#x}")).collect();
    let more = total.saturating_sub(words.len());
    if more > 0 {
        format!("[{} ... +{more} more]", v.join(","))
    } else {
        format!("[{}]", v.join(","))
    }
}

pub fn read_words(ptr: usize, count: usize, max: usize) -> Vec<usize> {
    let n = count.min(max);
    let bytes = read_bytes_guarded(ptr, n * core::mem::size_of::<usize>());
    bytes
        .chunks_exact(core::mem::size_of::<usize>())
        .map(|c| usize::from_le_bytes(c.try_into().unwrap()))
        .collect()
}

pub fn fail_outcome() -> (i32, u32) {
    (BOOL_FALSE, ERROR_NOT_SUPPORTED)
}

pub const REASON: &str = "no PC backend for physical-page semantics; identical to the old stub (FALSE); observe-only. \
                          Whether the image needs a real mapping here: UNKNOWN";

#[cfg(windows)]
#[link(name = "kernel32")]
unsafe extern "system" {
    fn SetLastError(code: u32);
    fn GetCurrentThreadId() -> u32;
}

#[cfg(windows)]
fn finish(seq: u64, name: &str, head: String, detail: String) -> i32 {
    let (ret, gle) = fail_outcome();
    unsafe { SetLastError(gle) };
    ledger_ret(seq, ret as i64);
    trace(&format!(
        "CALL typed {name} {head} | {detail} | ret={ret} gle={gle} grade=UNKNOWN reason=\"{REASON}\" | caller={}",
        crate::diag_veh::backtrace_string(0, 6)
    ));
    ret
}

#[cfg(windows)]
#[no_mangle]
pub unsafe extern "system" fn rtc_typed_xmem_map_physical_pages(
    virtual_address: *mut c_void,
    number_of_pages: usize,
    page_array: *const usize,
) -> i32 {
    let _ = ensure_init();
    let seq = set_last_call(CALL_XMEM_MAP_PHYSICAL_PAGES);
    let regions = regions_snapshot();
    let preview = read_words(page_array as usize, number_of_pages, PREVIEW_MAX);
    let head = format!(
        "CALL typed XMemMapPhysicalPages a0={:#x} a1={number_of_pages:#x} a2={:#x} | va {} | pages{} (read {}/{})",
        virtual_address as usize,
        page_array as usize,
        describe_region(virtual_address as usize, &regions),
        preview_words(&preview, number_of_pages),
        preview.len(),
        number_of_pages
    );

    let _batch = crate::phys_map::batch_lock();
    let (rs, rtid, rt0) = if race_enabled() { race_start() } else { (0, 0, 0) };
    let result = if page_array.is_null() {
        crate::phys_map::unmap(virtual_address, number_of_pages)
    } else {
        let full = read_all_words(page_array as usize, number_of_pages);
        if full.len() != number_of_pages {
            Err(87)
        } else {
            crate::phys_map::map_contiguous(virtual_address, &full)
        }
    };
    if rtid != 0 {
        let va = virtual_address as usize;
        let end = va.saturating_add(number_of_pages.saturating_mul(RACE_PAGE));
        let op = if page_array.is_null() { "clear" } else { "map" };
        let kind = if page_array.is_null() { "Null" } else { "contiguous" };
        let gle = result.err().unwrap_or(0);
        let t1 = race_now_ns();
        race_log_call(op, rs, rtid, rt0, t1, va, end, number_of_pages, 1, kind, result.is_ok(), gle, page_array as usize);
        race_log_span(op, rs, rtid, rt0, t1, va, end, number_of_pages, result.is_ok());
    }
    match result {
        Ok(mapped) => {
            ledger_ret(seq, 1);
            trace(&format!("{head} | ret=1 gle=0 grade=MEASURED-MAPPING mapped={mapped} | caller={}", crate::diag_veh::backtrace_string(0, 6)));
            1
        }
        Err(e) => {
            unsafe { SetLastError(e) };
            ledger_ret(seq, 0);
            trace(&format!("{head} | ret=0 gle={e} grade=HONEST-FAILURE reason=\"section mapping refused\" | caller={}", crate::diag_veh::backtrace_string(0, 6)));
            0
        }
    }
}

#[cfg(windows)]
#[no_mangle]
pub unsafe extern "system" fn rtc_typed_xmem_map_physical_pages_scatter(
    virtual_address_array: *mut *mut c_void,
    number_of_pages: usize,
    page_array: *const usize,
) -> i32 {
    let _ = ensure_init();
    let seq = set_last_call(CALL_XMEM_MAP_PHYSICAL_PAGES_SCATTER);
    let regions = regions_snapshot();
    let va_preview = read_words(virtual_address_array as usize, number_of_pages, PREVIEW_MAX);
    let page_preview = read_words(page_array as usize, number_of_pages, PREVIEW_MAX);
    let first = va_preview.first().map(|v| describe_region(*v, &regions)).unwrap_or_else(|| "no_va_read".into());
    let head = format!(
        "CALL typed XMemMapPhysicalPagesScatter a0={:#x} a1={number_of_pages:#x} a2={:#x} | va_array{} first_va {first} | pages{}",
        virtual_address_array as usize,
        page_array as usize,
        preview_words(&va_preview, number_of_pages),
        preview_words(&page_preview, number_of_pages)
    );

    let vas = read_all_words(virtual_address_array as usize, number_of_pages);
    let pages = read_all_words(page_array as usize, number_of_pages);
    let _batch = crate::phys_map::batch_lock();
    let (rs, rtid, rt0) = if race_enabled() { race_start() } else { (0, 0, 0) };
    let spans = if rtid != 0 { race_spans(&vas) } else { Vec::new() };
    let kind = if page_array.is_null() {
        crate::abi_pages::ArrayKind::Null
    } else {
        crate::abi_pages::classify_words(&pages)
    };
    let allow_mixed = mixed_enabled();
    let plan = crate::phys_map::plan_scatter_ex(kind, number_of_pages, allow_mixed);
    let mut mapped = 0usize;
    let mut error = 0u32;
    let mut failed_at: Option<(usize, usize, usize, u32)> = None;
    if vas.len() == number_of_pages && pages.len() == number_of_pages {
        match plan {
            crate::phys_map::MapOp::Fail { gle } => {
                // P-0051: name the shape instead of only refusing it. The array
                // was fully read above; no image or title memory is modified.
                let zero = pages.iter().filter(|&&v| v == 0).count();
                let first_nonzero = pages.iter().position(|&v| v != 0);
                crate::typed_common::trace(&format!(
                    "SCATTERSHAPE kind={kind:?} pages={} zero={zero} nonzero={} first_nonzero={first_nonzero:?}",
                    pages.len(),
                    pages.len().saturating_sub(zero)
                ));
                error = gle;
            }
            crate::phys_map::MapOp::Unmap { .. } => {
                // Console "clear": a zero page tears the mapping down (MEASURED, P-0027:
                // returning FALSE here made the title assert at IMG+0xf2cc4b).
                for va in vas.iter() {
                    let _ = crate::phys_map::unmap(*va as *mut c_void, 1);
                    mapped += 1;
                }
            }
            crate::phys_map::MapOp::Map { .. } => {
                for (i, (va, number)) in vas.iter().zip(pages.iter()).enumerate() {
                    if *number == 0 {
                        let _ = crate::phys_map::unmap(*va as *mut c_void, 1);
                        mapped += 1;
                        continue;
                    }
                    match crate::phys_map::map_contiguous(*va as *mut c_void, &[*number]) {
                        Ok(_) => mapped += 1,
                        Err(e) => {
                            error = e;
                            failed_at = Some((i, *va, *number, e));
                            break;
                        }
                    }
                }
            }
        }
    } else {
        error = 87;
    }
    if let Some((i, va, number, e)) = failed_at {
        // P-0033: name the exact element that failed instead of only the call.
        crate::typed_common::trace(&format!(
            "SCATTERFAIL i={i}/{number_of_pages} va={va:#x} page={number:#x} gle={e} \
             kind={kind:?} mapped_before={mapped} va_region={}",
            describe_region(va, &regions)
        ));
        crate::page_ledger::dump_covering(va, number);
        // All-or-nothing: undo what this call already mapped, so the title never sees a
        // half-applied batch (it treats FALSE as "nothing happened").
        for (j, va2) in vas.iter().enumerate().take(i) {
            let _ = crate::phys_map::unmap(*va2 as *mut c_void, 1);
            let _ = j;
        }
    }
    if rtid != 0 {
        let (va_min, va_max) = match (spans.first(), spans.last()) {
            (Some(f), Some(l)) => (f.0, l.1),
            _ => (0, 0),
        };
        let op = match plan {
            crate::phys_map::MapOp::Unmap { .. } => "clear",
            crate::phys_map::MapOp::Map { .. } => "scatter",
            crate::phys_map::MapOp::Fail { .. } => "scatter_fail",
        };
        let t1 = race_now_ns();
        race_log_call(
            op, rs, rtid, rt0, t1, va_min, va_max, number_of_pages, spans.len(),
            &format!("{kind:?}"), error == 0, error, page_array as usize,
        );
        for (start, end, count) in spans.iter().copied() {
            race_log_span(op, rs, rtid, rt0, t1, start, end, count, error == 0);
        }
    }
    crate::page_ledger::record(
        crate::page_ledger::SITE_SCATTER,
        kind_code(kind),
        page_array as usize,
        pages.len(),
        &pages,
        if error == 0 { 1 } else { 0 },
        error,
    );
    if error == 0 {
        ledger_ret(seq, 1);
        trace(&format!("{head} | ret=1 gle=0 grade=MEASURED-MAPPING mapped={mapped} | caller={}", crate::diag_veh::backtrace_string(0, 6)));
        1
    } else {
        unsafe { SetLastError(error) };
        ledger_ret(seq, 0);
        trace(&format!("{head} | ret=0 gle={error} grade=HONEST-FAILURE mapped={mapped} | caller={}", crate::diag_veh::backtrace_string(0, 6)));
        0
    }
}

#[cfg(windows)]
#[no_mangle]
pub unsafe extern "system" fn rtc_typed_xmem_allocate_physical_pages(
    xmem_flags: u64,
    number_of_pages: *mut usize,
    page_array: *mut usize,
) -> i32 {
    let _ = ensure_init();
    let seq = set_last_call(CALL_XMEM_ALLOCATE_PHYSICAL_PAGES);
    let n_in = read_words(number_of_pages as usize, 1, 1).first().copied();

    if phys_backing_enabled() {
        if let Some(n) = n_in {
            match crate::page_pool::allocate(n, page_array) {
                Ok(a) => {
                    // P-0033 (H2.1): read the array back, so "we returned TRUE without the
                    // numbers" is measurable instead of assumed. Also feeds the page ledger.
                    let back = read_all_words(page_array as usize, n);
                    let all_valid = back.len() == n
                        && back.iter().all(|&v| crate::abi_pages::page_number_ok(v));
                    crate::page_ledger::record(
                        crate::page_ledger::SITE_READBACK,
                        if all_valid { 4 } else { 3 },
                        page_array as usize,
                        back.len(),
                        &back,
                        if all_valid { 1 } else { 0 },
                        0,
                    );
                    if !all_valid {
                        trace(&format!(
                            "PAGENUM alloc readback MISMATCH n={n} back_len={} first={:#x} \
                             invalid={} -> contract violation",
                            back.len(),
                            back.first().copied().unwrap_or(0),
                            back.iter().filter(|&&v| !crate::abi_pages::page_number_ok(v)).count()
                        ));
                    }
                    ledger_ret(seq, 1);
                    trace(&format!(
                        "CALL typed XMemAllocatePhysicalPages a0={xmem_flags:#x} a1={:#x} a2={:#x} | \
                         xmem[{}] pages={} bytes={} first_page={:#x} | ret=1 grade=MEASURED-BACKING \
                         reason=\"real pagefile-backed section; page numbers are ours, 16-frame units; \
                         mapping via phys_map (P-0021/P-0040)\" | caller={}",
                        number_of_pages as usize,
                        page_array as usize,
                        decode_xmem_flags(xmem_flags),
                        a.pages,
                        a.bytes,
                        a.first_page,
                        crate::diag_veh::backtrace_string(0, 6)
                    ));
                    return 1;
                }
                Err(gle) => {
                    unsafe { SetLastError(gle) };
                    ledger_ret(seq, 0);
                    trace(&format!(
                        "CALL typed XMemAllocatePhysicalPages a0={xmem_flags:#x} | xmem[{}] pages={n} | \
                         ret=0 gle={gle} reason=\"section creation failed\" | caller={}",
                        decode_xmem_flags(xmem_flags),
                        crate::diag_veh::backtrace_string(0, 6)
                    ));
                    return 0;
                }
            }
        }
    }

    let n_txt = match n_in {
        Some(n) => format!("*NumberOfPages(in)={n:#x} (unchanged: call fails)"),
        None => "NumberOfPages unreadable".into(),
    };
    finish(
        seq,
        "XMemAllocatePhysicalPages",
        format!("a0={xmem_flags:#x} a1={:#x} a2={:#x}", number_of_pages as usize, page_array as usize),
        format!("xmem[{}] {n_txt}", decode_xmem_flags(xmem_flags)),
    )
}

#[cfg(windows)]
fn phys_backing_enabled() -> bool {
    !matches!(std::env::var("RTC_XMEM_PHYS").as_deref(), Ok("off"))
}

#[cfg(windows)]
#[no_mangle]
pub unsafe extern "system" fn rtc_typed_xmem_transfer_memory(transfer_type: u32, transfer_size: usize) -> i32 {
    let _ = ensure_init();
    let seq = set_last_call(CALL_XMEM_TRANSFER_MEMORY);
    finish(
        seq,
        "XMemTransferMemory",
        format!("a0={transfer_type:#x} a1={transfer_size:#x}"),
        "TransferType meaning UNKNOWN (not decoded)".to_string(),
    )
}

fn kind_code(kind: crate::abi_pages::ArrayKind) -> u8 {
    use crate::abi_pages::ArrayKind;
    match kind {
        ArrayKind::Null => 1,
        ArrayKind::AllZero => 2,
        ArrayKind::Mixed => 3,
        ArrayKind::Filled => 4,
    }
}

#[cfg(test)]
mod tests {    use super::*;

    fn reg(base: usize, size: usize, flags: u64) -> Region {
        Region { base, size, xmem_flags: flags, orig_type: 0x2040_2000, host_type: 0x2000 }
    }

    #[test]
    fn region_lookup_is_half_open() {
        let rs = [reg(0x1000_0000, 0x1000, 0x21), reg(0x2000_0000, 0x2000, 0x3)];
        assert_eq!(find_region(0x1000_0000, &rs).unwrap().1, 0);
        assert_eq!(find_region(0x1000_0fff, &rs).unwrap().1, 0xfff);
        assert!(find_region(0x1000_1000, &rs).is_none());
        assert_eq!(find_region(0x2000_1000, &rs).unwrap().0.xmem_flags, 0x3);
        assert!(find_region(0, &rs).is_none());
        assert!(find_region(0x5, &[]).is_none());
    }

    #[test]
    fn region_description_decodes_flags() {
        let rs = [reg(0x1000_0000, 0x6_0000_0000, 0x21)];
        let d = describe_region(0x1000_0000 + 0x20000, &rs);
        assert!(d.contains("off=0x20000"));
        assert!(d.contains("CPU|MAPPABLE"));
        assert_eq!(describe_region(1, &rs), "NOT_in_any_recorded_region");
    }

    #[test]
    fn preview_marks_truncation() {
        assert_eq!(preview_words(&[1, 2], 2), "[0x1,0x2]");
        assert_eq!(preview_words(&[1, 2], 100), "[0x1,0x2 ... +98 more]");
        assert_eq!(preview_words(&[], 0), "[]");
    }

    #[test]
    fn every_wrapper_fails_honestly() {

        assert_eq!(fail_outcome(), (0, ERROR_NOT_SUPPORTED));
    }

    #[test]
    fn read_words_never_reads_unreadable_memory() {
        assert!(read_words(0, 5, 8).is_empty());
    }

    #[test]
    fn race_flag_is_opt_in_only() {
        assert!(race_flag(Some("1")));
        assert!(!race_flag(Some("0")));
        assert!(!race_flag(Some("true")));
        assert!(!race_flag(None));
    }

    #[test]
    fn race_spans_merge_adjacent_pages_and_keep_gaps() {
        let base = 0x20_0000_0000usize;
        let vas = [
            base + 2 * RACE_PAGE,
            base + RACE_PAGE,
            base,
            base,
            base + 5 * RACE_PAGE,
            base + 6 * RACE_PAGE,
        ];
        assert_eq!(
            race_spans(&vas),
            vec![
                (base, base + 3 * RACE_PAGE, 3),
                (base + 5 * RACE_PAGE, base + 7 * RACE_PAGE, 2),
            ]
        );
    }
}
