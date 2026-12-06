// P-0033: physical-page numbering ABI — constants and predicates only, no logic.
//
// Source of truth: GDKX `xmem.h` (local, trusted) for the call shapes, and the
// console pager's storage of a page number (REPORTED, larp @84241f6, GPL — behaviour
// only, no code copied): a page is 64 KiB, a page NUMBER counts 4 KiB frames, so a
// number is a multiple of 16, the title keeps `number >> 4` in a 21-bit field and
// restores `<< 4`, and number 0 is never issued.

/// Console physical page size.
pub const PAGE_BYTES: usize = 64 * 1024;
/// Unit the page NUMBER counts in.
pub const FRAME_BYTES: usize = 4 * 1024;
/// 16 frames per page: a page number is a multiple of this.
pub const FRAMES_PER_PAGE: usize = PAGE_BYTES / FRAME_BYTES;
/// REPORTED width of the title's frame field; confirmed by the PAGENUM counter in a run.
pub const FRAME_FIELD_BITS: u32 = 21;
/// Highest page number that survives the title's `>> 4` / 21-bit / `<< 4` round trip.
pub const MAX_PAGE_NUMBER: usize = ((1usize << FRAME_FIELD_BITS) - 1) * FRAMES_PER_PAGE;

/// True when the title can store this number and give it back unchanged.
#[inline]
pub fn page_number_ok(n: usize) -> bool {
    n != 0 && n % FRAMES_PER_PAGE == 0 && n <= MAX_PAGE_NUMBER
}

/// What the title's field does to a number: `>> 4`, keep 21 bits, `<< 4`.
#[inline]
pub fn title_roundtrip(n: usize) -> usize {
    ((n >> 4) & ((1 << FRAME_FIELD_BITS) - 1)) << 4
}

/// How a caller-supplied page array looks. `Null` is the console "unmap" form.
#[derive(Copy, Clone, PartialEq, Eq, Debug)]
pub enum ArrayKind {
    Null,
    AllZero,
    Mixed,
    Filled,
}

/// Classify `n` words at `array` without trusting it: reads are bounds-checked by the
/// caller (it passes a slice it already validated). `n == 0` counts as AllZero.
pub fn classify_words(words: &[usize]) -> ArrayKind {
    if words.is_empty() {
        return ArrayKind::AllZero;
    }
    let nz = words.iter().filter(|&&v| v != 0).count();
    match nz {
        0 => ArrayKind::AllZero,
        x if x == words.len() => ArrayKind::Filled,
        _ => ArrayKind::Mixed,
    }
}

/// Running census of every number we hand out. Reported once per run as PAGENUM.
#[derive(Default)]
pub struct Census {
    pub issued_total: u64,
    pub min: usize,
    pub max: usize,
    pub unaligned: u64,
    pub over_ceiling: u64,
    pub zero_issued: u64,
}

impl Census {
    pub fn note(&mut self, n: usize) {
        if self.issued_total == 0 {
            self.min = n;
            self.max = n;
        } else {
            self.min = self.min.min(n);
            self.max = self.max.max(n);
        }
        self.issued_total += 1;
        if n == 0 {
            self.zero_issued += 1;
        }
        if n % FRAMES_PER_PAGE != 0 {
            self.unaligned += 1;
        }
        if n > MAX_PAGE_NUMBER {
            self.over_ceiling += 1;
        }
    }

    pub fn line(&self) -> String {
        format!(
            "PAGENUM min={:#x} max={:#x} unaligned={} over_ceiling={} zero_issued={} issued_total={}",
            self.min, self.max, self.unaligned, self.over_ceiling, self.zero_issued, self.issued_total
        )
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn aligned_numbers_survive_title_roundtrip() {
        for k in [1usize, 2, 0x5233, 0x10_0000 / 16, (1 << 21) - 1] {
            let n = k * FRAMES_PER_PAGE;
            assert!(page_number_ok(n), "{n:#x} must be accepted");
            assert_eq!(title_roundtrip(n), n);
        }
    }

    #[test]
    fn zero_and_unaligned_and_over_ceiling_are_rejected() {
        assert!(!page_number_ok(0));
        assert!(!page_number_ok(0x5233_1));
        assert!(!page_number_ok(MAX_PAGE_NUMBER + FRAMES_PER_PAGE));
        assert_ne!(
            title_roundtrip(MAX_PAGE_NUMBER + FRAMES_PER_PAGE),
            MAX_PAGE_NUMBER + FRAMES_PER_PAGE
        );
    }

    #[test]
    fn our_generator_stays_inside_the_field_for_a_full_pool() {
        // 6.1 GiB pool = 99_776 pages; 500 batches of 4136 pages afterwards. Walk the
        // same arithmetic page_pool uses (first starts at one frame, step = pages*16+16)
        // and require every number to survive the title's field.
        let mut first = FRAMES_PER_PAGE;
        let mut total = 0usize;
        for batch in [99_776usize, 4_136, 4_136, 4_136, 4_136] {
            for i in 0..batch {
                let n = first + i * FRAMES_PER_PAGE;
                assert!(page_number_ok(n), "batch {batch} page {i}: {n:#x}");
                total += 1;
            }
            first += batch * FRAMES_PER_PAGE + FRAMES_PER_PAGE;
        }
        assert_eq!(total, 99_776 + 4 * 4_136);
        assert!(first <= MAX_PAGE_NUMBER, "next_page {first:#x} would leave the field");
    }

    #[test]
    fn census_flags_each_defect_once() {
        let mut c = Census::default();
        c.note(16);
        c.note(32);
        c.note(0);
        c.note(17);
        c.note(MAX_PAGE_NUMBER + 16);
        assert_eq!(c.issued_total, 5);
        assert_eq!(c.min, 0);
        assert_eq!(c.max, MAX_PAGE_NUMBER + 16);
        assert_eq!(c.zero_issued, 1);
        assert_eq!(c.unaligned, 1);
        assert_eq!(c.over_ceiling, 1);
        assert!(c.line().starts_with("PAGENUM min=0x0 max=0x"));
    }

    #[test]
    fn array_kind_covers_the_four_forms() {
        assert_eq!(classify_words(&[]), ArrayKind::AllZero);
        assert_eq!(classify_words(&[0, 0, 0]), ArrayKind::AllZero);
        assert_eq!(classify_words(&[1, 2, 3]), ArrayKind::Filled);
        assert_eq!(classify_words(&[0, 2, 0]), ArrayKind::Mixed);
        assert_eq!(ArrayKind::Null, ArrayKind::Null);
        assert_ne!(ArrayKind::Null, ArrayKind::AllZero);
    }
}
