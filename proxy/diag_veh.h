#pragma once

namespace proxy::diagveh {
// R2 scaffold: the VEH/UEF port replaces this no-op body in the diag_veh
// increment (Rust oracle: proxy/crates/rtc-proxy/src/diag_veh.rs).
void install() noexcept;
} // namespace proxy::diagveh
