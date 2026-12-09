#pragma once
#include "core/base.h"

#include "proxy/guid.h"

#include <atomic>
#include <array>
#include <string>

namespace proxy::heapwrap {
using core::i32;
using core::u32;
using core::u64;
using core::usize;

struct HeapWrap {
  const usize* vtbl;
  void* real;
  std::atomic<u32> refs;
  std::atomic<u32> freed;
  u64 magic;
  usize start;
  std::array<u32, 4> desc;
};
inline constexpr u64 HEAP_MAGIC = 0x5254484541505753ULL;

[[nodiscard]] void* unwrap(void* p) noexcept;
usize heap_get_cpu_handle(void* this_) noexcept;
usize heap_get_gpu_handle(void* this_) noexcept;
void* wrap(void* real);
[[nodiscard]] std::string caller_desc();
void* wrap_console(void* real, usize start, const std::array<u32, 4>& desc);
i32 heap_query_interface(void* this_, const Guid* riid, void** out);
} // namespace proxy::heapwrap
