#pragma once
#include "core/base.h"

namespace proxy::null_ring {
using core::i32;
using core::u32;
using core::u64;
using core::usize;

void note(u32 slot, i32 hr, usize out);
void dump_last(const char* tag);
} // namespace proxy::null_ring
