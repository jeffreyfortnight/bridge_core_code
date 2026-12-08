// Guarded global operator new/delete: the only allocation counter the zero-alloc
// gate trusts. std::vector/std::string growth is caught here without touching
// call sites. Memory comes from the CRT allocator, so delete stays symmetric.
#include "core/arena.h"

#include <cstdlib>
#include <malloc.h>
#include <new>

namespace {
void* alloc_counted(std::size_t bytes) {
  void* p = std::malloc(bytes == 0 ? 1 : bytes);
  if (p == nullptr) throw std::bad_alloc();
  core::note_alloc_under_guard();
  return p;
}

void* alloc_counted_nothrow(std::size_t bytes) noexcept {
  void* p = std::malloc(bytes == 0 ? 1 : bytes);
  if (p != nullptr) core::note_alloc_under_guard();
  return p;
}

void* alloc_aligned_counted(std::size_t bytes, std::size_t align) {
  void* p = _aligned_malloc(bytes == 0 ? 1 : bytes, align);
  if (p == nullptr) throw std::bad_alloc();
  core::note_alloc_under_guard();
  return p;
}

void* alloc_aligned_counted_nothrow(std::size_t bytes, std::size_t align) noexcept {
  void* p = _aligned_malloc(bytes == 0 ? 1 : bytes, align);
  if (p != nullptr) core::note_alloc_under_guard();
  return p;
}
} // namespace

void* operator new(std::size_t n) { return alloc_counted(n); }
void* operator new[](std::size_t n) { return alloc_counted(n); }
void* operator new(std::size_t n, const std::nothrow_t&) noexcept { return alloc_counted_nothrow(n); }
void* operator new[](std::size_t n, const std::nothrow_t&) noexcept { return alloc_counted_nothrow(n); }
void* operator new(std::size_t n, std::align_val_t a) {
  return alloc_aligned_counted(n, static_cast<std::size_t>(a));
}
void* operator new[](std::size_t n, std::align_val_t a) {
  return alloc_aligned_counted(n, static_cast<std::size_t>(a));
}
void* operator new(std::size_t n, std::align_val_t a, const std::nothrow_t&) noexcept {
  return alloc_aligned_counted_nothrow(n, static_cast<std::size_t>(a));
}
void* operator new[](std::size_t n, std::align_val_t a, const std::nothrow_t&) noexcept {
  return alloc_aligned_counted_nothrow(n, static_cast<std::size_t>(a));
}

void operator delete(void* p) noexcept { std::free(p); }
void operator delete[](void* p) noexcept { std::free(p); }
void operator delete(void* p, std::size_t) noexcept { std::free(p); }
void operator delete[](void* p, std::size_t) noexcept { std::free(p); }
void operator delete(void* p, const std::nothrow_t&) noexcept { std::free(p); }
void operator delete[](void* p, const std::nothrow_t&) noexcept { std::free(p); }
void operator delete(void* p, std::align_val_t) noexcept { _aligned_free(p); }
void operator delete[](void* p, std::align_val_t) noexcept { _aligned_free(p); }
void operator delete(void* p, std::size_t, std::align_val_t) noexcept { _aligned_free(p); }
void operator delete[](void* p, std::size_t, std::align_val_t) noexcept { _aligned_free(p); }
void operator delete(void* p, std::align_val_t, const std::nothrow_t&) noexcept { _aligned_free(p); }
void operator delete[](void* p, std::align_val_t, const std::nothrow_t&) noexcept { _aligned_free(p); }
