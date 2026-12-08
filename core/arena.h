#pragma once
#include "core/base.h"

#include <new>
#include <type_traits>
#include <utility>

namespace core {
// Bump arena for wrapper objects and per-frame structures: no per-object new,
// no destructors (only trivially destructible types go in).
class Arena {
 public:
  explicit Arena(usize chunk = 64 << 10) noexcept;
  ~Arena();
  Arena(const Arena&) = delete;
  Arena& operator=(const Arena&) = delete;

  [[nodiscard]] void* alloc(usize bytes, usize align = alignof(std::max_align_t)) noexcept;
  template <class T, class... A>
  [[nodiscard]] T* make(A&&... a) noexcept {
    static_assert(std::is_trivially_destructible_v<T>);
    return std::construct_at(static_cast<T*>(alloc(sizeof(T), alignof(T))),
                             std::forward<A>(a)...);
  }

  struct Mark {
    void* chunk;
    usize used;
  };
  [[nodiscard]] Mark mark() const noexcept { return {head_, used_}; }
  void rewind(Mark m) noexcept;
  void reset() noexcept;

 private:
  void release() noexcept;
  void* head_ = nullptr;
  usize used_ = 0;
  usize chunk_bytes_;
};

// Zero-alloc gate: guarded global operator new (core/alloc_guard.cpp) bumps a
// per-thread counter only while a NoAllocScope is live. A hot path that
// allocates must fail its test, not merely be frowned upon.
struct NoAllocScope {
  NoAllocScope() noexcept;
  ~NoAllocScope();
  NoAllocScope(const NoAllocScope&) = delete;
  NoAllocScope& operator=(const NoAllocScope&) = delete;
};

[[nodiscard]] u64 allocs_under_guard() noexcept;
void note_alloc_under_guard() noexcept;
} // namespace core
