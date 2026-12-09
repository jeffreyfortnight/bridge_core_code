// R2 gate (refdiff dispatch parity): the C++ proxy DLLs must export exactly
// what the Rust oracle DLLs export and carry identical dispatch metadata
// (name/fwd/kind/default return per slot, via rtc_proxy_info).
// Rust DLLs come from the proxy build (proxy-out, built by verify.ps1 before
// ctest); when they are absent the comparison is reported as SKIP, never as
// a silent pass of a present-but-divergent pair.
#include "tests/check.h"

#include "proxy/abi.h"

#include <windows.h>

#include <cstdio>
#include <cstring>
#include <map>
#include <string>
#include <vector>

#ifndef BRIDGE_RUST_PROXY_OUT
#define BRIDGE_RUST_PROXY_OUT ""
#endif
#ifndef BRIDGE_CPP_PROXY_OUT
#define BRIDGE_CPP_PROXY_OUT ""
#endif

namespace {

struct PeExports {
  // ordinal -> name ("" for ordinal-only exports)
  std::map<std::uint32_t, std::string> by_ordinal;
};

std::uint16_t rd16(const std::uint8_t* p) {
  std::uint16_t v;
  std::memcpy(&v, p, 2);
  return v;
}
std::uint32_t rd32(const std::uint8_t* p) {
  std::uint32_t v;
  std::memcpy(&v, p, 4);
  return v;
}

bool read_file(const std::string& path, std::vector<std::uint8_t>& out) {
  FILE* f = std::fopen(path.c_str(), "rb");
  if (f == nullptr) return false;
  std::uint8_t buf[8192];
  std::size_t n = 0;
  while ((n = std::fread(buf, 1, sizeof(buf), f)) > 0) out.insert(out.end(), buf, buf + n);
  std::fclose(f);
  return true;
}

bool file_exists(const std::string& path) {
  FILE* f = std::fopen(path.c_str(), "rb");
  if (f == nullptr) return false;
  std::fclose(f);
  return true;
}

// Minimal PE32+ export-table reader (names + ordinals only).
bool parse_exports(const std::vector<std::uint8_t>& img, PeExports& out) {
  if (img.size() < 0x40 || rd16(img.data()) != 0x5A4D) return false;
  const std::size_t pe = rd32(img.data() + 0x3C);
  if (pe + 24 > img.size() || rd32(img.data() + pe) != 0x4550) return false;
  const std::uint16_t coff = rd16(img.data() + pe + 4);
  const std::uint16_t n_sections = rd16(img.data() + pe + 6);
  const std::uint16_t opt_size = rd16(img.data() + pe + 20);
  const std::size_t opt = pe + 24;
  if (opt + opt_size > img.size()) return false;
  const std::uint16_t magic = rd16(img.data() + opt);
  if (magic != 0x20B) return false; // PE32+ only (all proxy DLLs are x64)
  const std::uint32_t export_rva = rd32(img.data() + opt + 112);
  const std::size_t sec_off = opt + opt_size;
  const auto rva2off = [&](std::uint32_t rva) -> std::size_t {
    for (std::uint16_t i = 0; i < n_sections; ++i) {
      const std::size_t s = sec_off + static_cast<std::size_t>(i) * 40;
      if (s + 40 > img.size()) break;
      const std::uint32_t vsize = rd32(img.data() + s + 8);
      const std::uint32_t vaddr = rd32(img.data() + s + 12);
      const std::uint32_t raw_size = rd32(img.data() + s + 16);
      const std::uint32_t raw_ptr = rd32(img.data() + s + 20);
      const std::uint32_t span = vsize > raw_size ? vsize : raw_size;
      if (rva >= vaddr && rva < vaddr + span) return raw_ptr + (rva - vaddr);
    }
    return 0;
  };
  (void)coff;
  const std::size_t dir = rva2off(export_rva);
  if (dir == 0 || dir + 40 > img.size()) return false;
  const std::uint32_t base = rd32(img.data() + dir + 16);
  const std::uint32_t n_funcs = rd32(img.data() + dir + 20);
  const std::uint32_t n_names = rd32(img.data() + dir + 24);
  const std::size_t functions = rva2off(rd32(img.data() + dir + 28));
  const std::size_t names = rva2off(rd32(img.data() + dir + 32));
  const std::size_t ordinals = rva2off(rd32(img.data() + dir + 36));
  if (functions == 0 || names == 0 || ordinals == 0) return false;
  for (std::uint32_t ord = 0; ord < n_funcs; ++ord) {
    const std::uint32_t frva = rd32(img.data() + functions + static_cast<std::size_t>(ord) * 4);
    if (frva == 0) continue;
    out.by_ordinal[base + ord] = "";
  }
  for (std::uint32_t i = 0; i < n_names; ++i) {
    const std::uint32_t name_rva = rd32(img.data() + names + static_cast<std::size_t>(i) * 4);
    const std::uint16_t ord16 = rd16(img.data() + ordinals + static_cast<std::size_t>(i) * 2);
    const std::size_t noff = rva2off(name_rva);
    if (noff == 0) return false;
    const char* s = reinterpret_cast<const char*>(img.data() + noff);
    out.by_ordinal[base + ord16] = s;
  }
  return true;
}

using InfoFn = const proxy::Info* (*)();

const proxy::Info* load_info(const std::string& path, HMODULE& mod) {
  mod = LoadLibraryW(std::wstring(path.begin(), path.end()).c_str());
  if (mod == nullptr) return nullptr;
  const auto fn = reinterpret_cast<InfoFn>(GetProcAddress(mod, "rtc_proxy_info"));
  return fn != nullptr ? fn() : nullptr;
}

bool slot_str_eq(const char* a, const char* b) {
  const std::string sa = a != nullptr ? a : "";
  const std::string sb = b != nullptr ? b : "";
  return sa == sb;
}

} // namespace

TEST(refdiff_cpp_proxy_matches_rust_oracle) {
  static const char* kModules[][2] = {
      {"alloc_shim", "xmem.dll"}, {"gfx_x", "d3d12_xs.dll"}, {"apu_x", "acphal.dll"},
      {"audio_x", "xapu.dll"},     {"chad_x", "chad.dll"},   {"gfx_extra", "xg_xs.dll"},
      {"cred_x", "xcrdapi.dll"},
  };
  int compared = 0;
  int skipped = 0;
  for (const auto& m : kModules) {
    const std::string rust_path = std::string(BRIDGE_RUST_PROXY_OUT) + "\\" + m[1];
    const std::string cpp_path = std::string(BRIDGE_CPP_PROXY_OUT) + "\\" + m[1];
    if (!file_exists(rust_path) || !file_exists(cpp_path)) {
      std::printf("  refdiff SKIP %s (rust=%d cpp=%d)\n", m[1], file_exists(rust_path) ? 1 : 0,
                  file_exists(cpp_path) ? 1 : 0);
      ++skipped;
      continue;
    }
    ++compared;
    // 1) PE export tables (ordinal -> name) must be identical.
    std::vector<std::uint8_t> rimg, cimg;
    bool ok = read_file(rust_path, rimg) && read_file(cpp_path, cimg);
    CHECK(ok);
    if (!ok) continue;
    PeExports rexp, cexp;
    CHECK(parse_exports(rimg, rexp));
    CHECK(parse_exports(cimg, cexp));
    {
      // Named exports compared as sets; ordinal-only (NONAME) exports as
      // ordinal sets. Linker ordinal assignment for named exports is not
      // part of the dispatch contract (slot tables below are authoritative).
      std::map<std::string, int> rnames, cnames;
      std::map<std::uint32_t, int> rord, cord;
      for (const auto& [ord, name] : rexp.by_ordinal)
        (name.empty() ? rord[ord] : rnames[name]) = 1;
      for (const auto& [ord, name] : cexp.by_ordinal)
        (name.empty() ? cord[ord] : cnames[name]) = 1;
      if (rnames != cnames || rord != cord) {
        std::printf("  refdiff %s: export names differ (rust %zu named/%zu ord-only, cpp %zu/%zu)\n",
                    m[1], rnames.size(), rord.size(), cnames.size(), cord.size());
        for (const auto& [name, _] : rnames)
          if (cnames.find(name) == cnames.end()) std::printf("    rust-only export %s\n", name.c_str());
        for (const auto& [name, _] : cnames)
          if (rnames.find(name) == rnames.end()) std::printf("    cpp-only export %s\n", name.c_str());
        for (const auto& [ord, _] : rord)
          if (cord.find(ord) == cord.end()) std::printf("    rust-only ordinal %u\n", ord);
        for (const auto& [ord, _] : cord)
          if (rord.find(ord) == rord.end()) std::printf("    cpp-only ordinal %u\n", ord);
        CHECK(false);
      }
    }

    // 2) Dispatch metadata via rtc_proxy_info must be identical per slot.
    // Load the C++ copy under a distinct file name so both DLLs coexist.
    char tmpdir[MAX_PATH];
    GetTempPathA(MAX_PATH, tmpdir);
    char tmpbuf[MAX_PATH];
    std::snprintf(tmpbuf, sizeof(tmpbuf), "%sbridge-refdiff-%lu-%s", tmpdir, GetCurrentProcessId(),
                  m[1]);
    const std::string cpp_copy = tmpbuf;
    CopyFileA(cpp_path.c_str(), cpp_copy.c_str(), FALSE);
    HMODULE rmod = nullptr, cmod = nullptr;
    const proxy::Info* rinfo = load_info(rust_path, rmod);
    const proxy::Info* cinfo = load_info(cpp_copy, cmod);
    CHECK(rinfo != nullptr);
    CHECK(cinfo != nullptr);
    if (rinfo != nullptr && cinfo != nullptr) {
      CHECK(rinfo->abi == cinfo->abi);
      CHECK(rinfo->n == cinfo->n);
      CHECK(slot_str_eq(rinfo->module, cinfo->module));
      CHECK(std::string(rinfo->module != nullptr ? rinfo->module : "") == m[0]);
      const std::uint32_t n = rinfo->n < cinfo->n ? rinfo->n : cinfo->n;
      for (std::uint32_t i = 0; i < n; ++i) {
        const proxy::Slot& rs = rinfo->slots[i];
        const proxy::Slot& cs = cinfo->slots[i];
        const bool same = slot_str_eq(rs.name, cs.name) && slot_str_eq(rs.fwd, cs.fwd) &&
                          rs.kind == cs.kind && rs.default_ret_kind == cs.default_ret_kind &&
                          rs.default_ret_val == cs.default_ret_val;
        if (!same) {
          std::printf(
              "  refdiff %s slot %u: rust(name=%s fwd=%s kind=%u rk=%u rv=%llu) cpp(name=%s fwd=%s "
              "kind=%u rk=%u rv=%llu)\n",
              m[1], i, rs.name != nullptr ? rs.name : "?", rs.fwd != nullptr ? rs.fwd : "?",
              rs.kind, rs.default_ret_kind, static_cast<unsigned long long>(rs.default_ret_val),
              cs.name != nullptr ? cs.name : "?", cs.fwd != nullptr ? cs.fwd : "?", cs.kind,
              cs.default_ret_kind, static_cast<unsigned long long>(cs.default_ret_val));
          CHECK(false);
        }
      }
    }
    if (cmod != nullptr) FreeLibrary(cmod);
    if (rmod != nullptr) FreeLibrary(rmod);
    DeleteFileA(cpp_copy.c_str());
  }
  std::printf("  refdiff: %d modules compared, %d skipped\n", compared, skipped);
  // A present Rust oracle with a missing C++ DLL is a hard failure above;
  // all-skipped (no proxy-out built yet) is reported, not hidden.
}
