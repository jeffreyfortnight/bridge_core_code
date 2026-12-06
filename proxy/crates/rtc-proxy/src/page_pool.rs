
use core::ffi::c_void;
use std::collections::HashMap;
use std::sync::Mutex;

pub const PAGE: usize = 0x1_0000;

pub const FRAMES: usize = PAGE >> 12;

const MAX_PAGE_NUMBER: usize = 1 << 24;

#[link(name = "kernel32")]
unsafe extern "system" {
    fn CreateFileMappingW(
        file: *mut c_void,
        attributes: *const c_void,
        protect: u32,
        max_high: u32,
        max_low: u32,
        name: *const u16,
    ) -> *mut c_void;
    fn GetLastError() -> u32;
    fn GlobalMemoryStatusEx(out: *mut MemStatusEx) -> i32;
    fn VirtualQuery(addr: *const c_void, out: *mut Mbi, len: usize) -> usize;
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

const _: () = assert!(core::mem::size_of::<Mbi>() == 48);

const MEM_COMMIT: u32 = 0x1000;
const ERROR_INVALID_PARAMETER: u32 = 87;

fn writable(addr: usize, len: usize) -> bool {
    if addr == 0 || len == 0 {
        return false;
    }
    let mut got = 0usize;
    let mut cur = addr;
    while got < len {
        let mut m = Mbi {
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
        if unsafe { VirtualQuery(cur as *const c_void, &mut m, core::mem::size_of::<Mbi>()) } == 0 {
            return false;
        }

        let ok = m.state == MEM_COMMIT
            && (m.protect & 0xCC) != 0
            && (m.protect & 0x101) == 0;
        if !ok {
            return false;
        }
        let end = m.base.saturating_add(m.region_size);
        if end <= cur {
            return false;
        }
        let take = (len - got).min(end - cur);
        got += take;
        cur = cur.saturating_add(take);
    }
    true
}

#[repr(C)]
struct MemStatusEx {
    len: u32,
    load: u32,
    total_phys: u64,
    avail_phys: u64,
    total_page_file: u64,
    avail_page_file: u64,
    total_virtual: u64,
    avail_virtual: u64,
    avail_extended_virtual: u64,
}

fn free_commit() -> u64 {
    let mut m = MemStatusEx {
        len: core::mem::size_of::<MemStatusEx>() as u32,
        load: 0,
        total_phys: 0,
        avail_phys: 0,
        total_page_file: 0,
        avail_page_file: 0,
        total_virtual: 0,
        avail_virtual: 0,
        avail_extended_virtual: 0,
    };
    if unsafe { GlobalMemoryStatusEx(&mut m) } != 0 {
        m.avail_page_file
    } else {
        0
    }
}

const PAGE_READWRITE: u32 = 0x04;
/// P-0033: SEC_RESERVE — pages are reserved, committed on first touch.
const SEC_RESERVE: u32 = 0x0400_0000;
const INVALID_HANDLE_VALUE: *mut c_void = usize::MAX as *mut c_void;

/// `RTC_POOL_COMMIT=demand` (default `whole` = current behaviour): the pool section is
/// created SEC_RESERVE, so a 6.1 GiB pool costs no commit until the title touches a page.
fn pool_commit_demand() -> bool {
    static FLAG: std::sync::OnceLock<bool> = std::sync::OnceLock::new();
    *FLAG.get_or_init(|| matches!(std::env::var("RTC_POOL_COMMIT").ok().as_deref(), Some("demand")))
}

struct Section {
    handle: usize,
    pages: usize,

    used: Vec<bool>,
}

struct Pool {

    allocations: Vec<usize>,

    sections: Vec<Option<Section>>,

    table: HashMap<usize, (usize, usize, bool)>,
    next_page: usize,
}

static POOL: std::sync::OnceLock<Mutex<Pool>> = std::sync::OnceLock::new();

/// P-0033: census of issued page numbers (PAGENUM line).
static CENSUS: Mutex<crate::abi_pages::Census> = Mutex::new(crate::abi_pages::Census {
    issued_total: 0,
    min: 0,
    max: 0,
    unaligned: 0,
    over_ceiling: 0,
    zero_issued: 0,
});

pub fn census_line() -> String {
    CENSUS.lock().map(|c| c.line()).unwrap_or_else(|e| e.into_inner().line())
}

fn pool() -> &'static Mutex<Pool> {
    POOL.get_or_init(|| {
        Mutex::new(Pool {
            allocations: Vec::new(),
            sections: Vec::new(),
            table: HashMap::new(),
            next_page: FRAMES,
        })
    })
}

pub struct Allocated {
    pub first_page: usize,
    pub pages: usize,
    pub bytes: usize,
}

pub fn allocate(pages: usize, out: *mut usize) -> Result<Allocated, u32> {
    if pages == 0 || out.is_null() {
        return Err(ERROR_INVALID_PARAMETER);
    }
    let bytes = match pages.checked_mul(PAGE) {
        Some(b) => b,
        None => return Err(ERROR_INVALID_PARAMETER),
    };
    let need = match pages.checked_mul(core::mem::size_of::<usize>()) {
        Some(n) => n,
        None => return Err(ERROR_INVALID_PARAMETER),
    };
    if !writable(out as usize, need) {
        crate::typed_common::trace(&format!(
            "page_pool reserve pages={pages} out={out:p} -> ERROR_INVALID_PARAMETER (destination not writable for {need} bytes)"
        ));
        return Err(ERROR_INVALID_PARAMETER);
    }

    let mut pool = pool().lock().unwrap_or_else(|e| e.into_inner());
    let first = pool.next_page;
    let span = pages.saturating_mul(FRAMES);
    if first.saturating_add(span) > MAX_PAGE_NUMBER {

        crate::typed_common::trace(&format!(
            "page_pool reserve pages={pages} first={first:#x} -> ERROR_INVALID_PARAMETER (page table bound {MAX_PAGE_NUMBER:#x})"
        ));
        return Err(ERROR_INVALID_PARAMETER);
    }
    let index = pool.allocations.len();
    pool.allocations.push(pages);
    pool.sections.push(None);
    for i in 0..pages {
        let number = first + i * FRAMES;
        pool.table.insert(number, (index, i, false));
        unsafe { out.add(i).write(number) };
    }
    pool.next_page = first + span + FRAMES;

    // P-0033: every number we hand out must survive the title's 21-bit frame field
    // (page number = 16 frames, stored as number >> 4). Counted here, reported as PAGENUM.
    {
        let mut census = CENSUS.lock().unwrap_or_else(|e| e.into_inner());
        for i in 0..pages {
            census.note(first + i * FRAMES);
        }
        if census.issued_total < 64 || census.issued_total % 4096 < pages as u64 {
            let line = census.line();
            drop(census);
            crate::typed_common::trace(&line);
        }
    }

    crate::typed_common::trace(&format!(
        "page_pool reserve pages={pages} bytes={bytes:#x} first={first:#x} free_commit={:#x} -> ok (section deferred)",
        free_commit()
    ));
    Ok(Allocated { first_page: first, pages, bytes })
}

fn ensure_section(pool: &mut Pool, alloc: usize) -> Result<usize, u32> {
    if let Some(sec) = pool.sections.get(alloc).and_then(|s| s.as_ref()) {
        return Ok(sec.handle);
    }
    let pages = *pool.allocations.get(alloc).ok_or(87u32)?;
    let bytes = pages.checked_mul(PAGE).ok_or(87u32)?;
    let free_before = free_commit();
    let demand = pool_commit_demand();
    let protect = PAGE_READWRITE | if demand { SEC_RESERVE } else { 0 };
    let handle = unsafe {
        CreateFileMappingW(
            INVALID_HANDLE_VALUE,
            core::ptr::null(),
            protect,
            (bytes >> 32) as u32,
            bytes as u32,
            core::ptr::null(),
        )
    };
    if handle.is_null() {
        let err = unsafe { GetLastError() };
        crate::typed_common::trace(&format!(
            "page_pool section alloc={alloc} pages={pages} bytes={bytes:#x} mode={} \
             free_commit={free_before:#x} -> err={err}",
            if demand { "demand" } else { "whole" }
        ));
        return Err(err);
    }
    crate::typed_common::trace(&format!(
        "page_pool section alloc={alloc} pages={pages} bytes={bytes:#x} mode={} \
         free_commit={free_before:#x} free_after={:#x} -> ok",
        if demand { "demand" } else { "whole" },
        free_commit()
    ));
    if let Some(slot) = pool.sections.get_mut(alloc) {
        *slot = Some(Section {
            handle: handle as usize,
            pages,
            used: vec![false; pages],
        });
    }
    Ok(handle as usize)
}

pub fn lookup(number: usize) -> Option<(usize, usize)> {
    let mut pool = pool().lock().unwrap_or_else(|e| e.into_inner());
    let (alloc, index, bound) = *pool.table.get(&number)?;
    if !bound {
        return None;
    }
    let handle = ensure_section(&mut pool, alloc).ok()?;
    Some((handle, index))
}

pub fn bind(number: usize, desired: Option<usize>) -> Option<(usize, usize)> {
    let mut pool = pool().lock().unwrap_or_else(|e| e.into_inner());
    let (alloc, home, bound) = *pool.table.get(&number)?;
    if bound {
        let handle = pool.sections.get(alloc).and_then(|s| s.as_ref())?.handle;
        return Some((handle, home));
    }
    let handle = ensure_section(&mut pool, alloc).ok()?;
    let (handle, index) = {
        let sec = pool.sections.get_mut(alloc)?.as_mut()?;
        let index = choose_index(sec.pages, &sec.used, home, desired)?;
        sec.used[index] = true;
        (handle, index)
    };
    let entry = pool.table.get_mut(&number)?;
    entry.1 = index;
    entry.2 = true;
    Some((handle, index))
}

pub fn choose_index(pages: usize, used: &[bool], home: usize, desired: Option<usize>) -> Option<usize> {
    let free = |i: usize| i < pages && !used.get(i).copied().unwrap_or(true);
    if let Some(d) = desired.filter(|&d| free(d)) {
        return Some(d);
    }
    if free(home) {
        return Some(home);
    }
    (0..pages).find(|&i| free(i))
}

pub fn stats() -> (usize, usize, usize) {
    let pool = pool().lock().unwrap_or_else(|e| e.into_inner());
    let created: Vec<&Section> = pool.sections.iter().flatten().collect();
    let bytes: usize = created.iter().map(|s| s.pages * PAGE).sum();
    (created.len(), pool.table.len(), bytes)
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn page_is_sixteen_frames() {
        assert_eq!(FRAMES, 16);
        assert_eq!(PAGE, 0x1_0000);
    }

    #[test]
    fn page_numbers_are_multiples_of_sixteen() {

        for i in 0..64 {
            let n = FRAMES + i * FRAMES;
            assert_eq!(n % FRAMES, 0);
            assert!(n >> 4 < (1 << 21));
        }
    }

    #[test]
    fn default_layout_uses_the_home_index() {
        assert_eq!(choose_index(4, &[false; 4], 3, None), Some(3));

        assert_eq!(choose_index(4, &[true, false, false, false], 0, None), Some(1));
    }

    #[test]
    fn aligned_layout_prefers_the_reservation_offset() {
        assert_eq!(choose_index(4, &[false; 4], 0, Some(2)), Some(2));

        assert_eq!(choose_index(4, &[false, false, true, false], 0, Some(2)), Some(0));
        assert_eq!(choose_index(4, &[false; 4], 0, Some(9)), Some(0));
    }

    #[test]
    fn a_full_section_refuses_instead_of_overwriting() {
        assert_eq!(choose_index(2, &[true, true], 0, Some(1)), None);
    }

    #[test]
    fn bind_is_stable_across_later_mappings() {
        let mut out = [0usize; 4];
        allocate(4, out.as_mut_ptr()).expect("pages");

        assert_eq!(bind(out[1], Some(3)).map(|(_, i)| i), Some(3));
        assert_eq!(bind(out[1], Some(0)).map(|(_, i)| i), Some(3));

        assert_eq!(bind(out[2], Some(0)).map(|(_, i)| i), Some(0));
    }

    #[test]
    fn aligned_runs_win_over_another_pages_home() {

        let mut out = [0usize; 8];
        allocate(8, out.as_mut_ptr()).expect("pages");
        for (token_start, desired_start) in [(0usize, 4usize), (4, 0)] {
            for i in 0..4 {
                assert_eq!(
                    bind(out[token_start + i], Some(desired_start + i)).map(|(_, idx)| idx),
                    Some(desired_start + i)
                );
            }
        }
    }

    #[test]
    fn sections_are_created_lazily_and_are_per_allocation() {
        let mut a = [0usize; 2];
        let mut b = [0usize; 2];
        allocate(2, a.as_mut_ptr()).expect("a");
        allocate(2, b.as_mut_ptr()).expect("b");
        let (ha, ia) = bind(a[0], None).expect("a0");
        let (hb, ib) = bind(b[0], None).expect("b0");
        assert_ne!(ha, hb, "one section per allocation");
        assert_eq!(ia, 0);
        assert_eq!(ib, 0);

        assert_eq!(bind(a[1], None).map(|(h, _)| h), Some(ha));

        assert_eq!(lookup(a[1]).map(|(h, _)| h), Some(ha));
    }
}
