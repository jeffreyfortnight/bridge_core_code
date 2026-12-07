
#![allow(dead_code)]

use std::sync::OnceLock;

const KIB_64: u64 = 64 << 10;
const MIB_4: u64 = 4 << 20;
const FAIL: u64 = u64::MAX;

pub const MAX_DESCS: usize = 8;

const DIMENSION_BUFFER: u32 = 1;

#[repr(C)]
#[derive(Clone, Copy, Debug)]
pub struct ResourceDesc {
    pub dimension: u32,
    pub alignment: u64,
    pub width: u64,
    pub height: u32,
    pub depth_or_array_size: u16,
    pub mip_levels: u16,
    pub format: u32,
    pub sample_count: u32,
    pub sample_quality: u32,
    pub layout: u32,
    pub flags: u32,
}

const _: () = assert!(core::mem::size_of::<ResourceDesc>() == 56);
// P-0033: these offsets are the PC D3D12_RESOURCE_DESC ones (Alignment is UINT64 at 0x08,
// so the struct is 56 bytes, not 44). devwrap writes flags through offset 0x30; keep both
// the typed view and the raw view honest.
const _: () = assert!(core::mem::offset_of!(ResourceDesc, dimension) == 0x00);
const _: () = assert!(core::mem::offset_of!(ResourceDesc, alignment) == 0x08);
const _: () = assert!(core::mem::offset_of!(ResourceDesc, width) == 0x10);
const _: () = assert!(core::mem::offset_of!(ResourceDesc, height) == 0x18);
const _: () = assert!(core::mem::offset_of!(ResourceDesc, depth_or_array_size) == 0x1c);
const _: () = assert!(core::mem::offset_of!(ResourceDesc, mip_levels) == 0x1e);
const _: () = assert!(core::mem::offset_of!(ResourceDesc, format) == 0x20);
const _: () = assert!(core::mem::offset_of!(ResourceDesc, sample_count) == 0x24);
const _: () = assert!(core::mem::offset_of!(ResourceDesc, sample_quality) == 0x28);
const _: () = assert!(core::mem::offset_of!(ResourceDesc, layout) == 0x2c);
const _: () = assert!(core::mem::offset_of!(ResourceDesc, flags) == 0x30);

impl ResourceDesc {

    pub unsafe fn read(at: *const u8) -> Option<Self> {
        if at.is_null() || !crate::devwrap::readable(at as usize, 56) {
            return None;
        }
        let mut bytes = [0u8; 56];
        unsafe { core::ptr::copy_nonoverlapping(at, bytes.as_mut_ptr(), 56) };
        Some(Self::from_bytes(&bytes))
    }

    pub fn from_bytes(bytes: &[u8; 56]) -> Self {
        let u32_at = |o: usize| u32::from_le_bytes(bytes[o..o + 4].try_into().unwrap());
        let u64_at = |o: usize| u64::from_le_bytes(bytes[o..o + 8].try_into().unwrap());
        let u16_at = |o: usize| u16::from_le_bytes(bytes[o..o + 2].try_into().unwrap());
        Self {
            dimension: u32_at(0),
            alignment: u64_at(8),
            width: u64_at(16),
            height: u32_at(24),
            depth_or_array_size: u16_at(28),
            mip_levels: u16_at(30),
            format: u32_at(32),
            sample_count: u32_at(36),
            sample_quality: u32_at(40),
            layout: u32_at(44),
            flags: u32_at(48),
        }
    }

    fn mips(&self) -> u32 {

        if self.mip_levels == 0 { 32 } else { u32::from(self.mip_levels) }
    }
}

#[repr(C)]
#[derive(Clone, Copy, Debug)]
pub struct ResourceDesc1 {
    pub dimension: u32,
    pub alignment: u64,
    pub width: u64,
    pub height: u32,
    pub depth_or_array_size: u16,
    pub mip_levels: u16,
    pub format: u32,
    pub sample_count: u32,
    pub sample_quality: u32,
    pub layout: u32,
    pub flags: u32,
    pub sampler_feedback_mip_region: [u32; 3],
}

const _: () = assert!(core::mem::size_of::<ResourceDesc1>() == 64);

impl ResourceDesc1 {
    pub unsafe fn read(at: *const u8) -> Option<Self> {
        if at.is_null() || !crate::devwrap::readable(at as usize, 64) {
            return None;
        }
        let mut bytes = [0u8; 64];
        unsafe { core::ptr::copy_nonoverlapping(at, bytes.as_mut_ptr(), 64) };
        Some(Self::from_bytes(&bytes))
    }

    pub fn from_bytes(bytes: &[u8; 64]) -> Self {
        let u32_at = |o: usize| u32::from_le_bytes(bytes[o..o + 4].try_into().unwrap());
        let u64_at = |o: usize| u64::from_le_bytes(bytes[o..o + 8].try_into().unwrap());
        let u16_at = |o: usize| u16::from_le_bytes(bytes[o..o + 2].try_into().unwrap());
        Self {
            dimension: u32_at(0),
            alignment: u64_at(8),
            width: u64_at(16),
            height: u32_at(24),
            depth_or_array_size: u16_at(28),
            mip_levels: u16_at(30),
            format: u32_at(32),
            sample_count: u32_at(36),
            sample_quality: u32_at(40),
            layout: u32_at(44),
            flags: u32_at(48),
            sampler_feedback_mip_region: [u32_at(52), u32_at(56), u32_at(60)],
        }
    }

    pub fn base(&self) -> ResourceDesc {
        ResourceDesc {
            dimension: self.dimension,
            alignment: self.alignment,
            width: self.width,
            height: self.height,
            depth_or_array_size: self.depth_or_array_size,
            mip_levels: self.mip_levels,
            format: self.format,
            sample_count: self.sample_count,
            sample_quality: self.sample_quality,
            layout: self.layout,
            flags: self.flags,
        }
    }
}

#[derive(Clone, Copy, PartialEq, Eq, Debug, Default)]
pub struct Placement {
    pub offset: u64,
    pub alignment: u64,
    pub size: u64,
}

#[derive(Clone, Copy, PartialEq, Eq, Debug)]
pub struct AllocInfo {
    pub size: u64,
    pub alignment: u64,
}

pub const FAILED: AllocInfo = AllocInfo { size: FAIL, alignment: 0 };

/// Formats 116..120 and 189..191 are in the trusted local GDKX `xg_xs.h` but were
/// missing from the base table; the title's format 118 (D16_UNORM_S8_UINT, 4 bytes)
/// made `for_descs` return `FAILED.size = u64::MAX`, whose high dword fired the
/// title's 32-bit size assert at `IMG+0x344196`. Opt-in so the A/B stack is intact.
pub fn texel_block_ex(format: u32, extended: bool) -> Option<(u64, u64, u64)> {
    if extended {
        let extra = match format {
            113 => (1, 1, 1),            // P8
            114 => (2, 1, 1),            // A8P8
            116 | 117 => (4, 1, 1),      // R10G10B10_xE_A2_FLOAT
            118 => (4, 1, 1),            // D16_UNORM_S8_UINT
            119 | 120 => (4, 1, 1),      // R16_UNORM_X8_TYPELESS / X16_TYPELESS_G8_UINT
            189 => (4, 1, 1),            // R10G10B10_SNORM_A2_UNORM
            190 => (2, 1, 1),            // R4G4_UNORM
            191 => (4, 1, 1),            // R24G8_UNORM
            _ => return texel_block(format),
        };
        return Some(extra);
    }
    texel_block(format)
}

pub fn texel_block(format: u32) -> Option<(u64, u64, u64)> {

    let block = match format {
        1..=4 => (16, 1, 1),
        5..=8 => (12, 1, 1),
        9..=14 => (8, 1, 1),
        15..=22 => (8, 1, 1),
        23..=26 => (4, 1, 1),
        27..=32 => (4, 1, 1),
        33..=38 => (4, 1, 1),
        39..=43 => (4, 1, 1),
        44..=47 => (4, 1, 1),
        48..=52 => (2, 1, 1),
        53..=59 => (2, 1, 1),
        60..=65 => (1, 1, 1),
        67 => (4, 1, 1),
        68 | 69 => (4, 2, 1),
        70..=72 => (8, 4, 4),
        73..=75 => (16, 4, 4),
        76..=78 => (16, 4, 4),
        79..=81 => (8, 4, 4),
        82..=84 => (16, 4, 4),
        85 | 86 => (2, 1, 1),
        87..=93 => (4, 1, 1),
        94..=96 => (16, 4, 4),
        97..=99 => (16, 4, 4),
        115 => (2, 1, 1),

        _ => return None,
    };
    Some(block)
}

fn round_up(value: u64, to: u64) -> Option<u64> {
    value.checked_add(to - 1).map(|v| v / to * to)
}

fn extended_enabled() -> bool {
    static ON: OnceLock<bool> = OnceLock::new();
    *ON.get_or_init(|| {
        matches!(std::env::var("RTC_ALLOC_INFO_FORMAT_EXACT").ok().as_deref(), Some("1"))
    })
}

pub fn for_desc(desc: &ResourceDesc) -> Option<AllocInfo> {
    let bytes = if desc.dimension == DIMENSION_BUFFER {
        desc.width
    } else {
        let (element, block_w, block_h) = texel_block_ex(desc.format, extended_enabled())?;
        let (depth, slices) = if desc.dimension == 4 {
            (u64::from(desc.depth_or_array_size), 1u64)
        } else {
            (1u64, u64::from(desc.depth_or_array_size.max(1)))
        };
        let height = u64::from(desc.height.max(1));
        let mut chain = 0u64;
        let (mut w, mut h) = (desc.width.max(1), height);
        let mut d = depth;
        for _ in 0..desc.mips().min(32) {
            let bw = w.div_ceil(block_w);
            let bh = h.div_ceil(block_h);
            chain = chain.checked_add(bw.checked_mul(bh)?.checked_mul(d)?.checked_mul(element)?)?;

            if w == 1 && h == 1 && d == 1 {
                break;
            }
            w = (w >> 1).max(1);
            h = (h >> 1).max(1);
            d = (d >> 1).max(1);
        }
        chain
            .checked_mul(slices)?
            .checked_mul(u64::from(desc.sample_count.max(1)))?
    };
    if bytes == 0 {
        return None;
    }
    let minimum = if desc.sample_count > 1 { MIB_4 } else { KIB_64 };
    let alignment = desc.alignment.max(minimum);
    if !alignment.is_power_of_two() {
        return None;
    }

    Some(AllocInfo { size: round_up(bytes, alignment)?, alignment })
}

pub fn place_descs(descs: &[ResourceDesc], out: &mut [Placement]) -> Option<AllocInfo> {
    if out.len() < descs.len() {
        return None;
    }
    let mut total = 0u64;
    let mut alignment = 1u64;
    for (i, desc) in descs.iter().enumerate() {
        let one = for_desc(desc)?;
        let offset = round_up(total, one.alignment)?;
        out[i] = Placement { offset, alignment: one.alignment, size: one.size };
        total = offset.checked_add(one.size)?;
        alignment = alignment.max(one.alignment);
    }
    let size = round_up(total, KIB_64)?;
    if size == 0 { None } else { Some(AllocInfo { size, alignment }) }
}

pub fn for_descs(descs: &[ResourceDesc]) -> AllocInfo {
    let mut places = [Placement::default(); MAX_DESCS];
    if descs.len() > MAX_DESCS {
        return FAILED;
    }
    match place_descs(descs, &mut places[..descs.len()]) {
        Some(answer) => answer,
        None => FAILED,
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    fn desc(dimension: u32, width: u64, height: u32, format: u32, mips: u16, samples: u32) -> ResourceDesc {
        ResourceDesc {
            dimension,
            alignment: 0,
            width,
            height,
            depth_or_array_size: 1,
            mip_levels: mips,
            format,
            sample_count: samples,
            sample_quality: 0,
            layout: 0,
            flags: 0,
        }
    }

    #[test]
    fn layout_matches_the_header() {
        assert_eq!(core::mem::size_of::<ResourceDesc>(), 56);
        assert_eq!(core::mem::offset_of!(ResourceDesc, alignment), 8);
        assert_eq!(core::mem::offset_of!(ResourceDesc, width), 16);
        assert_eq!(core::mem::offset_of!(ResourceDesc, flags), 48);
    }

    #[test]
    fn a_buffer_rounds_up_to_64_kib() {

        let one = for_desc(&desc(1, 174_483_456, 1, 0, 0, 1)).unwrap();
        assert_eq!(one.size, 174_522_368);
        assert_eq!(one.size % KIB_64, 0);
        assert_eq!(one.alignment, KIB_64);
    }

    #[test]
    fn a_small_buffer_still_gets_a_full_block() {
        let one = for_desc(&desc(1, 256, 1, 0, 0, 1)).unwrap();
        assert_eq!(one.size, KIB_64);
        assert_eq!(one.alignment, KIB_64);
    }

    #[test]
    fn a_2160p_rgba_texture_counts_its_pixels() {
        let one = for_desc(&desc(3, 3840, 2160, 28, 1, 1)).unwrap();
        let pixels = 3840 * 2160 * 4;
        assert!(one.size >= pixels && one.size - pixels < KIB_64);
        assert_eq!(one.size % KIB_64, 0);
        assert_eq!(one.alignment, KIB_64);
    }

    #[test]
    fn a_mip_chain_adds_its_levels() {
        let one = for_desc(&desc(3, 1024, 1024, 28, 11, 1)).unwrap();

        let base = 1024 * 1024 * 4;
        assert!(one.size >= base + base / 3);
        assert!(one.size < base + base / 3 + KIB_64 + 1);
    }

    #[test]
    fn a_multisampled_texture_aligns_to_4_mib() {
        let one = for_desc(&desc(3, 1920, 1080, 28, 1, 4)).unwrap();
        assert_eq!(one.alignment, MIB_4);
        assert!(one.size >= 1920 * 1080 * 4 * 4);
    }

    #[test]
    fn a_tiny_multisampled_texture_takes_a_whole_4_mib() {

        let one = for_desc(&desc(3, 1, 1, 28, 1, 4)).unwrap();
        assert_eq!(one, AllocInfo { size: MIB_4, alignment: MIB_4 });
    }

    #[test]
    fn texture_formats_match_the_header() {

        assert_eq!(texel_block(4), Some((16, 1, 1)));
        assert_eq!(texel_block(7), Some((12, 1, 1)));
        assert_eq!(texel_block(16), Some((8, 1, 1)));
        assert_eq!(texel_block(34), Some((4, 1, 1)));
        assert_eq!(texel_block(54), Some((2, 1, 1)));
        assert_eq!(texel_block(60), Some((1, 1, 1)));
        assert_eq!(texel_block(87), Some((4, 1, 1)));
        assert_eq!(texel_block(115), Some((2, 1, 1)));

        assert_eq!(texel_block(66), None);
        assert_eq!(texel_block(103), None);
    }

    #[test]
    fn block_compressed_formats_match_the_header() {
        assert_eq!(texel_block(71), Some((8, 4, 4)));
        assert_eq!(texel_block(74), Some((16, 4, 4)));
        assert_eq!(texel_block(77), Some((16, 4, 4)));
        assert_eq!(texel_block(80), Some((8, 4, 4)));
        assert_eq!(texel_block(83), Some((16, 4, 4)));
        assert_eq!(texel_block(95), Some((16, 4, 4)));
        assert_eq!(texel_block(98), Some((16, 4, 4)));
    }

    #[test]
    fn a_bc_texture_counts_bytes_per_block() {

        assert_eq!(for_desc(&desc(3, 1024, 1024, 71, 1, 1)).unwrap().size, 512 * 1024);

        assert_eq!(for_desc(&desc(3, 1024, 1024, 98, 1, 1)).unwrap().size, 1024 * 1024);
    }

    #[test]
    fn a_1024_texture_uses_its_texel_size() {
        assert_eq!(for_desc(&desc(3, 1024, 1024, 34, 1, 1)).unwrap().size, 4 * 1024 * 1024);
        assert_eq!(for_desc(&desc(3, 1024, 1024, 61, 1, 1)).unwrap().size, 1024 * 1024);
    }

    #[test]
    fn a_full_mip_chain_stops_at_one_pixel() {

        let one = for_desc(&desc(3, 8, 8, 71, 0, 1)).unwrap();
        assert_eq!(one.size, KIB_64);
    }

    #[test]
    fn an_unknown_format_is_a_documented_failure_not_a_guess() {
        assert!(for_desc(&desc(3, 64, 64, 9999, 1, 1)).is_none());
        assert_eq!(for_descs(&[desc(3, 64, 64, 9999, 1, 1)]), FAILED);
        assert_eq!(FAILED.size, u64::MAX);
    }

    #[test]
    fn gdkx_extended_formats_are_factual_and_opt_in() {
        assert_eq!(texel_block(118), None, "base table stays unchanged for A/B");
        for f in [116, 117, 118, 119, 120, 189, 191] {
            assert_eq!(texel_block_ex(f, true), Some((4, 1, 1)));
        }
        assert_eq!(texel_block_ex(113, true), Some((1, 1, 1)));
        assert_eq!(texel_block_ex(114, true), Some((2, 1, 1)));
        assert_eq!(texel_block_ex(190, true), Some((2, 1, 1)));
        assert_eq!(texel_block_ex(9999, true), None);
    }

    #[test]
    fn an_empty_description_fails() {
        assert!(for_desc(&desc(1, 0, 1, 0, 0, 1)).is_none());
    }

    #[test]
    fn several_descriptions_stack_at_the_larger_alignment() {
        let a = desc(3, 3840, 2160, 28, 1, 1);
        let b = desc(3, 1920, 1080, 28, 1, 4);
        let total = for_descs(&[a, b]);
        let first = for_desc(&a).unwrap().size;
        assert_eq!(total.alignment, MIB_4);
        assert!(total.size >= round_up(first, MIB_4).unwrap() + for_desc(&b).unwrap().size);
    }

    #[test]
    fn the_failure_sentinel_has_a_nonzero_high_word() {

        assert_ne!((FAILED.size >> 32) as u32, 0);
    }

    #[test]
    fn desc1_layout_matches_the_gdkx_header() {

        assert_eq!(core::mem::size_of::<ResourceDesc1>(), 64);
        assert_eq!(core::mem::offset_of!(ResourceDesc1, flags), 48);
        assert_eq!(core::mem::offset_of!(ResourceDesc1, sampler_feedback_mip_region), 52);
        let mut bytes = [0u8; 64];
        bytes[0..4].copy_from_slice(&3u32.to_le_bytes());
        bytes[16..24].copy_from_slice(&3840u64.to_le_bytes());
        bytes[24..28].copy_from_slice(&2160u32.to_le_bytes());
        bytes[32..36].copy_from_slice(&28u32.to_le_bytes());
        bytes[52..56].copy_from_slice(&7u32.to_le_bytes());
        let d = ResourceDesc1::from_bytes(&bytes);
        assert_eq!(d.base().dimension, 3);
        assert_eq!(d.base().width, 3840);
        assert_eq!(d.base().height, 2160);
        assert_eq!(d.base().format, 28);
        assert_eq!(d.sampler_feedback_mip_region[0], 7);
    }

    #[test]
    fn a_single_description_starts_at_zero() {
        let mut places = [Placement::default(); 1];
        let total = place_descs(&[desc(1, 4096, 1, 0, 0, 1)], &mut places).unwrap();
        assert_eq!(places[0], Placement { offset: 0, alignment: KIB_64, size: KIB_64 });
        assert_eq!(total, AllocInfo { size: KIB_64, alignment: KIB_64 });
    }

    #[test]
    fn each_placement_lands_on_its_own_alignment() {
        let a = desc(3, 3840, 2160, 28, 1, 1);
        let b = desc(3, 1920, 1080, 28, 1, 4);
        let mut places = [Placement::default(); 2];
        let total = place_descs(&[a, b], &mut places).unwrap();
        assert_eq!(places[0].offset, 0);
        assert_eq!(places[0].size % KIB_64, 0);
        assert_eq!(places[1].offset % MIB_4, 0);
        assert!(places[1].offset >= places[0].size);
        assert_eq!(total.size, places[1].offset + places[1].size);
        assert_eq!(total.alignment, MIB_4);
    }

    #[test]
    fn a_short_placement_slice_is_refused() {
        let mut places = [Placement::default(); 1];
        assert!(place_descs(&[desc(1, 64, 1, 0, 0, 1); 2], &mut places).is_none());
    }

    #[test]
    fn more_descriptions_than_the_slot_answers_are_refused() {
        let one = desc(1, 64, 1, 0, 0, 1);
        assert_eq!(for_descs(&[one; MAX_DESCS + 1]), FAILED);
    }
}
