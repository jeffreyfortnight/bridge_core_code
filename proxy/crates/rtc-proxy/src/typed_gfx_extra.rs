
// `xg_xs.dll` — XGTextureAddressComputer.
// P-0044 pinned the consumer contract: slot 0x50 is GetResourceTiling.
// P-0045 adds an opt-in 14-slot table; the legacy 9-slot table remains the default
// so A/B can reproduce the original wall.

#[cfg(windows)]
use core::ffi::c_void;
use crate::typed_common::*;
use std::sync::atomic::{AtomicU32, Ordering::SeqCst};

const SLOT_QI: usize = 0;
const SLOT_RELEASE: usize = 1;
const SLOT_COPY: usize = 8;

// GDKX xg_xs.h, vendored in gdkx/. The console interface has no QueryInterface:
// 0=AddRef, 1=Release, ... 8=CopyIntoSubresource, 9=CopyFromSubresource,
// 10=GetResourceTiling, 11=GetTextureViewDescriptor, 12=IsTiledResource,
// 13=GetSwizzlePatternInfo.
const XG_SLOT_ADD_REF: usize = 0;
const XG_SLOT_RELEASE: usize = 1;
const XG_SLOT_COPY_INTO: usize = 8;
const XG_SLOT_COPY_FROM: usize = 9;
const XG_SLOT_GET_RESOURCE_TILING: usize = 10;
const XG_SLOT_IS_TILED: usize = 12;
const XG_EXPECTED_VTBL_SLOTS: usize = 14;

const COPY_CAP: usize = 64 << 20;
const XG_TILE_64K: usize = 64 << 10;
const XG_RESOURCE_MISC_TILED: u32 = 0x0800_0000;

#[derive(Clone, Copy, Debug, PartialEq, Eq)]
enum Mode {
    Legacy,
    Tiling,
    Full,
}

fn mode() -> Mode {
    match std::env::var("RTC_XG_COMPUTER").as_deref() {
        Ok("tiling") => Mode::Tiling,
        Ok("full") => Mode::Full,
        _ => Mode::Legacy,
    }
}

fn full_enabled() -> bool {
    matches!(mode(), Mode::Full)
}

#[repr(C)]
#[derive(Clone, Copy, Debug)]
struct ResourceDesc {
    dimension: u32,
    _pad0: u32,
    alignment: u64,
    width: u64,
    height: u32,
    depth_or_array: u16,
    mip_levels: u16,
    format: u32,
    sample_count: u32,
    sample_quality: u32,
    layout: u32,
    misc_flags: u32,
}
const _: () = assert!(core::mem::size_of::<ResourceDesc>() == 0x38);
const _: () = assert!(core::mem::offset_of!(ResourceDesc, dimension) == 0x00);
const _: () = assert!(core::mem::offset_of!(ResourceDesc, alignment) == 0x08);
const _: () = assert!(core::mem::offset_of!(ResourceDesc, width) == 0x10);
const _: () = assert!(core::mem::offset_of!(ResourceDesc, height) == 0x18);
const _: () = assert!(core::mem::offset_of!(ResourceDesc, depth_or_array) == 0x1c);
const _: () = assert!(core::mem::offset_of!(ResourceDesc, mip_levels) == 0x1e);
const _: () = assert!(core::mem::offset_of!(ResourceDesc, format) == 0x20);
const _: () = assert!(core::mem::offset_of!(ResourceDesc, sample_count) == 0x24);
const _: () = assert!(core::mem::offset_of!(ResourceDesc, sample_quality) == 0x28);
const _: () = assert!(core::mem::offset_of!(ResourceDesc, layout) == 0x2c);
const _: () = assert!(core::mem::offset_of!(ResourceDesc, misc_flags) == 0x30);

impl ResourceDesc {
    fn read(p: *const c_void) -> Option<Self> {
        if p.is_null() || readable_len(p as usize, core::mem::size_of::<Self>()) < core::mem::size_of::<Self>() {
            return None;
        }
        Some(unsafe { core::ptr::read_unaligned(p as *const Self) })
    }
    fn text(&self) -> String {
        format!(
            "dim={} w={} h={} d={} mips={} fmt={} sample={}/{} layout={:#x} misc={:#x}",
            self.dimension,
            self.width,
            self.height,
            self.depth_or_array,
            self.mip_levels,
            self.format,
            self.sample_count,
            self.sample_quality,
            self.layout,
            self.misc_flags
        )
    }
}

// `xg_xs.h` XG_RESOURCE_LAYOUT / XG_PLANE_LAYOUT / XG_MIPLEVEL_LAYOUT.
// Only fields we can derive from XG_TEXTURE*_DESC are filled; the rest is zeroed.
#[repr(C)]
#[derive(Clone, Copy, Default)]
struct MipLayout {
    size_bytes: u64,
    offset_bytes: u64,
    slice_2d_size_bytes: u64,
    pitch_pixels: u32,
    pitch_bytes: u32,
    alignment_bytes: u32,
    padded_width_elements: u32,
    padded_height_elements: u32,
    padded_depth_or_array_size: u32,
    width_elements: u32,
    height_elements: u32,
    width_pixels: u32,
    height_pixels: u32,
    depth_or_array_size: u32,
    sample_count: u32,
    swizzle_mode: u32,
    _pad0: u32,
    bank_rotation_address_bit_mask: u64,
    bank_rotation_bytes_per_slice: u64,
    slice_depth_elements: u32,
    is_mip_tail: u32,
    mip_tail_offset: u32,
    _pad1: u32,
}
const _: () = assert!(core::mem::size_of::<MipLayout>() == 0x70);

#[repr(C)]
#[derive(Clone, Copy, Default)]
struct PlaneLayout {
    usage: u32,
    _pad0: u32,
    size_bytes: u64,
    slice_size_bytes: u64,
    base_offset_bytes: u64,
    base_alignment_bytes: u64,
    bytes_per_element: u32,
    standard_mip_count: u32,
    mip_tail_mip_count: u32,
    _pad1: u32,
    mip_layout: [MipLayout; 15],
}
const _: () = assert!(core::mem::size_of::<PlaneLayout>() == 0x6c8);
const _: () = assert!(core::mem::offset_of!(PlaneLayout, size_bytes) == 0x08);
const _: () = assert!(core::mem::offset_of!(PlaneLayout, bytes_per_element) == 0x28);
const _: () = assert!(core::mem::offset_of!(PlaneLayout, mip_layout) == 0x38);

#[repr(C)]
#[derive(Clone, Copy, Default)]
struct ResourceLayout {
    size_bytes: u64,
    base_alignment_bytes: u64,
    mip_levels: u32,
    planes: u32,
    plane: [PlaneLayout; 4],
    dimension: u32,
    _pad0: u32,
}
const _: () = assert!(core::mem::size_of::<ResourceLayout>() == 0x1b40);
const _: () = assert!(core::mem::offset_of!(ResourceLayout, mip_levels) == 0x10);
const _: () = assert!(core::mem::offset_of!(ResourceLayout, plane) == 0x18);

#[repr(C)]
#[derive(Clone, Copy, Default, Debug, PartialEq, Eq)]
struct PackedMips {
    standard: u8,
    packed: u8,
    _pad: [u8; 2],
    tiles: u32,
    start: u32,
}
const _: () = assert!(core::mem::size_of::<PackedMips>() == 0x0c);
const _: () = assert!(core::mem::offset_of!(PackedMips, standard) == 0x00);
const _: () = assert!(core::mem::offset_of!(PackedMips, packed) == 0x01);
const _: () = assert!(core::mem::offset_of!(PackedMips, tiles) == 0x04);
const _: () = assert!(core::mem::offset_of!(PackedMips, start) == 0x08);

#[repr(C)]
#[derive(Clone, Copy, Default, Debug, PartialEq, Eq)]
struct TileShape {
    width: u32,
    height: u32,
    depth: u32,
}
const _: () = assert!(core::mem::size_of::<TileShape>() == 0x0c);

#[repr(C)]
#[derive(Clone, Copy, Default, Debug, PartialEq, Eq)]
struct SubTiling {
    width: u32,
    height: u16,
    depth: u16,
    start: u32,
}
const _: () = assert!(core::mem::size_of::<SubTiling>() == 0x0c);
const _: () = assert!(core::mem::offset_of!(SubTiling, width) == 0x00);
const _: () = assert!(core::mem::offset_of!(SubTiling, height) == 0x04);
const _: () = assert!(core::mem::offset_of!(SubTiling, depth) == 0x06);
const _: () = assert!(core::mem::offset_of!(SubTiling, start) == 0x08);

const MAX_SUBTILINGS: usize = 16;

#[derive(Clone, Copy)]
struct TilingPlan {
    tiles: u32,
    packed: PackedMips,
    shape: TileShape,
    entries: [SubTiling; MAX_SUBTILINGS],
    count: u32,
    grade: &'static str,
    standard: u32,
    packed_mips: u32,
}

fn ceil_div(a: usize, b: usize) -> usize {
    if b == 0 {
        0
    } else {
        a / b + usize::from(a % b != 0)
    }
}

/// (bytes per compressed block, block width, block height). The BC numbers are
/// from GDKX `XG_FORMAT_*`; uncompressed formats are treated as one texel.
fn format_info(format: u32) -> (usize, usize, usize, &'static str) {
    match format {
        70..=72 | 79..=81 => (8, 4, 4, "DERIVED"),
        73..=78 | 82..=84 | 94..=99 => (16, 4, 4, "DERIVED"),
        27..=32 | 85..=93 => (4, 1, 1, "DERIVED"),
        _ => (4, 1, 1, "HYPOTHESIS"),
    }
}

fn exact_enabled() -> bool {
    matches!(std::env::var("RTC_XG_TILING_EXACT").as_deref(), Ok("1"))
}

/// Factual DXGI bytes per element/block and texels per element side. Values are data,
/// not a copy of any emulator code. Unknown formats return None so the caller fails
/// honestly instead of inventing a 4-byte plan.
fn format_info_exact(format: u32) -> Option<(usize, usize, usize, &'static str)> {
    Some(match format {
        1..=4 => (16, 1, 1, "DERIVED"),
        9..=18 => (8, 1, 1, "DERIVED"),
        19..=22 | 44..=47 => (4, 1, 1, "DERIVED"),
        23..=43 | 67 | 87..=93 | 116 | 117 => (4, 1, 1, "DERIVED"),
        48..=59 | 85 | 86 | 115 => (2, 1, 1, "DERIVED"),
        60..=65 => (1, 1, 1, "DERIVED"),
        70..=72 | 79..=81 => (8, 4, 4, "DERIVED"),
        73..=78 | 82..=84 | 94..=99 => (16, 4, 4, "DERIVED"),
        _ => return None,
    })
}

/// AMD addrlib thin-block aspect, clean-room from the documented rule:
/// elements_log2 = block_log2 - element_log2 - samples_log2; the wide axis
/// gets the extra bit when the sample count is even or the block is odd.
fn thin_block(block_log2: u32, element_bytes: usize, samples: u32) -> [usize; 3] {
    if block_log2 == 0 {
        return [1, 1, 1];
    }
    let el = (element_bytes as u32).trailing_zeros();
    let sl = samples.max(1).trailing_zeros();
    let elements_log2 = block_log2.saturating_sub(el).saturating_sub(sl);
    let wide = (sl & 1 == 0) || (block_log2 & 1 != 0);
    let w = (elements_log2 + u32::from(wide)) / 2;
    [1usize << w, 1usize << (elements_log2 - w), 1]
}

fn swizzle_tile_bytes(layout: u32) -> Option<usize> {
    let sw = layout & 0x1f;
    match sw {
        0 => Some(1),
        1 | 2 => Some(256),
        5 | 6 | 21..=23 => Some(4 << 10),
        9 | 10 | 17 | 18 | 24..=27 => Some(XG_TILE_64K),
        _ => None,
    }
}

fn tiling_plan_inner(d: &ResourceDesc, exact: bool, full: bool) -> Option<TilingPlan> {
    let (bytes_per_block, block_w, block_h, grade) = if exact {
        format_info_exact(d.format)?
    } else {
        format_info(d.format)
    };
    let tile_bytes = swizzle_tile_bytes(d.layout)?;
    let tile_blocks = (tile_bytes / bytes_per_block).max(1);
    let (tile_blocks_w, tile_blocks_h) = if exact {
        let b = thin_block(tile_bytes.trailing_zeros(), bytes_per_block, d.sample_count);
        (b[0].max(1), b[1].max(1))
    } else {
        // Legacy guess: 128 blocks wide. Kept only for the -NoXgExact A/B path.
        let w = tile_blocks.min(128).max(1);
        (w, ceil_div(tile_blocks, w).max(1))
    };

    let width_blocks = ceil_div(d.width as usize, block_w).max(1);
    let height_blocks = ceil_div(d.height as usize, block_h).max(1);
    let mut mips = d.mip_levels as usize;
    if mips == 0 {
        let mut n = 0usize;
        let (mut w, mut h) = (width_blocks, height_blocks);
        while n < MAX_SUBTILINGS && (w > 1 || h > 1 || n == 0) {
            n += 1;
            w = (w / 2).max(1);
            h = (h / 2).max(1);
        }
        mips = n;
    }
    mips = mips.min(MAX_SUBTILINGS);

    // P-0051: xg_xs.h splits NumStandardMips / NumPackedMips. A mip enters the
    // packed tail when it is smaller than one standard tile in either axis.
    let mut standard = mips;
    if full && mips > 1 {
        standard = 0;
        let (mut sw, mut sh) = (width_blocks, height_blocks);
        for _ in 0..mips {
            if sw < tile_blocks_w || sh < tile_blocks_h {
                break;
            }
            standard += 1;
            sw = (sw / 2).max(1);
            sh = (sh / 2).max(1);
        }
        standard = standard.max(1);
    }
    let packed_mips = mips.saturating_sub(standard);

    let mut entries = [SubTiling::default(); MAX_SUBTILINGS];
    let mut total = 0usize;
    let mut standard_tiles = 0usize;
    let mut tail_tiles = 0usize;
    let (mut w, mut h) = (width_blocks, height_blocks);
    for i in 0..mips {
        let tw = ceil_div(w, tile_blocks_w);
        let th = ceil_div(h, tile_blocks_h);
        entries[i] = SubTiling {
            width: tw as u32,
            height: th as u16,
            depth: 1,
            start: total as u32,
        };
        let n = tw.saturating_mul(th);
        total = total.saturating_add(n);
        if i < standard {
            standard_tiles = standard_tiles.saturating_add(n);
        } else {
            tail_tiles = tail_tiles.saturating_add(n);
        }
        w = (w / 2).max(1);
        h = (h / 2).max(1);
    }

    Some(TilingPlan {
        tiles: total as u32,
        packed: PackedMips {
            standard: standard as u8,
            packed: packed_mips as u8,
            _pad: [0; 2],
            tiles: tail_tiles as u32,
            start: standard_tiles as u32,
        },
        shape: TileShape {
            width: (tile_blocks_w * block_w) as u32,
            height: (tile_blocks_h * block_h) as u32,
            depth: 1,
        },
        entries,
        count: if full { standard } else { mips } as u32,
        grade,
        standard: standard as u32,
        packed_mips: packed_mips as u32,
    })
}

fn tiling_plan(d: &ResourceDesc) -> Option<TilingPlan> {
    let full = full_enabled();
    tiling_plan_inner(d, exact_enabled() || full, full)
}

#[repr(C)]
pub struct Computer {
    vtbl: *const SlotPtr,
    refs: AtomicU32,
    desc: ResourceDesc,
}

// P-0044 baseline object was exactly one pointer. Keep that layout in legacy mode
// so -NoXgComputer reproduces the original sentinel read at vtbl+0x50, not a
// different out-of-bounds neighbour created by our larger object.
#[repr(C)]
struct LegacyComputer {
    vtbl: *const SlotPtr,
}

extern "system" fn notimpl<const N: usize>(_this: *mut c_void) -> u64 {
    trace(&format!("XG computer slot {N} -> E_NOTIMPL (honest; no invented value)"));
    E_NOTIMPL as u32 as u64
}

/// `xg_xs.h` declares slots 3..6 as UINT64, not HRESULT. An E_NOTIMPL there would
/// be read as a ~2.1 GiB byte count, so an unimplemented UINT64 slot returns 0.
extern "system" fn notimpl_u64<const N: usize>(_this: *mut c_void) -> u64 {
    trace(&format!("XG computer slot {N} -> 0 (UINT64 not implemented; no HRESULT poison)"));
    0
}

/// Fill only the fields derivable from our descriptor; every other byte is zero.
fn full_layout(d: &ResourceDesc) -> Option<ResourceLayout> {
    // Full mode is exact + packed-split by construction, independent of env order.
    let plan = tiling_plan_inner(d, true, true)?;
    let (bytes_per_block, block_w, block_h, _) = format_info_exact(d.format)?;
    let tile_bytes = swizzle_tile_bytes(d.layout)?;
    let size = (plan.tiles as u64).saturating_mul(tile_bytes as u64);
    let align = if d.alignment == 0 { XG_TILE_64K as u64 } else { d.alignment };
    let mut mip = MipLayout::default();
    mip.size_bytes = size;
    mip.offset_bytes = 0;
    mip.slice_2d_size_bytes = size;
    mip.alignment_bytes = align as u32;
    mip.padded_width_elements = ceil_div(d.width as usize, block_w) as u32;
    mip.padded_height_elements = ceil_div(d.height as usize, block_h) as u32;
    mip.width_elements = mip.padded_width_elements;
    mip.height_elements = mip.padded_height_elements;
    mip.width_pixels = d.width as u32;
    mip.height_pixels = d.height;
    mip.depth_or_array_size = d.depth_or_array as u32;
    mip.sample_count = d.sample_count.max(1);
    mip.swizzle_mode = d.layout & 0x1f;

    let mut plane = PlaneLayout::default();
    plane.size_bytes = size;
    plane.slice_size_bytes = size;
    plane.base_offset_bytes = 0;
    plane.base_alignment_bytes = align;
    plane.bytes_per_element = bytes_per_block as u32;
    plane.standard_mip_count = plan.standard;
    plane.mip_tail_mip_count = plan.packed_mips;
    plane.mip_layout[0] = mip;

    let mut out = ResourceLayout::default();
    out.size_bytes = size;
    out.base_alignment_bytes = align;
    out.mip_levels = d.mip_levels as u32;
    out.planes = 1;
    out.plane[0] = plane;
    out.dimension = d.dimension;
    Some(out)
}

extern "system" fn get_resource_layout(this: *mut c_void, out: *mut ResourceLayout) -> u64 {
    if this.is_null() {
        return E_INVALIDARG as u32 as u64;
    }
    let d = unsafe { (*this.cast::<Computer>()).desc };
    let Some(layout) = full_layout(&d) else {
        trace(&format!("XG computer GetResourceLayout {} -> E_NOTIMPL (no exact plan)", d.text()));
        return E_NOTIMPL as u32 as u64;
    };
    let need = core::mem::size_of::<ResourceLayout>();
    if out.is_null() || writable_len(out as usize, need) < need {
        trace("XG computer GetResourceLayout -> E_INVALIDARG (out unwritable)");
        return E_INVALIDARG as u32 as u64;
    }
    unsafe { core::ptr::write(out, layout) };
    trace(&format!(
        "XG computer GetResourceLayout {} size={:#x} align={:#x} standard={} tail={}",
        d.text(), layout.size_bytes, layout.base_alignment_bytes,
        layout.plane[0].standard_mip_count, layout.plane[0].mip_tail_mip_count
    ));
    0
}

extern "system" fn add_ref(this: *mut Computer) -> u32 {
    if this.is_null() {
        return 0;
    }
    unsafe { (*this).refs.fetch_add(1, SeqCst) + 1 }
}

extern "system" fn release(this: *mut Computer) -> u32 {
    if this.is_null() {
        return 0;
    }
    let inst = this;
    let prev = unsafe { (*inst).refs.fetch_sub(1, SeqCst) };
    if prev == 0 {
        unsafe { (*inst).refs.store(0, SeqCst) };
        return 0;
    }
    let left = prev - 1;
    if left == 0 {
        unsafe { drop(Box::from_raw(inst)) };
    }
    left
}

// The legacy path never freed the object (P-0044 baseline). Kept for A/B.
extern "system" fn legacy_release(_this: *mut c_void) -> u32 {
    0
}

extern "system" fn qi(_this: *mut c_void, iid: *const u8, out: *mut *mut c_void) -> u64 {
    let bytes = read_bytes_guarded(iid as usize, 16);
    trace(&format!(
        "XG computer QueryInterface iid={} out={out:p} -> E_NOINTERFACE (console interface has no QI)",
        hex(&bytes)
    ));
    if !out.is_null() && writable_len(out as usize, 8) >= 8 {
        unsafe { core::ptr::write(out, core::ptr::null_mut()) };
    }
    E_NOINTERFACE_HRESULT as u32 as u64
}

const E_NOINTERFACE_HRESULT: i32 = 0x8000_4002u32 as i32;

fn copy_plan(total: usize, row: usize) -> (usize, usize, usize) {
    if row == 0 || total < row {
        return (total, 0, 0);
    }
    let rows = total / row;
    (rows * row, rows, total - rows * row)
}

extern "system" fn copy_linear(
    _this: *mut c_void,
    dst: *mut u8,
    x: u64,
    y: u64,
    src: *const u8,
    row_bytes: u32,
    total_bytes: u32,
) -> u64 {
    let total = (total_bytes as usize).min(COPY_CAP);
    let (want, _, tail) = copy_plan(total, row_bytes as usize);
    let readable = readable_len(src as usize, want);
    let writable = if dst.is_null() { 0 } else { writable_len(dst as usize, want) };
    let n = want.min(readable).min(writable);
    trace(&format!(
        "XG computer copy dst={dst:p} x={x} y={y} src={src:p} row=0x{row_bytes:x} total=0x{total_bytes:x} \
         plan=0x{want:x} tail=0x{tail:x} readable=0x{readable:x} writable=0x{writable:x} copied=0x{n:x}"
    ));
    if dst.is_null() {
        trace("XG computer copy dst=null -> E_POINTER (nothing written)");
        return E_POINTER as u32 as u64;
    }
    if want == 0 {
        return 0;
    }
    if readable < want || writable < want {
        trace(&format!(
            "XG computer copy refused: want=0x{want:x} readable=0x{readable:x} writable=0x{writable:x}; nothing written"
        ));
        return E_INVALIDARG as u32 as u64;
    }
    if y != 0 {
        trace(&format!(
            "XG computer copy surface index y={y}: src is treated as that surface's base (HYPOTHESIS)"
        ));
    }
    let row = row_bytes as usize;
    let rows = if row == 0 { 0 } else { want / row };
    if rows > 1 {
        for i in 0..rows {
            unsafe { core::ptr::copy_nonoverlapping(src.add(i * row), dst.add(i * row), row) };
        }
    } else {
        unsafe { core::ptr::copy_nonoverlapping(src, dst, want) };
    }
    0
}

unsafe fn zero_outputs(
    tiles: *mut u32,
    packed: *mut PackedMips,
    shape: *mut TileShape,
    count: *mut u32,
    out: *mut SubTiling,
    cap: usize,
) {
    if !tiles.is_null() && writable_len(tiles as usize, 4) >= 4 {
        core::ptr::write(tiles, 0);
    }
    if !packed.is_null() && writable_len(packed as usize, 0x0c) >= 0x0c {
        core::ptr::write(packed, PackedMips::default());
    }
    if !shape.is_null() && writable_len(shape as usize, 0x0c) >= 0x0c {
        core::ptr::write(shape, TileShape::default());
    }
    if !count.is_null() && writable_len(count as usize, 4) >= 4 {
        core::ptr::write(count, 0);
    }
    if !out.is_null() && cap > 0 && writable_len(out as usize, cap * 0x0c) >= cap * 0x0c {
        core::ptr::write_bytes(out as *mut u8, 0, cap * 0x0c);
    }
}

/// `GetResourceTiling` — GDKX xg_xs.h slot 10. All six arguments are written
/// before S_OK; an unwritable out-parameter is an honest E_INVALIDARG.
extern "system" fn get_resource_tiling(
    this: *mut Computer,
    tiles: *mut u32,
    packed: *mut PackedMips,
    shape: *mut TileShape,
    count: *mut u32,
    first: u32,
    out: *mut SubTiling,
) -> u64 {
    if this.is_null() {
        return E_INVALIDARG as u32 as u64;
    }
    let d = unsafe { (*this).desc };
    let cap = if count.is_null() || readable_len(count as usize, 4) < 4 {
        0
    } else {
        (unsafe { *count }) as usize
    };
    unsafe { zero_outputs(tiles, packed, shape, count, out, cap.min(MAX_SUBTILINGS)) };

    let Some(plan) = tiling_plan(&d) else {
        trace(&format!(
            "XG computer tiling {} layout={:#x} -> E_NOTIMPL (unsupported swizzle, outputs zeroed)",
            d.text(),
            d.layout
        ));
        return E_NOTIMPL as u32 as u64;
    };
    let bad = tiles.is_null()
        || writable_len(tiles as usize, 4) < 4
        || packed.is_null()
        || writable_len(packed as usize, 0x0c) < 0x0c
        || shape.is_null()
        || writable_len(shape as usize, 0x0c) < 0x0c
        || count.is_null()
        || writable_len(count as usize, 4) < 4
        || out.is_null()
        || cap == 0;
    if bad {
        trace(&format!(
            "XG computer tiling -> E_INVALIDARG (unwritable out; cap={cap}); outputs zeroed where writable"
        ));
        return E_INVALIDARG as u32 as u64;
    }
    let start = first as usize;
    if start >= plan.entries.len() || plan.count == 0 || start >= plan.count as usize {
        trace(&format!(
            "XG computer tiling first={first} >= count={} -> E_INVALIDARG; outputs zeroed",
            plan.count
        ));
        return E_INVALIDARG as u32 as u64;
    }
    let n = cap.min(plan.count as usize - start).min(MAX_SUBTILINGS);
    unsafe {
        core::ptr::write(tiles, plan.tiles);
        core::ptr::write(packed, plan.packed);
        core::ptr::write(shape, plan.shape);
        core::ptr::write(count, n as u32);
        core::ptr::copy_nonoverlapping(plan.entries.as_ptr().add(start), out, n);
    }
    trace(&format!(
        "XG computer tiling {} sw={:#x} shape={}x{}x{} tiles={} standard={} packed={} first={first} count={n} grade={}",
        d.text(),
        d.layout & 0x1f,
        plan.shape.width,
        plan.shape.height,
        plan.shape.depth,
        plan.tiles,
        plan.packed.standard,
        plan.packed.packed,
        plan.grade
    ));
    if crate::hash_trace::enabled() {
        let rows: Vec<(u32, u16, u16, u32)> = plan.entries[..n]
            .iter()
            .map(|e| (e.width, e.height, e.depth, e.start))
            .collect();
        crate::hash_trace::note_tiling(
            "out",
            plan.tiles,
            [plan.shape.width, plan.shape.height, plan.shape.depth],
            n as u32,
            first,
            &rows,
        );
    }
    S_OK as u32 as u64
}

extern "system" fn is_tiled(this: *mut Computer) -> u8 {
    if this.is_null() {
        return 0;
    }
    let tiled = unsafe { (*this).desc.misc_flags & XG_RESOURCE_MISC_TILED != 0 };
    trace(&format!("XG computer IsTiledResource -> {}", if tiled { 1 } else { 0 }));
    tiled as u8
}

// P-0050: table trampolines. They only forward calls unless RTC_DIAG_XG_TRACE=1;
// the image is never patched and the 14-slot vtable shape is unchanged.
extern "system" fn d_add_ref(this: *mut c_void) -> u64 {
    let r = add_ref(this.cast::<Computer>()) as u64;
    crate::xg_trace::log_call::<0>(this, 0, 0, r);
    r
}
extern "system" fn d_release(this: *mut c_void) -> u64 {
    let r = release(this.cast::<Computer>()) as u64;
    crate::xg_trace::log_call::<1>(this, 0, 0, r);
    r
}
extern "system" fn d_notimpl<const N: usize>(this: *mut c_void) -> u64 {
    let r = notimpl::<N>(this);
    crate::xg_trace::log_call::<N>(this, 0, 0, r);
    r
}
extern "system" fn d_notimpl_u64<const N: usize>(this: *mut c_void) -> u64 {
    let r = notimpl_u64::<N>(this);
    crate::xg_trace::log_call::<N>(this, 0, 0, r);
    r
}
extern "system" fn d_layout(this: *mut c_void, out: *mut ResourceLayout) -> u64 {
    let r = get_resource_layout(this, out);
    crate::xg_trace::log_call::<2>(this, out as usize as u64, 0, r);
    r
}
extern "system" fn d_copy<const N: usize>(
    this: *mut c_void,
    dst: *mut u8,
    x: u64,
    y: u64,
    src: *const u8,
    row: u32,
    total: u32,
) -> u64 {
    let r = copy_linear(this, dst, x, y, src, row, total);
    crate::xg_trace::log_call::<N>(this, dst as usize as u64, src as usize as u64, r);
    r
}
extern "system" fn d_tiling(
    this: *mut c_void,
    tiles: *mut u32,
    packed: *mut PackedMips,
    shape: *mut TileShape,
    count: *mut u32,
    first: u32,
    out: *mut SubTiling,
) -> u64 {
    let r = get_resource_tiling(
        this.cast::<Computer>(),
        tiles,
        packed,
        shape,
        count,
        first,
        out,
    );
    crate::xg_trace::log_call::<10>(this, tiles as usize as u64, count as usize as u64, r);
    r
}
extern "system" fn d_is_tiled(this: *mut c_void) -> u64 {
    let r = is_tiled(this.cast::<Computer>()) as u64;
    crate::xg_trace::log_call::<12>(this, 0, 0, r);
    r
}

type SlotPtr = *const ();

#[repr(C)]
struct LegacyVtbl {
    slots: [SlotPtr; 9],
}

#[repr(C)]
struct TilingVtbl {
    slots: [SlotPtr; XG_EXPECTED_VTBL_SLOTS],
}
unsafe impl Sync for LegacyVtbl {}
unsafe impl Sync for TilingVtbl {}

static LEGACY_VTBL: LegacyVtbl = LegacyVtbl {
    slots: [
        qi as SlotPtr,
        legacy_release as SlotPtr,
        notimpl::<2> as SlotPtr,
        notimpl::<3> as SlotPtr,
        notimpl::<4> as SlotPtr,
        notimpl::<5> as SlotPtr,
        notimpl::<6> as SlotPtr,
        notimpl::<7> as SlotPtr,
        copy_linear as SlotPtr,
    ],
};

static TILING_VTBL: TilingVtbl = TilingVtbl {
    slots: [
        d_add_ref as SlotPtr,
        d_release as SlotPtr,
        d_notimpl::<2> as SlotPtr,
        d_notimpl::<3> as SlotPtr,
        d_notimpl::<4> as SlotPtr,
        d_notimpl::<5> as SlotPtr,
        d_notimpl::<6> as SlotPtr,
        d_notimpl::<7> as SlotPtr,
        d_copy::<8> as SlotPtr,     // CopyIntoSubresource
        d_copy::<9> as SlotPtr,     // CopyFromSubresource (same dst<-src shape)
        d_tiling as SlotPtr,
        d_notimpl::<11> as SlotPtr,
        d_is_tiled as SlotPtr,
        d_notimpl::<13> as SlotPtr,
    ],
};

// P-0051: type-correct return kinds + packed-mip split. Default OFF; `tiling`
// remains the baseline table for A/B.
static FULL_VTBL: TilingVtbl = TilingVtbl {
    slots: [
        d_add_ref as SlotPtr,
        d_release as SlotPtr,
        d_layout as SlotPtr,
        d_notimpl_u64::<3> as SlotPtr,
        d_notimpl_u64::<4> as SlotPtr,
        d_notimpl_u64::<5> as SlotPtr,
        d_notimpl_u64::<6> as SlotPtr,
        d_notimpl::<7> as SlotPtr,
        d_copy::<8> as SlotPtr,
        d_copy::<9> as SlotPtr,
        d_tiling as SlotPtr,
        d_notimpl::<11> as SlotPtr,
        d_is_tiled as SlotPtr,
        d_notimpl::<13> as SlotPtr,
    ],
};

#[no_mangle]
pub extern "system" fn rtc_typed_xg_create_texture_computer(
    p_desc: *mut c_void,
    out: *mut *mut c_void,
) -> i32 {
    let _ = ensure_init();
    set_last_call(CALL_XG_TEX_COMPUTER);
    crate::hash_trace::start();
    let m = mode();
    let bytes = if matches!(m, Mode::Tiling | Mode::Full) {
        read_bytes_guarded(p_desc as usize, core::mem::size_of::<ResourceDesc>())
    } else {
        Vec::new()
    };
    trace(&format!(
        "CALL XGCreateTextureComputer pDesc={p_desc:p} out={out:p} mode={m:?} desc_bytes={}",
        hex(&bytes)
    ));
    if out.is_null() || writable_len(out as usize, core::mem::size_of::<*mut c_void>()) < core::mem::size_of::<*mut c_void>() {
        return E_POINTER;
    }
    match m {
        Mode::Legacy => {
            // Exact P-0044 baseline: one-pointer object, 9-slot table, no descriptor parse.
            let vtbl = LEGACY_VTBL.slots.as_ptr();
            let obj = Box::into_raw(Box::new(LegacyComputer { vtbl }));
            unsafe { core::ptr::write(out, obj.cast()) };
            trace(&format!(
                "XGCreateTextureComputer -> obj={obj:p} vtbl={vtbl:p} (legacy 9 slots)"
            ));
            S_OK
        }
        Mode::Tiling | Mode::Full => {
            let Some(desc) = ResourceDesc::read(p_desc) else {
                trace("XGCreateTextureComputer -> E_INVALIDARG (descriptor unreadable)");
                unsafe { core::ptr::write(out, core::ptr::null_mut()) };
                return E_INVALIDARG;
            };
            let vtbl = if m == Mode::Full {
                FULL_VTBL.slots.as_ptr()
            } else {
                TILING_VTBL.slots.as_ptr()
            };
            let obj = Box::into_raw(Box::new(Computer {
                vtbl,
                refs: AtomicU32::new(1),
                desc,
            }));
            unsafe { core::ptr::write(out, obj.cast()) };
            trace(&format!("XGCreateTextureComputer -> obj={obj:p} vtbl={vtbl:p} mode={m:?} {}", desc.text()));
            S_OK
        }
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn header_contract_puts_get_resource_tiling_at_plus_0x50() {
        assert_eq!(XG_EXPECTED_VTBL_SLOTS, 14);
        assert_eq!(XG_SLOT_GET_RESOURCE_TILING * core::mem::size_of::<usize>(), 0x50);
        assert_eq!(TILING_VTBL.slots[XG_SLOT_GET_RESOURCE_TILING], d_tiling as SlotPtr);
    }

    #[test]
    fn legacy_table_stays_nine_slots_for_ab() {
        assert_eq!(LEGACY_VTBL.slots.len(), 9);
        assert_eq!(LEGACY_VTBL.slots[SLOT_QI], qi as SlotPtr);
        assert_eq!(LEGACY_VTBL.slots[SLOT_RELEASE], legacy_release as SlotPtr);
        assert_eq!(LEGACY_VTBL.slots[SLOT_COPY], copy_linear as SlotPtr);
    }

    #[test]
    fn bc1_512_plan_matches_the_derived_64kb_shape() {
        let d = ResourceDesc {
            dimension: 3,
            _pad0: 0,
            alignment: 0,
            width: 512,
            height: 512,
            depth_or_array: 1,
            mip_levels: 1,
            format: 71,
            sample_count: 1,
            sample_quality: 0,
            layout: 0x10a,
            misc_flags: 0x300000,
        };
        let p = tiling_plan(&d).unwrap();
        assert_eq!(p.shape, TileShape { width: 512, height: 256, depth: 1 });
        assert_eq!(p.tiles, 2);
        assert_eq!(p.count, 1);
        assert_eq!(p.entries[0], SubTiling { width: 1, height: 2, depth: 1, start: 0 });
        assert_eq!(p.grade, "DERIVED");
    }

    #[test]
    fn exact_format_and_thin_block_vectors() {
        assert_eq!(format_info_exact(65), Some((1, 1, 1, "DERIVED")));
        assert_eq!(format_info_exact(71), Some((8, 4, 4, "DERIVED")));
        assert!(format_info_exact(1000).is_none());
        // addrlib thin block, in ELEMENTS: A8 = 1 byte -> 256x256,
        // BC1 = 8 bytes/4x4 block -> 128x64 blocks, RGBA8 = 4 bytes -> 128x128.
        assert_eq!(thin_block(16, 1, 1), [256, 256, 1]);
        assert_eq!(thin_block(16, 8, 1), [128, 64, 1]);
        assert_eq!(thin_block(16, 4, 1), [128, 128, 1]);
    }

    #[test]
    fn exact_a8_plan_matches_the_failed_producer() {
        let d = ResourceDesc {
            dimension: 3,
            _pad0: 0,
            alignment: 0,
            width: 512,
            height: 1024,
            depth_or_array: 1,
            mip_levels: 1,
            format: 65,
            sample_count: 1,
            sample_quality: 0,
            layout: 0x10a,
            misc_flags: 0x300000,
        };
        let p = tiling_plan_inner(&d, true, false).unwrap();
        assert_eq!(p.shape, TileShape { width: 256, height: 256, depth: 1 });
        assert_eq!(p.tiles, 8, "512x1024 A8 texels at 256x256/texel tile");
        assert_eq!(p.entries[0], SubTiling { width: 2, height: 4, depth: 1, start: 0 });
        assert_eq!(p.grade, "DERIVED");
        assert!(tiling_plan_inner(
            &ResourceDesc { format: 1000, ..d },
            true,
            false
        )
        .is_none());
    }

    #[test]
    fn tiling_writes_every_out_parameter() {
        let d = ResourceDesc {
            dimension: 3,
            _pad0: 0,
            alignment: 0,
            width: 512,
            height: 512,
            depth_or_array: 1,
            mip_levels: 1,
            format: 71,
            sample_count: 1,
            sample_quality: 0,
            layout: 0x10a,
            misc_flags: 0x300000,
        };
        let c = Computer { vtbl: TILING_VTBL.slots.as_ptr(), refs: AtomicU32::new(1), desc: d };
        let (mut tiles, mut packed, mut shape, mut count) = (0u32, PackedMips::default(), TileShape::default(), 16u32);
        let mut entries = [SubTiling::default(); 16];
        let hr = get_resource_tiling(
            &c as *const Computer as *mut Computer,
            &mut tiles,
            &mut packed,
            &mut shape,
            &mut count,
            0,
            entries.as_mut_ptr(),
        );
        assert_eq!(hr, S_OK as u32 as u64);
        assert_eq!(tiles, 2);
        assert_eq!(packed.standard, 1);
        assert_eq!(shape, TileShape { width: 512, height: 256, depth: 1 });
        assert_eq!(count, 1);
        assert_eq!(entries[0], SubTiling { width: 1, height: 2, depth: 1, start: 0 });
    }

    #[test]
    fn tiling_with_unwritable_out_is_an_honest_failure() {
        let d = ResourceDesc {
            dimension: 3,
            _pad0: 0,
            alignment: 0,
            width: 512,
            height: 512,
            depth_or_array: 1,
            mip_levels: 1,
            format: 71,
            sample_count: 1,
            sample_quality: 0,
            layout: 0x10a,
            misc_flags: 0x300000,
        };
        let c = Computer { vtbl: TILING_VTBL.slots.as_ptr(), refs: AtomicU32::new(1), desc: d };
        let mut count = 16u32;
        let hr = get_resource_tiling(
            &c as *const Computer as *mut Computer,
            core::ptr::null_mut(),
            core::ptr::null_mut(),
            core::ptr::null_mut(),
            &mut count,
            0,
            core::ptr::null_mut(),
        );
        assert_eq!(hr, E_INVALIDARG as u32 as u64);
        assert_eq!(count, 0, "out-parameter must not keep a stale value on failure");
    }

    #[test]
    fn copy_plan_counts_whole_rows_and_tail() {
        assert_eq!(copy_plan(0x8000, 0x100), (0x8000, 128, 0));
        assert_eq!(copy_plan(0x8010, 0x100), (0x8000, 128, 0x10));
        assert_eq!(copy_plan(0x80, 0x100), (0x80, 0, 0));
        assert_eq!(copy_plan(0x8000, 0), (0x8000, 0, 0));
    }

    #[test]
    fn copy_plan_never_exceeds_the_input() {
        for total in [0usize, 1, 0xFF, 0x100, 0x8000, 0x8010] {
            for row in [0usize, 1, 0x100, 0x1000] {
                let (n, rows, tail) = copy_plan(total, row);
                assert!(n + tail <= total);
                if row != 0 && total >= row {
                    assert_eq!(n, rows * row);
                } else {
                    assert_eq!((n, rows), (total, 0));
                }
            }
        }
    }

    #[test]
    fn full_mode_splits_the_mip_tail_instead_of_poisoning_standard_mips() {
        let d = ResourceDesc {
            dimension: 3,
            _pad0: 0,
            alignment: 0,
            width: 256,
            height: 256,
            depth_or_array: 32,
            mip_levels: 9,
            format: 83,
            sample_count: 1,
            sample_quality: 0,
            layout: 0x10a,
            misc_flags: 0x300000,
        };
        // Baseline table keeps the old (wrong) values for A/B.
        let baseline = tiling_plan_inner(&d, true, false).unwrap();
        assert_eq!(baseline.packed.standard, 9);
        assert_eq!(baseline.packed.packed, 0);
        assert_eq!(baseline.count, 9);

        let full = tiling_plan_inner(&d, true, true).unwrap();
        assert_eq!(full.standard, 1);
        assert_eq!(full.packed_mips, 8);
        assert_eq!(full.packed.standard, 1);
        assert_eq!(full.packed.packed, 8);
        assert_eq!(full.count, 1, "only non-packed mips are exposed as subresource tilings");
        assert_eq!(full.packed.start, 1);
        assert_eq!(full.packed.tiles, 8);
        assert!(full.standard as u64 + 1 < 7, "the measured consumer gate");
    }

    #[test]
    fn full_table_uses_header_return_kinds() {
        assert_eq!(notimpl_u64::<3>(core::ptr::null_mut()), 0);
        assert_eq!(notimpl::<3>(core::ptr::null_mut()), E_NOTIMPL as u32 as u64);
        assert_eq!(FULL_VTBL.slots[2], d_layout as SlotPtr);
        assert_eq!(FULL_VTBL.slots[3], d_notimpl_u64::<3> as SlotPtr);
        assert_eq!(FULL_VTBL.slots[4], d_notimpl_u64::<4> as SlotPtr);
        assert_eq!(FULL_VTBL.slots[5], d_notimpl_u64::<5> as SlotPtr);
        assert_eq!(FULL_VTBL.slots[6], d_notimpl_u64::<6> as SlotPtr);
        assert_eq!(FULL_VTBL.slots[10], d_tiling as SlotPtr);
    }

    #[test]
    fn full_layout_uses_factual_bytes_and_header_offsets() {
        let d = ResourceDesc {
            dimension: 3,
            _pad0: 0,
            alignment: 0,
            width: 2048,
            height: 2048,
            depth_or_array: 1,
            mip_levels: 1,
            format: 65,
            sample_count: 1,
            sample_quality: 0,
            layout: 0x100,
            misc_flags: 0x300000,
        };
        let l = full_layout(&d).unwrap();
        assert_eq!(l.size_bytes, 4 << 20, "2048x2048 A8 = 4 MiB");
        assert_eq!(l.base_alignment_bytes, XG_TILE_64K as u64);
        assert_eq!(l.plane[0].bytes_per_element, 1);
        assert_eq!(l.plane[0].standard_mip_count, 1);
        assert_eq!(l.plane[0].mip_tail_mip_count, 0);
    }
}
