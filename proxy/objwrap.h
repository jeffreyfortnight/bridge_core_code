#pragma once
#include "core/base.h"

#include "proxy/guid.h"

#include <array>
#include <atomic>
#include <optional>
#include <string>

namespace proxy::objwrap {
using core::i32;
using core::u16;
using core::u32;
using core::u64;
using core::usize;

inline constexpr usize MAX_SLOTS = 160;
inline constexpr usize LIST_SYNC_TOP = 0x418 / 8;
inline constexpr usize LIST_SYNC_BOTTOM = 0x420 / 8;
inline constexpr usize LIST_RESET_X = 0x458 / 8;
inline constexpr u64 MAGIC_BASE = 0x52544F424A570000ULL;
inline constexpr u64 MAGIC_KIND_MASK = 0xFF;

enum class Kind : u32 { List = 0, Queue = 1, Fence = 2, Allocator = 3 };
[[nodiscard]] const char* kind_name(Kind k) noexcept;
[[nodiscard]] std::optional<Kind> decode_kind(u32 v) noexcept;

inline constexpr Guid IID_UNKNOWN{0, 0, 0, {0xC0, 0, 0, 0, 0, 0, 0, 0x46}};
inline constexpr Guid IID_PC_LIST{0x5B160D0Fu, 0xAC1B, 0x4185, {0x8B, 0xA8, 0xB3, 0xAE, 0x42, 0xA5, 0xA4, 0x55}};
inline constexpr Guid IID_PC_LIST7{0xDD171223u, 0x8B61, 0x4769, {0x90, 0xE3, 0x16, 0x0C, 0xCD, 0xE4, 0xE2, 0xC1}};
inline constexpr Guid IID_PC_LIST6{0xC3827890u, 0xE548, 0x4CFA, {0x96, 0xCF, 0x56, 0x89, 0xA9, 0x37, 0x0F, 0x80}};
inline constexpr Guid IID_PC_LIST5{0x55050859u, 0x4024, 0x474C, {0x87, 0xF5, 0x64, 0x72, 0xEA, 0xEE, 0x44, 0xEA}};
inline constexpr Guid IID_PC_LIST4{0x8754318Eu, 0xD3A9, 0x4541, {0x98, 0xCF, 0x64, 0x5B, 0x50, 0xDC, 0x48, 0x74}};
inline constexpr Guid IID_PC_LIST3{0x6FDA83A7u, 0xB84C, 0x4E38, {0x9A, 0xC8, 0xC7, 0xBD, 0x22, 0x01, 0x6B, 0x3D}};
inline constexpr Guid IID_PC_LIST2{0x38C3E585u, 0xFF17, 0x412C, {0x91, 0x50, 0x4F, 0xC6, 0xF9, 0xD7, 0x2A, 0x28}};
inline constexpr Guid IID_PC_LIST1{0x553103FBu, 0x1FE7, 0x4557, {0xBB, 0x38, 0x94, 0x6D, 0x7D, 0x0E, 0x7C, 0xA7}};
inline constexpr Guid IID_PC_QUEUE{0x0EC870A6u, 0x5D7E, 0x4C22, {0x8C, 0xFC, 0x5B, 0xAA, 0xE0, 0x76, 0x16, 0xED}};
inline constexpr Guid IID_PC_FENCE{0x0A753DCFu, 0xC4D8, 0x4B91, {0xAD, 0xF6, 0xBE, 0x5A, 0x60, 0xD9, 0x5A, 0x76}};
inline constexpr Guid IID_PC_ALLOCATOR{0x6102DEE4u, 0xAF59, 0x4B09, {0xB9, 0x99, 0xB4, 0x4D, 0x73, 0xF0, 0x9B, 0x24}};
inline constexpr Guid IID_PC_DEVICE{0x189819F1u, 0x1DB6, 0x4B57, {0xBE, 0x54, 0x18, 0x21, 0x33, 0x9B, 0x85, 0xF7}};
inline constexpr std::array<Guid, 8> LIST_IIDS = {IID_PC_LIST7, IID_PC_LIST6, IID_PC_LIST5, IID_PC_LIST4,
                                                  IID_PC_LIST3, IID_PC_LIST2, IID_PC_LIST1, IID_PC_LIST};

extern "C" const short bridge_list_pc_map[MAX_SLOTS];
inline const short* const LIST_PC_MAP = bridge_list_pc_map;

struct ObjWrap {
  const usize* vtbl;
  void* real;
  std::atomic<u32> refs;
  std::atomic<u32> freed;
  u64 magic;
  Guid asked_iid;
  u64 aux;
};

struct ListObj {
  const usize* vtbl;              // +0x000
  u32 bits;                       // +0x008
  std::atomic<u32> cref;          // +0x00C
  u32 list_type;                  // +0x010
  u32 pad0;                       // +0x014
  u64 put[5];                     // +0x018
  std::array<u32, 64> reserved2;  // +0x040
  u8 cpu_state[4];                // +0x140
  std::array<u32, 128> gfx_root_headers;  // +0x144
  std::array<u32, 128> cmp_root_headers;  // +0x344
  std::array<u32, 8> pso_shadow;          // +0x544
  std::array<u32, 256> newer;             // +0x564
  u32 pad1;                               // +0x964
  ObjWrap book;                           // +0x968
};
static_assert(sizeof(ListObj) == 0x9A0);
static_assert(offsetof(ListObj, put) == 0x18);
static_assert(offsetof(ListObj, reserved2) == 0x40);
static_assert(offsetof(ListObj, cpu_state) == 0x140);
static_assert(offsetof(ListObj, gfx_root_headers) == 0x144);
static_assert(offsetof(ListObj, cmp_root_headers) == 0x344);
static_assert(offsetof(ListObj, pso_shadow) == 0x544);
static_assert(offsetof(ListObj, newer) == 0x564);
static_assert(offsetof(ListObj, book) == 0x968);

inline constexpr usize LIST_BOOK_OFF = 0x968;
inline constexpr Guid ZERO_GUID{0, 0, 0, {0, 0, 0, 0, 0, 0, 0, 0}};

using LoggerFn = void (*)(const char*);
void set_logger(LoggerFn f) noexcept;
[[nodiscard]] bool cmdlist_layout() noexcept;
[[nodiscard]] std::optional<usize> measure_exec_vtable(void* real) noexcept;
usize bind_from_header(Kind kind, void* real);
[[nodiscard]] ObjWrap* book(void* p) noexcept;
void set_aux(void* p, u64 v) noexcept;
[[nodiscard]] u64 aux(void* p) noexcept;
[[nodiscard]] void* unwrap(void* p) noexcept;
void* wrap(Kind kind, void* real);
void* wrap_with_iid(Kind kind, void* real, const Guid& asked);
void* wrap_console_list(void* real, const Guid& asked, u32 list_type);
void set_fence_mirror(void* this_, u64 value) noexcept;
[[nodiscard]] std::string release_ring_dump();
} // namespace proxy::objwrap
