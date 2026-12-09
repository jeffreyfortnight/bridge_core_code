#pragma once
#include "core/base.h"

#include <atomic>
#include <cstring>
#include <optional>
#include <string>

namespace proxy::cred {
using i8 = std::int8_t;
using core::i32;
using core::u16;
using core::u32;
using core::u64;
using core::u8;
using core::usize;

inline constexpr i32 S_OK = 0;
inline constexpr i32 E_NOTIMPL = static_cast<i32>(0x80004001u);
inline constexpr i32 E_NOINTERFACE = static_cast<i32>(0x80004002u);
inline constexpr i32 E_INVALIDARG = static_cast<i32>(0x80070057u);
inline constexpr i32 E_PENDING = static_cast<i32>(0x8000000Au);
inline constexpr i32 E_DSTORAGE_END_OF_FILE = static_cast<i32>(0x89240007u);
inline constexpr i32 E_DSTORAGE_ACCESS_VIOLATION = static_cast<i32>(0x89240009u);
inline constexpr i32 E_DSTORAGE_FILE_NOT_OPEN = static_cast<i32>(0x8924000Bu);
inline constexpr i32 E_DSTORAGE_INVALID_DESTINATION_SIZE = static_cast<i32>(0x8924000Fu);
inline constexpr i32 E_FAIL = static_cast<i32>(0x80004005u);

struct Guid {
  u32 d1;
  u32 d2;
  u32 d3;
  u8 d4[8];
  bool operator==(const Guid& o) const noexcept {
    return d1 == o.d1 && d2 == o.d2 && d3 == o.d3 && std::memcmp(d4, o.d4, 8) == 0;
  }
  [[nodiscard]] std::string text() const;
};

struct QueueDesc {
  u64 source_type;
  u16 capacity;
  i8 priority;
  u8 pad[5];
  usize name;
};
static_assert(sizeof(QueueDesc) == 0x18);
[[nodiscard]] std::optional<QueueDesc> queue_desc_read(const void* p) noexcept;
QueueDesc queue_desc_from_bytes(const u8* b) noexcept;
[[nodiscard]] std::string queue_desc_text(const QueueDesc& d);

struct QueueDesc1 {
  QueueDesc head;
  u64 options;
};
static_assert(sizeof(QueueDesc1) == 0x20);
[[nodiscard]] std::optional<QueueDesc1> queue_desc1_read(const void* p) noexcept;
QueueDesc1 queue_desc1_from_bytes(const u8* b) noexcept;
[[nodiscard]] std::string queue_desc1_text(const QueueDesc1& d);

struct DestUnion {
  usize ptr;
  u16 page_offset;
  u8 pad[6];
};

struct ConsoleRequest {
  u64 options;
  DestUnion dest;
  u32 dest_size;
  u32 pad0;
  usize file;
  u64 file_offset;
  u32 source_size;
  u32 intermediate;
  u64 tag;
  usize name;
  [[nodiscard]] u64 source_type() const noexcept { return (options >> 22) & 1u; }
};
static_assert(sizeof(ConsoleRequest) == 0x48);
static_assert(offsetof(ConsoleRequest, options) == 0x00);
static_assert(offsetof(ConsoleRequest, dest) == 0x08);
static_assert(offsetof(ConsoleRequest, dest_size) == 0x18);
static_assert(offsetof(ConsoleRequest, file) == 0x20);
static_assert(offsetof(ConsoleRequest, file_offset) == 0x28);
static_assert(offsetof(ConsoleRequest, source_size) == 0x30);
static_assert(offsetof(ConsoleRequest, intermediate) == 0x34);
static_assert(offsetof(ConsoleRequest, tag) == 0x38);
static_assert(offsetof(ConsoleRequest, name) == 0x40);
ConsoleRequest console_request_from_bytes(const u8* b) noexcept;
[[nodiscard]] std::optional<ConsoleRequest> console_request_read(const void* p) noexcept;
[[nodiscard]] std::string console_request_text(const ConsoleRequest& r);

struct StatusVtbl {
  void* slots[5];
};
struct StatusArray {
  const StatusVtbl* vtbl;
  std::atomic<u32> refs;
  u32 capacity;
  std::atomic<i32>* entries; // [capacity]
  void set(u32 index, i32 hr) noexcept;
};
StatusArray* status_array_create(u32 capacity);
void signal_fence(void* fence, u64 value) noexcept;
inline constexpr usize FENCE_SIGNAL_SLOT = 10;
} // namespace proxy::cred

extern "C" proxy::cred::i32 rtc_typed_dstorage_get_factory(const proxy::cred::Guid* iid, void** out);
