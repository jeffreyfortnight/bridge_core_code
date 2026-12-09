#pragma once
#include "core/base.h"

// R1: port of rtc-layer/src/crashlog.rs. Installed by the layer (not the
// launcher); the launcher target only links it so the port is testable.
namespace loader {
void install_crash() noexcept;

// "IMG+0x.." for the target image, "<module>+0x.." for a foreign module, raw
// hex otherwise. Buffer-based: the VEH path must not allocate.
char* describe_address(core::u64 address, core::u64 image_base, char* out, core::usize size) noexcept;
} // namespace loader
