#pragma once
#include "core/base.h"

#include "proxy/guid.h"

#include <array>
#include <atomic>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace proxy::devwrap {
using core::i32;
using core::u32;
using core::u64;
using core::u8;
using core::usize;

inline constexpr usize SLOT_COUNT = 160;
inline constexpr usize PC_SLOTS = 44;
inline constexpr usize SLOT_85 = 0x85;
inline constexpr usize SLOT_COMPUTE_PSO = 0x3E;
inline constexpr u32 FEATURE_LEVEL_12_0 = 0xC000;

extern const char* const kDevNames[83];
[[nodiscard]] const char* slot_name(usize slot) noexcept;

[[nodiscard]] bool flag_is_on(std::optional<std::string_view> value) noexcept;
[[nodiscard]] bool env_flag(std::initializer_list<const char*> names) noexcept;

void dump_effective_flags();
void install_overrides();
void set_override(usize slot, usize f) noexcept;
void ensure_vtbl();
[[nodiscard]] const usize* vtbl_ptr() noexcept;

// Pure helpers (unit-tested against the Rust oracle).
[[nodiscard]] std::optional<u32> console_increment(u32 kind) noexcept;
[[nodiscard]] u32 drop_uav_on_depth(u32 flags, bool enabled) noexcept;
[[nodiscard]] u32 legal_ds_state(u32 flags, u32 want, bool enabled) noexcept;
[[nodiscard]] bool fallback_applies(bool enabled, u32 dimension) noexcept;
[[nodiscard]] bool region_state_ok(u32 state, bool reserved_ok) noexcept;
[[nodiscard]] std::pair<usize, usize> commit_window(usize va) noexcept;
[[nodiscard]] bool alloc2_poisoned(u64 size) noexcept;
[[nodiscard]] std::optional<u64> heap_offset(usize va, usize allocation_base) noexcept;
[[nodiscard]] std::pair<u32, u32> translate_resource_flags(u32 flags, u32 heap_flags) noexcept;
[[nodiscard]] u32 translate_initial_state(u32 state) noexcept;
[[nodiscard]] u32 state_for_layout(u32 layout) noexcept;
inline constexpr u32 RESOURCE_FLAG_ALLOW_DEPTH_STENCIL = 0x2;
inline constexpr u32 RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS = 0x4;
inline constexpr u32 RESOURCE_FLAG_ALLOW_CROSS_ADAPTER = 0x10;
inline constexpr u32 HEAP_FLAG_SHARED_CROSS_ADAPTER = 0x20;
inline constexpr u32 PC_RESOURCE_FLAGS_MASK = 0x1FF;

struct HeapCacheEntry {
  usize base = 0;
  usize heap = 0;
  u64 size = 0;
};
enum class CacheOpKind { Store, Replace, Keep, Full };
struct CacheOp {
  CacheOpKind kind = CacheOpKind::Keep;
  usize old = 0;
  bool operator==(const CacheOp&) const noexcept = default;
};
class HeapCache {
 public:
  [[nodiscard]] CacheOp store(usize base, usize heap, u64 size, bool dry_run);
  [[nodiscard]] std::optional<std::pair<usize, u64>> get(usize base) const noexcept;
  [[nodiscard]] usize len() const noexcept { return entries_.size(); }

 private:
  std::vector<HeapCacheEntry> entries_;
};
[[nodiscard]] HeapCache& heap_cache() noexcept;

[[nodiscard]] std::array<u8, 64> xbox_desc_to_pc(const u8* src) noexcept;
[[nodiscard]] std::vector<usize> parse_skip_sizes(std::string_view value);

struct ComputeHead {
  void* root = nullptr;
  const u8* code = nullptr;
  usize size = 0;
};
static_assert(sizeof(ComputeHead) == 0x18);
static_assert(offsetof(ComputeHead, root) == 0x00);
static_assert(offsetof(ComputeHead, code) == 0x08);
static_assert(offsetof(ComputeHead, size) == 0x10);

struct ComputePsoPc {
  void* root = nullptr;
  const u8* code = nullptr;
  usize code_size = 0;
  u32 node_mask = 0;
  const void* cached = nullptr;
  usize cached_size = 0;
  u32 flags = 0;
};
static_assert(sizeof(ComputePsoPc) == 0x38);
[[nodiscard]] std::optional<ComputePsoPc> compute_pso_desc(const ComputeHead& head) noexcept;

struct InfoqHeader {
  u32 severity = 0;
  u32 id = 0;
  u32 category = 0;
  usize desc_ptr = 0;
  usize desc_len = 0;
};
[[nodiscard]] std::optional<InfoqHeader> parse_infoq_header(const u8* buf, usize len) noexcept;

[[nodiscard]] bool diag_pso_create() noexcept;
[[nodiscard]] std::string diag_dump_pso_ring();
[[nodiscard]] bool pso_thread_tracked(usize slot) noexcept;
[[nodiscard]] std::string pso_thread_dump();
[[nodiscard]] i32 device_reason_public() noexcept;
void dump_drain_ctx(usize img, u32 tid, usize slot12_result);
i32 d3d12_xbox_create_device(void* adapter, const void* params, const Guid* iid, void** out);
} // namespace proxy::devwrap
