// R2: C++ port of proxy/crates/rtc-proxy/src/typed_gfx_extra.rs
// (XGTextureAddressComputer, xg_xs.dll).
#include "proxy/handlers/gfx_extra.h"

#include "proxy/typed_common.h"

#include <bit>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

#ifdef S_OK
#undef S_OK
#endif
#ifdef E_INVALIDARG
#undef E_INVALIDARG
#endif
#ifdef E_NOTIMPL
#undef E_NOTIMPL
#endif
#ifdef E_POINTER
#undef E_POINTER
#endif

namespace proxy::xg {
namespace {

inline constexpr i32 kSOK = 0;
inline constexpr i32 kENotImpl = static_cast<i32>(0x80004001u);
inline constexpr i32 kENoInterface = static_cast<i32>(0x80004002u);
inline constexpr i32 kEPointer = static_cast<i32>(0x80004003u);
inline constexpr i32 kEInvalidArg = static_cast<i32>(0x80070057u);
inline constexpr usize kSlotQi = 0;
inline constexpr usize kSlotRelease = 1;
inline constexpr usize kSlotCopy = 8;
inline constexpr usize kCopyCap = 64u << 20;
inline constexpr usize kTile64k = 64u << 10;
inline constexpr u32 kMiscTiled = 0x08000000u;

std::string fmt_hex(u64 v) {
  char buf[32];
  std::snprintf(buf, sizeof(buf), "0x%llx", static_cast<unsigned long long>(v));
  return buf;
}
std::string fmt_ptr(const void* p) { return fmt_hex(reinterpret_cast<usize>(p)); }

enum class Mode { Legacy, Tiling, Full };

Mode mode() noexcept {
  const auto v = proxy::typed::env_get("RTC_XG_COMPUTER");
  if (v && *v == "tiling") return Mode::Tiling;
  if (v && *v == "full") return Mode::Full;
  return Mode::Legacy;
}
const char* mode_name(Mode m) noexcept {
  return m == Mode::Tiling ? "Tiling" : (m == Mode::Full ? "Full" : "Legacy");
}
bool full_enabled() noexcept { return mode() == Mode::Full; }
bool exact_enabled() noexcept {
  const auto v = proxy::typed::env_get("RTC_XG_TILING_EXACT");
  return v && *v == "1";
}

struct FormatRow {
  usize bytes;
  usize w;
  usize h;
  const char* grade;
};

FormatRow format_info(u32 format) noexcept {
  if ((format >= 70 && format <= 72) || (format >= 79 && format <= 81)) return {8, 4, 4, "DERIVED"};
  if ((format >= 73 && format <= 78) || (format >= 82 && format <= 84) || (format >= 94 && format <= 99))
    return {16, 4, 4, "DERIVED"};
  if ((format >= 27 && format <= 32) || (format >= 85 && format <= 93)) return {4, 1, 1, "DERIVED"};
  return {4, 1, 1, "HYPOTHESIS"};
}

std::optional<usize> swizzle_tile_bytes(u32 layout) noexcept {
  const u32 sw = layout & 0x1F;
  if (sw == 0) return 1;
  if (sw == 1 || sw == 2) return 256;
  if (sw == 5 || sw == 6 || (sw >= 21 && sw <= 23)) return 4u << 10;
  if (sw == 9 || sw == 10 || sw == 17 || sw == 18 || (sw >= 24 && sw <= 27)) return kTile64k;
  return std::nullopt;
}

template <usize N>
u64 notimpl_fn(void*) {
  proxy::typed::trace("XG computer slot " + std::to_string(N) + " -> E_NOTIMPL (honest; no invented value)");
  return static_cast<u64>(static_cast<u32>(kENotImpl));
}
template <usize N>
u64 notimpl_u64_fn(void*) {
  proxy::typed::trace("XG computer slot " + std::to_string(N) +
                      " -> 0 (UINT64 not implemented; no HRESULT poison)");
  return 0;
}

u64 qi_fn(void*, const u8* iid, void** out) {
  const std::vector<u8> bytes =
      proxy::typed::read_bytes_guarded(reinterpret_cast<usize>(iid), 16);
  proxy::typed::trace("XG computer QueryInterface iid=" + proxy::typed::hex(bytes.data(), bytes.size()) +
                      " out=" + fmt_ptr(out) + " -> E_NOINTERFACE (console interface has no QI)");
  if (out != nullptr && proxy::typed::writable_len(reinterpret_cast<usize>(out), 8) >= 8) *out = nullptr;
  return static_cast<u64>(static_cast<u32>(kENoInterface));
}

std::optional<ResourceLayout> full_layout_impl(const ResourceDesc& d) {
  const auto plan = tiling_plan_inner(d, true, true);
  if (!plan) return std::nullopt;
  const auto fi = format_info_exact(d.format);
  if (!fi) return std::nullopt;
  const auto [bytes_per_block, block_w, block_h, grade] = *fi;
  (void)grade;
  const auto tile_bytes = swizzle_tile_bytes(d.layout);
  if (!tile_bytes) return std::nullopt;
  const u64 size = static_cast<u64>(plan->tiles) * *tile_bytes;
  const u64 align = d.alignment == 0 ? static_cast<u64>(kTile64k) : d.alignment;
  MipLayout mip;
  mip.size_bytes = size;
  mip.offset_bytes = 0;
  mip.slice_2d_size_bytes = size;
  mip.alignment_bytes = static_cast<u32>(align);
  mip.padded_width_elements = static_cast<u32>(ceil_div(static_cast<usize>(d.width), block_w));
  mip.padded_height_elements = static_cast<u32>(ceil_div(static_cast<usize>(d.height), block_h));
  mip.width_elements = mip.padded_width_elements;
  mip.height_elements = mip.padded_height_elements;
  mip.width_pixels = static_cast<u32>(d.width);
  mip.height_pixels = d.height;
  mip.depth_or_array_size = d.depth_or_array;
  mip.sample_count = d.sample_count > 0 ? d.sample_count : 1;
  mip.swizzle_mode = d.layout & 0x1F;
  PlaneLayout plane;
  plane.size_bytes = size;
  plane.slice_size_bytes = size;
  plane.base_offset_bytes = 0;
  plane.base_alignment_bytes = align;
  plane.bytes_per_element = static_cast<u32>(bytes_per_block);
  plane.standard_mip_count = plan->standard;
  plane.mip_tail_mip_count = plan->packed_mips;
  plane.mip_layout[0] = mip;
  ResourceLayout out;
  out.size_bytes = size;
  out.base_alignment_bytes = align;
  out.mip_levels = d.mip_levels;
  out.planes = 1;
  out.plane[0] = plane;
  out.dimension = d.dimension;
  return out;
}

u64 get_resource_layout_fn(void* this_, ResourceLayout* out) {
  if (this_ == nullptr) return static_cast<u64>(static_cast<u32>(kEInvalidArg));
  const ResourceDesc d = reinterpret_cast<Computer*>(this_)->desc;
  const auto layout = full_layout_impl(d);
  if (!layout) {
    proxy::typed::trace("XG computer GetResourceLayout " + resource_desc_text(d) +
                        " -> E_NOTIMPL (no exact plan)");
    return static_cast<u64>(static_cast<u32>(kENotImpl));
  }
  constexpr usize need = sizeof(ResourceLayout);
  if (out == nullptr || proxy::typed::writable_len(reinterpret_cast<usize>(out), need) < need) {
    proxy::typed::trace("XG computer GetResourceLayout -> E_INVALIDARG (out unwritable)");
    return static_cast<u64>(static_cast<u32>(kEInvalidArg));
  }
  *out = *layout;
  proxy::typed::trace("XG computer GetResourceLayout " + resource_desc_text(d) +
                      " size=" + fmt_hex(layout->size_bytes) +
                      " align=" + fmt_hex(layout->base_alignment_bytes) +
                      " standard=" + std::to_string(layout->plane[0].standard_mip_count) +
                      " tail=" + std::to_string(layout->plane[0].mip_tail_mip_count));
  return 0;
}

u32 add_ref_fn(Computer* this_) noexcept {
  if (this_ == nullptr) return 0;
  return this_->refs.fetch_add(1, std::memory_order_seq_cst) + 1;
}
u32 release_fn(Computer* this_) noexcept {
  if (this_ == nullptr) return 0;
  const u32 prev = this_->refs.fetch_sub(1, std::memory_order_seq_cst);
  if (prev == 0) {
    this_->refs.store(0, std::memory_order_seq_cst);
    return 0;
  }
  const u32 left = prev - 1;
  if (left == 0) delete this_;
  return left;
}
u32 legacy_release_fn(void*) noexcept { return 0; }

u64 copy_linear_fn(void*, u8* dst, u64 x, u64 y, const u8* src, u32 row_bytes, u32 total_bytes) {
  const usize total = total_bytes < kCopyCap ? total_bytes : kCopyCap;
  const auto [want, rows_count, tail] = copy_plan(total, row_bytes);
  (void)rows_count;
  const usize readable = proxy::typed::readable_len(reinterpret_cast<usize>(src), want);
  const usize writable =
      dst == nullptr ? 0 : proxy::typed::writable_len(reinterpret_cast<usize>(dst), want);
  const usize n = want < readable ? (want < writable ? want : writable) : (readable < writable ? readable : writable);
  {
    char buf[512];
    std::snprintf(buf, sizeof(buf),
                  "XG computer copy dst=%s x=%llu y=%llu src=%s row=0x%x total=0x%x "
                  "plan=0x%llx tail=0x%llx readable=0x%llx writable=0x%llx copied=0x%llx",
                  fmt_ptr(dst).c_str(), static_cast<unsigned long long>(x),
                  static_cast<unsigned long long>(y), fmt_ptr(src).c_str(), row_bytes, total_bytes,
                  static_cast<unsigned long long>(want), static_cast<unsigned long long>(tail),
                  static_cast<unsigned long long>(readable), static_cast<unsigned long long>(writable),
                  static_cast<unsigned long long>(n));
    proxy::typed::trace(buf);
  }
  if (dst == nullptr) {
    proxy::typed::trace("XG computer copy dst=null -> E_POINTER (nothing written)");
    return static_cast<u64>(static_cast<u32>(kEPointer));
  }
  if (want == 0) return 0;
  if (readable < want || writable < want) {
    char buf[256];
    std::snprintf(buf, sizeof(buf),
                  "XG computer copy refused: want=0x%llx readable=0x%llx writable=0x%llx; nothing written",
                  static_cast<unsigned long long>(want), static_cast<unsigned long long>(readable),
                  static_cast<unsigned long long>(writable));
    proxy::typed::trace(buf);
    return static_cast<u64>(static_cast<u32>(kEInvalidArg));
  }
  if (y != 0) {
    proxy::typed::trace("XG computer copy surface index y=" + std::to_string(y) +
                        ": src is treated as that surface's base (HYPOTHESIS)");
  }
  const usize row = row_bytes;
  const usize rows = row == 0 ? 0 : want / row;
  if (rows > 1) {
    for (usize i = 0; i < rows; ++i) std::memcpy(dst + i * row, src + i * row, row);
  } else {
    std::memcpy(dst, src, want);
  }
  return 0;
}

void zero_outputs(u32* tiles, PackedMips* packed, TileShape* shape, u32* count, SubTiling* out, usize cap) {
  if (tiles != nullptr && proxy::typed::writable_len(reinterpret_cast<usize>(tiles), 4) >= 4) *tiles = 0;
  if (packed != nullptr && proxy::typed::writable_len(reinterpret_cast<usize>(packed), 0x0C) >= 0x0C)
    *packed = PackedMips{};
  if (shape != nullptr && proxy::typed::writable_len(reinterpret_cast<usize>(shape), 0x0C) >= 0x0C)
    *shape = TileShape{};
  if (count != nullptr && proxy::typed::writable_len(reinterpret_cast<usize>(count), 4) >= 4) *count = 0;
  if (out != nullptr && cap > 0 &&
      proxy::typed::writable_len(reinterpret_cast<usize>(out), cap * 0x0C) >= cap * 0x0C)
    std::memset(out, 0, cap * 0x0C);
}

u8 is_tiled_fn(Computer* this_) {
  if (this_ == nullptr) return 0;
  const bool tiled = (this_->desc.misc_flags & kMiscTiled) != 0;
  proxy::typed::trace(std::string("XG computer IsTiledResource -> ") + (tiled ? "1" : "0"));
  return tiled ? 1 : 0;
}

u64 d_add_ref(void* this_) noexcept { return add_ref_fn(reinterpret_cast<Computer*>(this_)); }
u64 d_release(void* this_) noexcept { return release_fn(reinterpret_cast<Computer*>(this_)); }
template <usize N>
u64 d_notimpl(void* this_) {
  return notimpl_fn<N>(this_);
}
template <usize N>
u64 d_notimpl_u64(void* this_) {
  return notimpl_u64_fn<N>(this_);
}
u64 d_layout(void* this_, ResourceLayout* out) { return get_resource_layout_fn(this_, out); }
template <usize N>
u64 d_copy(void* this_, u8* dst, u64 x, u64 y, const u8* src, u32 row, u32 total) {
  return copy_linear_fn(this_, dst, x, y, src, row, total);
}
u64 d_tiling(void* this_, u32* tiles, PackedMips* packed, TileShape* shape, u32* count, u32 first,
             SubTiling* out) {
  return get_resource_tiling(reinterpret_cast<Computer*>(this_), tiles, packed, shape, count, first, out);
}
u64 d_is_tiled(void* this_) noexcept { return is_tiled_fn(reinterpret_cast<Computer*>(this_)); }

} // namespace

std::optional<ResourceDesc> resource_desc_read(const void* p) noexcept {
  if (p == nullptr || proxy::typed::readable_len(reinterpret_cast<usize>(p), sizeof(ResourceDesc)) <
                          sizeof(ResourceDesc))
    return std::nullopt;
  ResourceDesc d;
  std::memcpy(&d, p, sizeof(d));
  return d;
}

std::string resource_desc_text(const ResourceDesc& d) {
  char buf[256];
  std::snprintf(buf, sizeof(buf), "dim=%u w=%llu h=%llu d=%u mips=%u fmt=%u sample=%u/%u layout=%s misc=%s",
                d.dimension, static_cast<unsigned long long>(d.width),
                static_cast<unsigned long long>(d.height), d.depth_or_array, d.mip_levels, d.format,
                d.sample_count, d.sample_quality, fmt_hex(d.layout).c_str(), fmt_hex(d.misc_flags).c_str());
  return buf;
}

usize ceil_div(usize a, usize b) noexcept {
  if (b == 0) return 0;
  return a / b + (a % b != 0 ? 1 : 0);
}

FormatInfo format_info_exact(u32 format) noexcept {
  if (format >= 1 && format <= 4) return std::tuple{16u, 1u, 1u, "DERIVED"};
  if (format >= 9 && format <= 18) return std::tuple{8u, 1u, 1u, "DERIVED"};
  if ((format >= 19 && format <= 22) || (format >= 44 && format <= 47)) return std::tuple{4u, 1u, 1u, "DERIVED"};
  if ((format >= 23 && format <= 43) || format == 67 || (format >= 87 && format <= 93) || format == 116 ||
      format == 117)
    return std::tuple{4u, 1u, 1u, "DERIVED"};
  if ((format >= 48 && format <= 59) || (format >= 85 && format <= 86) || format == 115)
    return std::tuple{2u, 1u, 1u, "DERIVED"};
  if (format >= 60 && format <= 65) return std::tuple{1u, 1u, 1u, "DERIVED"};
  if ((format >= 70 && format <= 72) || (format >= 79 && format <= 81)) return std::tuple{8u, 4u, 4u, "DERIVED"};
  if ((format >= 73 && format <= 78) || (format >= 82 && format <= 84) || (format >= 94 && format <= 99))
    return std::tuple{16u, 4u, 4u, "DERIVED"};
  return std::nullopt;
}

std::array<usize, 3> thin_block(u32 block_log2, usize element_bytes, u32 samples) noexcept {
  if (block_log2 == 0) return {1, 1, 1};
  const u32 el = static_cast<u32>(std::countr_zero(static_cast<u64>(element_bytes)));
  const u32 sl = std::countr_zero(samples > 0 ? samples : 1);
  const u32 elements_log2 =
      block_log2 > el ? (block_log2 - el > sl ? block_log2 - el - sl : 0) : 0;
  const bool wide = (sl & 1u) == 0 || (block_log2 & 1u) != 0;
  const u32 w = (elements_log2 + (wide ? 1u : 0u)) / 2;
  return {static_cast<usize>(1) << w, static_cast<usize>(1) << (elements_log2 - w), 1};
}

std::tuple<usize, usize, usize> copy_plan(usize total, usize row) noexcept {
  if (row == 0 || total < row) return {total, 0, 0};
  const usize rows = total / row;
  return {rows * row, rows, total - rows * row};
}

std::optional<TilingPlan> tiling_plan_inner(const ResourceDesc& d, bool exact, bool full) {
  usize bytes_per_block = 0;
  usize block_w = 0;
  usize block_h = 0;
  const char* grade = "";
  if (exact) {
    const auto fi = format_info_exact(d.format);
    if (!fi) return std::nullopt;
    bytes_per_block = std::get<0>(*fi);
    block_w = std::get<1>(*fi);
    block_h = std::get<2>(*fi);
    grade = std::get<3>(*fi);
  } else {
    const FormatRow fr = format_info(d.format);
    bytes_per_block = fr.bytes;
    block_w = fr.w;
    block_h = fr.h;
    grade = fr.grade;
  }
  const auto tile_bytes_opt = swizzle_tile_bytes(d.layout);
  if (!tile_bytes_opt) return std::nullopt;
  const usize tile_bytes = *tile_bytes_opt;
  const usize tile_blocks = (tile_bytes / bytes_per_block) > 0 ? (tile_bytes / bytes_per_block) : 1;
  usize tile_blocks_w = 0;
  usize tile_blocks_h = 0;
  if (exact) {
    const auto b = thin_block(static_cast<u32>(std::countr_zero(static_cast<u64>(tile_bytes))), bytes_per_block,
                              d.sample_count);
    tile_blocks_w = b[0] > 0 ? b[0] : 1;
    tile_blocks_h = b[1] > 0 ? b[1] : 1;
  } else {
    const usize w = tile_blocks < 128 ? tile_blocks : 128;
    tile_blocks_w = w > 0 ? w : 1;
    tile_blocks_h = ceil_div(tile_blocks, tile_blocks_w);
    if (tile_blocks_h == 0) tile_blocks_h = 1;
  }
  const usize width_blocks = ceil_div(static_cast<usize>(d.width), block_w);
  const usize width_blocks_min = width_blocks > 0 ? width_blocks : 1;
  const usize height_blocks = ceil_div(static_cast<usize>(d.height), block_h);
  const usize height_blocks_min = height_blocks > 0 ? height_blocks : 1;
  usize mips = d.mip_levels;
  if (mips == 0) {
    usize n = 0;
    usize w = width_blocks_min;
    usize h = height_blocks_min;
    while (n < MAX_SUBTILINGS && (w > 1 || h > 1 || n == 0)) {
      ++n;
      w = w / 2 > 0 ? w / 2 : 1;
      h = h / 2 > 0 ? h / 2 : 1;
    }
    mips = n;
  }
  mips = mips < MAX_SUBTILINGS ? mips : MAX_SUBTILINGS;
  usize standard = mips;
  if (full && mips > 1) {
    standard = 0;
    usize sw = width_blocks_min;
    usize sh = height_blocks_min;
    for (usize i = 0; i < mips; ++i) {
      if (sw < tile_blocks_w || sh < tile_blocks_h) break;
      ++standard;
      sw = sw / 2 > 0 ? sw / 2 : 1;
      sh = sh / 2 > 0 ? sh / 2 : 1;
    }
    standard = standard > 0 ? standard : 1;
  }
  const usize packed_mips = mips > standard ? mips - standard : 0;
  TilingPlan plan;
  plan.grade = grade;
  usize total = 0;
  usize standard_tiles = 0;
  usize tail_tiles = 0;
  usize w = width_blocks_min;
  usize h = height_blocks_min;
  for (usize i = 0; i < mips; ++i) {
    const usize tw = ceil_div(w, tile_blocks_w);
    const usize th = ceil_div(h, tile_blocks_h);
    plan.entries[i] = SubTiling{static_cast<u32>(tw), static_cast<u16>(th), 1, static_cast<u32>(total)};
    const usize n = tw * th;
    total += n;
    if (i < standard) {
      standard_tiles += n;
    } else {
      tail_tiles += n;
    }
    w = w / 2 > 0 ? w / 2 : 1;
    h = h / 2 > 0 ? h / 2 : 1;
  }
  plan.tiles = static_cast<u32>(total);
  plan.packed = PackedMips{static_cast<u8>(standard), static_cast<u8>(packed_mips), {0, 0},
                           static_cast<u32>(tail_tiles), static_cast<u32>(standard_tiles)};
  plan.shape = TileShape{static_cast<u32>(tile_blocks_w * block_w),
                         static_cast<u32>(tile_blocks_h * block_h), 1};
  plan.count = static_cast<u32>(full ? standard : mips);
  plan.standard = static_cast<u32>(standard);
  plan.packed_mips = static_cast<u32>(packed_mips);
  return plan;
}

std::optional<TilingPlan> tiling_plan(const ResourceDesc& d) {
  const bool full = full_enabled();
  return tiling_plan_inner(d, exact_enabled() || full, full);
}

std::optional<ResourceLayout> full_layout(const ResourceDesc& d) { return full_layout_impl(d); }

u64 get_resource_tiling(Computer* this_, u32* tiles, PackedMips* packed, TileShape* shape, u32* count,
                        u32 first, SubTiling* out) {
  if (this_ == nullptr) return static_cast<u64>(static_cast<u32>(kEInvalidArg));
  const ResourceDesc d = this_->desc;
  usize cap = 0;
  if (count != nullptr && proxy::typed::readable_len(reinterpret_cast<usize>(count), 4) >= 4) {
    u32 v;
    std::memcpy(&v, count, 4);
    cap = v;
  }
  zero_outputs(tiles, packed, shape, count, out, cap < MAX_SUBTILINGS ? cap : MAX_SUBTILINGS);
  const auto plan = tiling_plan(d);
  if (!plan) {
    proxy::typed::trace("XG computer tiling " + resource_desc_text(d) + " layout=" + fmt_hex(d.layout) +
                        " -> E_NOTIMPL (unsupported swizzle, outputs zeroed)");
    return static_cast<u64>(static_cast<u32>(kENotImpl));
  }
  const bool bad = tiles == nullptr || proxy::typed::writable_len(reinterpret_cast<usize>(tiles), 4) < 4 ||
                   packed == nullptr || proxy::typed::writable_len(reinterpret_cast<usize>(packed), 0x0C) < 0x0C ||
                   shape == nullptr || proxy::typed::writable_len(reinterpret_cast<usize>(shape), 0x0C) < 0x0C ||
                   count == nullptr || proxy::typed::writable_len(reinterpret_cast<usize>(count), 4) < 4 ||
                   out == nullptr || cap == 0;
  if (bad) {
    proxy::typed::trace("XG computer tiling -> E_INVALIDARG (unwritable out; cap=" + std::to_string(cap) +
                        "); outputs zeroed where writable");
    return static_cast<u64>(static_cast<u32>(kEInvalidArg));
  }
  const usize start = first;
  if (start >= plan->entries.size() || plan->count == 0 || start >= plan->count) {
    proxy::typed::trace("XG computer tiling first=" + std::to_string(first) +
                        " >= count=" + std::to_string(plan->count) + " -> E_INVALIDARG; outputs zeroed");
    return static_cast<u64>(static_cast<u32>(kEInvalidArg));
  }
  const usize remaining = plan->count - start;
  const usize n = cap < remaining ? (cap < MAX_SUBTILINGS ? cap : MAX_SUBTILINGS)
                                  : (remaining < MAX_SUBTILINGS ? remaining : MAX_SUBTILINGS);
  *tiles = plan->tiles;
  *packed = plan->packed;
  *shape = plan->shape;
  *count = static_cast<u32>(n);
  std::memcpy(out, plan->entries.data() + start, n * sizeof(SubTiling));
  {
    char buf[512];
    std::snprintf(buf, sizeof(buf),
                  "XG computer tiling %s sw=%s shape=%ux%ux%u tiles=%u standard=%u packed=%u "
                  "first=%u count=%zu grade=%s",
                  resource_desc_text(d).c_str(), fmt_hex(d.layout & 0x1F).c_str(), plan->shape.width,
                  plan->shape.height, plan->shape.depth, plan->tiles, plan->packed.standard,
                  plan->packed.packed, first, n, plan->grade);
    proxy::typed::trace(buf);
  }
  return static_cast<u64>(static_cast<u32>(kSOK));
}

u64 xg_notimpl_for_test(usize n, void* this_) noexcept {
  switch (n) {
    case 2: return notimpl_fn<2>(this_);
    case 3: return notimpl_fn<3>(this_);
    default: return notimpl_fn<7>(this_);
  }
}
u64 xg_notimpl_u64_for_test(usize n, void* this_) noexcept {
  switch (n) {
    case 3: return notimpl_u64_fn<3>(this_);
    case 4: return notimpl_u64_fn<4>(this_);
    case 5: return notimpl_u64_fn<5>(this_);
    case 6: return notimpl_u64_fn<6>(this_);
    default: return notimpl_u64_fn<3>(this_);
  }
}

const void* const kLegacyVtbl[9] = {
    reinterpret_cast<const void*>(&qi_fn), reinterpret_cast<const void*>(&legacy_release_fn),
    reinterpret_cast<const void*>(&notimpl_fn<2>), reinterpret_cast<const void*>(&notimpl_fn<3>),
    reinterpret_cast<const void*>(&notimpl_fn<4>), reinterpret_cast<const void*>(&notimpl_fn<5>),
    reinterpret_cast<const void*>(&notimpl_fn<6>), reinterpret_cast<const void*>(&notimpl_fn<7>),
    reinterpret_cast<const void*>(&copy_linear_fn),
};
const void* const kTilingVtbl[XG_EXPECTED_VTBL_SLOTS] = {
    reinterpret_cast<const void*>(&d_add_ref), reinterpret_cast<const void*>(&d_release),
    reinterpret_cast<const void*>(&d_notimpl<2>), reinterpret_cast<const void*>(&d_notimpl<3>),
    reinterpret_cast<const void*>(&d_notimpl<4>), reinterpret_cast<const void*>(&d_notimpl<5>),
    reinterpret_cast<const void*>(&d_notimpl<6>), reinterpret_cast<const void*>(&d_notimpl<7>),
    reinterpret_cast<const void*>(&d_copy<8>), reinterpret_cast<const void*>(&d_copy<9>),
    reinterpret_cast<const void*>(&d_tiling), reinterpret_cast<const void*>(&d_notimpl<11>),
    reinterpret_cast<const void*>(&d_is_tiled), reinterpret_cast<const void*>(&d_notimpl<13>),
};
const void* const kFullVtbl[XG_EXPECTED_VTBL_SLOTS] = {
    reinterpret_cast<const void*>(&d_add_ref), reinterpret_cast<const void*>(&d_release),
    reinterpret_cast<const void*>(&d_layout), reinterpret_cast<const void*>(&d_notimpl_u64<3>),
    reinterpret_cast<const void*>(&d_notimpl_u64<4>), reinterpret_cast<const void*>(&d_notimpl_u64<5>),
    reinterpret_cast<const void*>(&d_notimpl_u64<6>), reinterpret_cast<const void*>(&d_notimpl<7>),
    reinterpret_cast<const void*>(&d_copy<8>), reinterpret_cast<const void*>(&d_copy<9>),
    reinterpret_cast<const void*>(&d_tiling), reinterpret_cast<const void*>(&d_notimpl<11>),
    reinterpret_cast<const void*>(&d_is_tiled), reinterpret_cast<const void*>(&d_notimpl<13>),
};

} // namespace proxy::xg

extern "C" proxy::xg::i32 rtc_typed_xg_create_texture_computer(void* p_desc, void** out) {
  using namespace proxy::xg;
  proxy::typed::ensure_init();
  proxy::typed::set_last_call(proxy::typed::CALL_XG_TEX_COMPUTER);
  const Mode m = mode();
  std::vector<u8> bytes;
  if (m == Mode::Tiling || m == Mode::Full) {
    bytes = proxy::typed::read_bytes_guarded(reinterpret_cast<usize>(p_desc), sizeof(ResourceDesc));
  }
  proxy::typed::trace("CALL XGCreateTextureComputer pDesc=" + fmt_ptr(p_desc) + " out=" + fmt_ptr(out) +
                      " mode=" + mode_name(m) +
                      " desc_bytes=" + proxy::typed::hex(bytes.data(), bytes.size()));
  if (out == nullptr ||
      proxy::typed::writable_len(reinterpret_cast<usize>(out), sizeof(void*)) < sizeof(void*)) {
    return kEPointer;
  }
  if (m == Mode::Legacy) {
    struct LegacyComputer {
      const void* const* vtbl;
    };
    auto* obj = new LegacyComputer{kLegacyVtbl};
    *out = obj;
    proxy::typed::trace("XGCreateTextureComputer -> obj=" + fmt_ptr(obj) +
                        " vtbl=" + fmt_ptr(kLegacyVtbl) + " (legacy 9 slots)");
    return kSOK;
  }
  const auto desc = resource_desc_read(p_desc);
  if (!desc) {
    proxy::typed::trace("XGCreateTextureComputer -> E_INVALIDARG (descriptor unreadable)");
    *out = nullptr;
    return kEInvalidArg;
  }
  auto* obj = new Computer();
  obj->vtbl = m == Mode::Full ? kFullVtbl : kTilingVtbl;
  obj->refs.store(1, std::memory_order_seq_cst);
  obj->desc = *desc;
  *out = obj;
  proxy::typed::trace("XGCreateTextureComputer -> obj=" + fmt_ptr(obj) +
                      " vtbl=" + fmt_ptr(obj->vtbl) + " mode=" + mode_name(m) + " " +
                      resource_desc_text(*desc));
  return kSOK;
}
