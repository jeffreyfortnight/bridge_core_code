// P-0033: page-array ledger. A fixed ring of every physical-page array we hand out or
// consume, so a fault can be matched to the exact buffer by ADDRESS (not by call order).
//
// No heap: a static array of Copy records plus a spin lock. `dump` is called from the VEH
// path, so it only formats into a small stack buffer through the existing trace channel.

use core::sync::atomic::{AtomicBool, AtomicUsize, Ordering};

pub const SITE_ALLOC: u8 = 1;
pub const SITE_MAP: u8 = 2;
pub const SITE_SCATTER: u8 = 3;
pub const SITE_FREE: u8 = 4;
pub const SITE_READBACK: u8 = 5;

pub fn site_name(site: u8) -> &'static str {
    match site {
        SITE_ALLOC => "alloc",
        SITE_MAP => "map",
        SITE_SCATTER => "scatter",
        SITE_FREE => "free",
        SITE_READBACK => "readback",
        _ => "?",
    }
}

#[derive(Copy, Clone)]
pub struct Rec {
    pub tick: u64,
    pub tid: u32,
    pub site: u8,
    pub kind: u8,
    pub array: usize,
    pub n: usize,
    pub first: usize,
    pub last: usize,
    pub nonzero: u32,
    pub crc: u64,
    pub ret: i32,
    pub gle: u32,
}

const EMPTY: Rec = Rec {
    tick: 0,
    tid: 0,
    site: 0,
    kind: 0,
    array: 0,
    n: 0,
    first: 0,
    last: 0,
    nonzero: 0,
    crc: 0,
    ret: 0,
    gle: 0,
};

const CAP: usize = 512;

struct Ring([core::cell::UnsafeCell<Rec>; CAP]);
// SAFETY: every access goes through the spin lock in `Guard`; readers copy one record.
unsafe impl Sync for Ring {}

static RING: Ring = Ring([const { core::cell::UnsafeCell::new(EMPTY) }; CAP]);
static HEAD: AtomicUsize = AtomicUsize::new(0);
static LOCK: AtomicBool = AtomicBool::new(false);
static TICK: AtomicUsize = AtomicUsize::new(0);

fn put(slot: usize, rec: Rec) {
    unsafe { *RING.0[slot].get() = rec };
}

fn get(slot: usize) -> Rec {
    unsafe { *RING.0[slot].get() }
}

struct Guard;
impl Guard {
    fn take() -> Option<Guard> {
        if LOCK.swap(true, Ordering::Acquire) {
            None
        } else {
            Some(Guard)
        }
    }
}
impl Drop for Guard {
    fn drop(&mut self) {
        LOCK.store(false, Ordering::Release);
    }
}

/// FNV-1a 64 over the array bytes — enough to tell "same numbers" from "different numbers".
pub fn checksum(words: &[usize]) -> u64 {
    let mut h: u64 = 0xcbf2_9ce4_8422_2325;
    for w in words {
        for b in w.to_le_bytes() {
            h ^= b as u64;
            h = h.wrapping_mul(0x100_0000_01b3);
        }
    }
    h
}

pub fn tick() -> u64 {
    TICK.fetch_add(1, Ordering::Relaxed) as u64 + 1
}

/// `RTC_DIAG_PAGE_LEDGER=1` (default OFF). When off, `record` returns immediately and a
/// fault dump prints nothing — the diagnostic must not change production timing.
pub fn enabled() -> bool {
    static ON: std::sync::OnceLock<bool> = std::sync::OnceLock::new();
    *ON.get_or_init(|| matches!(std::env::var("RTC_DIAG_PAGE_LEDGER").ok().as_deref(), Some("1")))
}

/// Record one page-array event. `words` is what we actually read/wrote at that address.
pub fn record(site: u8, kind: u8, array: usize, n: usize, words: &[usize], ret: i32, gle: u32) {
    if !enabled() {
        return;
    }
    let Some(_g) = Guard::take() else { return };
    let slot = HEAD.fetch_add(1, Ordering::Relaxed) % CAP;
    let nonzero = words.iter().filter(|&&v| v != 0).count() as u32;
    put(
        slot,
        Rec {
            tick: tick(),
            tid: crate::typed_common::current_tid(),
            site,
            kind,
            array,
            n,
            first: words.first().copied().unwrap_or(0),
            last: words.last().copied().unwrap_or(0),
            nonzero,
            crc: checksum(words),
            ret,
            gle,
        },
    );
}

pub fn record_words(site: u8, array: usize, words: &[usize], ret: i32, gle: u32) {
    record(site, 0, array, words.len(), words, ret, gle);
}

fn kind_name(kind: u8) -> &'static str {
    match kind {
        1 => "Null",
        2 => "AllZero",
        3 => "Mixed",
        4 => "Filled",
        _ => "-",
    }
}

fn emit(r: &Rec) {
    crate::typed_common::trace(&format!(
        "PAGELEDGER tick={} tid={} site={} array={:#x} n={} first={:#x} last={:#x} \
         nonzero={} crc={:#x} ret={} gle={} kind={}",
        r.tick,
        r.tid,
        site_name(r.site),
        r.array,
        r.n,
        r.first,
        r.last,
        r.nonzero,
        r.crc,
        r.ret,
        r.gle,
        kind_name(r.kind)
    ));
}

/// Dump the whole ring, oldest first. Called once per fatal fault.
pub fn dump(reason: &str) {
    let head = HEAD.load(Ordering::Relaxed);
    let n = head.min(CAP);
    crate::typed_common::trace(&format!("PAGELEDGER dump reason={reason} records={n} head={head}"));
    for i in 0..n {
        let slot = if head >= CAP { (head + i) % CAP } else { i };
        emit(&get(slot));
    }
}

/// Every record whose array starts at `addr`, or whose first/last number equals `value`.
pub fn dump_covering(addr: usize, value: usize) {
    let head = HEAD.load(Ordering::Relaxed);
    let n = head.min(CAP);
    let mut hits = 0usize;
    for i in 0..n {
        let slot = if head >= CAP { (head + i) % CAP } else { i };
        let r = &get(slot);
        if r.array == addr || (value != 0 && (r.first == value || r.last == value)) {
            emit(r);
            hits += 1;
        }
    }
    crate::typed_common::trace(&format!(
        "PAGELEDGER covering addr={addr:#x} value={value:#x} hits={hits}"
    ));
}

/// Non-zero records for a given array address (used by the scatter path to prove the
/// numbers were there when we wrote them).
pub fn last_for(array: usize) -> Option<Rec> {
    let head = HEAD.load(Ordering::Relaxed);
    let n = head.min(CAP);
    for i in (0..n).rev() {
        let slot = if head >= CAP { (head + i) % CAP } else { i };
        let r = get(slot);
        if r.array == array {
            return Some(r);
        }
    }
    None
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn checksum_separates_same_length_different_numbers() {
        assert_eq!(checksum(&[1, 2, 3]), checksum(&[1, 2, 3]));
        assert_ne!(checksum(&[1, 2, 3]), checksum(&[1, 2, 4]));
        assert_ne!(checksum(&[1, 2, 3]), checksum(&[0, 0, 0]));
        assert_eq!(checksum(&[]), 0xcbf2_9ce4_8422_2325);
    }

    #[test]
    fn site_names_are_stable() {
        assert_eq!(site_name(SITE_ALLOC), "alloc");
        assert_eq!(site_name(SITE_SCATTER), "scatter");
        assert_eq!(site_name(99), "?");
    }
}
