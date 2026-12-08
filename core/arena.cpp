#include "core/arena.h"

#include <cstdlib>

namespace core {
namespace {
struct Chunk {
  Chunk* prev;
  usize size;
};
static_assert(sizeof(Chunk) % alignof(std::max_align_t) == 0);

Chunk* as_chunk(void* p) noexcept { return static_cast<Chunk*>(p); }
} // namespace

Arena::Arena(usize chunk) noexcept : chunk_bytes_(chunk < 64 ? 64 : chunk) {}

Arena::~Arena() { release(); }

void* Arena::alloc(usize bytes, usize align) noexcept {
  if (align == 0 || (align & (align - 1)) != 0) return nullptr;
  if (bytes == 0) bytes = 1;

  Chunk* head = as_chunk(head_);
  usize base = head != nullptr ? reinterpret_cast<usize>(head + 1) : 0;
  usize p = align_up(base + used_, align);
  if (head == nullptr || p + bytes > base + head->size) {
    const usize need = bytes + align;
    const usize size = need > chunk_bytes_ ? need : chunk_bytes_;
    void* mem = std::malloc(sizeof(Chunk) + size);
    if (mem == nullptr) return nullptr;
    head = static_cast<Chunk*>(mem);
    head->prev = as_chunk(head_);
    head->size = size;
    head_ = head;
    base = reinterpret_cast<usize>(head + 1);
    p = align_up(base, align);
  }
  used_ = p + bytes - base;
  return reinterpret_cast<void*>(p);
}

void Arena::rewind(Mark m) noexcept {
  // m.chunk == nullptr means "empty arena": release everything.
  while (head_ != m.chunk) {
    Chunk* head = as_chunk(head_);
    Chunk* prev = head->prev;
    std::free(head);
    head_ = prev;
  }
  used_ = head_ != nullptr ? m.used : 0;
}

void Arena::reset() noexcept {
  release();
  used_ = 0;
}

void Arena::release() noexcept {
  while (head_ != nullptr) {
    Chunk* head = as_chunk(head_);
    Chunk* prev = head->prev;
    std::free(head);
    head_ = prev;
  }
}

namespace {
thread_local u32 g_guard_depth = 0;
thread_local u64 g_allocs_under_guard = 0;
} // namespace

NoAllocScope::NoAllocScope() noexcept { ++g_guard_depth; }
NoAllocScope::~NoAllocScope() { --g_guard_depth; }

u64 allocs_under_guard() noexcept { return g_allocs_under_guard; }

void note_alloc_under_guard() noexcept {
  if (g_guard_depth != 0) ++g_allocs_under_guard;
}
} // namespace core
