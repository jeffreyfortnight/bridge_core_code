#pragma once
#include "core/base.h"

#include "proxy/typed_alloc_xmem.h"

#include <optional>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

namespace proxy::xmem_phys {
using core::i32;
using core::u8;
using core::u32;
using core::u64;
using core::usize;

inline constexpr usize PREVIEW_MAX = 8;

[[nodiscard]] std::optional<std::pair<xmem::Region, usize>> find_region(usize va,
                                                                         const std::vector<xmem::Region>& regions);
[[nodiscard]] std::string describe_region(usize va, const std::vector<xmem::Region>& regions);
[[nodiscard]] std::vector<usize> read_all_words(usize ptr, usize count);
[[nodiscard]] std::string preview_words(const std::vector<usize>& words, usize total);
[[nodiscard]] std::vector<usize> read_words(usize ptr, usize count, usize max);
[[nodiscard]] std::pair<i32, u32> fail_outcome() noexcept;
// Test mirror of the Rust in-module race_spans test.
[[nodiscard]] std::vector<std::tuple<usize, usize, usize>> race_spans_for_test(const std::vector<usize>& vas);
} // namespace proxy::xmem_phys

extern "C" proxy::xmem_phys::i32 rtc_typed_xmem_map_physical_pages(void* va, proxy::xmem_phys::usize n,
                                                                  const proxy::xmem_phys::usize* page_array);
extern "C" proxy::xmem_phys::i32 rtc_typed_xmem_map_physical_pages_scatter(void** va_array,
                                                                          proxy::xmem_phys::usize n,
                                                                          const proxy::xmem_phys::usize* page_array);
extern "C" proxy::xmem_phys::i32 rtc_typed_xmem_allocate_physical_pages(proxy::xmem_phys::u64 xmem_flags,
                                                                        proxy::xmem_phys::usize* number_of_pages,
                                                                        proxy::xmem_phys::usize* page_array);
extern "C" proxy::xmem_phys::i32 rtc_typed_xmem_transfer_memory(proxy::xmem_phys::u32 transfer_type,
                                                                proxy::xmem_phys::usize transfer_size);
