// R2: C++ port of the build.rs codegen in proxy/crates/rtc-proxy.
// Usage: bridge_proxy_codegen <exports.txt> <out.cpp> <out.h> <out.def> <module>
// Emits the per-module dispatch table (proxy::Slot rows), stub wrappers for
// non-typed exports, the rtc_proxy_info entry point and a .def file.
// Parsing/error behavior mirrors build.rs token for token.
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <utility>
#include <vector>

namespace {

constexpr std::uint32_t kKindTyped = 0;
constexpr std::uint32_t kKindStub = 1;
constexpr std::uint32_t kKindForward = 2;
constexpr std::uint32_t kRetConst = 0;
constexpr std::uint32_t kRetArg0 = 1;

bool fail(const std::string& ctx, const std::string& msg) {
  std::fprintf(stderr, "%s: %s\n", ctx.c_str(), msg.c_str());
  return false;
}

std::string trim(std::string_view s) {
  while (!s.empty() && (s.front() == ' ' || s.front() == '\t' || s.front() == '\r' || s.front() == '\n'))
    s.remove_prefix(1);
  while (!s.empty() && (s.back() == ' ' || s.back() == '\t' || s.back() == '\r' || s.back() == '\n'))
    s.remove_suffix(1);
  return std::string(s);
}

bool starts_with(std::string_view s, std::string_view p) { return s.size() >= p.size() && s.substr(0, p.size()) == p; }

std::string sanitize(std::string_view s) {
  std::string out;
  for (char c : s) {
    const auto u = static_cast<unsigned char>(c);
    const bool alnum = (u >= '0' && u <= '9') || (u >= 'A' && u <= 'Z') || (u >= 'a' && u <= 'z');
    out.push_back(alnum ? c : '_');
  }
  return out;
}

std::string upper(std::string_view s) {
  std::string out;
  for (char c : s) {
    const auto u = static_cast<unsigned char>(c);
    out.push_back(u >= 'a' && u <= 'z' ? static_cast<char>(u - 'a' + 'A') : c);
  }
  return out;
}

bool parse_ret(const std::string& s, const std::string& ctx, std::pair<std::uint32_t, std::uint64_t>& out) {
  if (s == "zero" || s == "null" || s == "false" || s == "void") {
    out = {kRetConst, 0};
    return true;
  }
  if (s == "true") {
    out = {kRetConst, 1};
    return true;
  }
  if (s == "arg0") {
    out = {kRetArg0, 0};
    return true;
  }
  if (s == "hr_notimpl") {
    out = {kRetConst, 0x80004001ULL};
    return true;
  }
  if (s == "hr_fail") {
    out = {kRetConst, 0x80004005ULL};
    return true;
  }
  char* end = nullptr;
  unsigned long long v = 0;
  if (starts_with(s, "0x")) {
    v = std::strtoull(s.c_str() + 2, &end, 16);
  } else if (!s.empty() && s[0] == '-') {
    v = static_cast<unsigned long long>(std::strtoll(s.c_str(), &end, 10));
  } else {
    v = std::strtoull(s.c_str(), &end, 10);
  }
  if (end == s.c_str() || (end != nullptr && *end != '\0')) {
    fail(ctx, "bad ret value `" + s + "`");
    return false;
  }
  out = {kRetConst, static_cast<std::uint64_t>(v)};
  return true;
}

struct Export {
  bool has_name = false;
  std::string name;
  bool has_ordinal = false;
  std::uint32_t ordinal = 0;
  bool has_typed = false;
  std::string typed;
  std::string fwd;
  bool has_ret = false;
  std::pair<std::uint32_t, std::uint64_t> ret{0, 0};
};

std::vector<std::string> split_ws(const std::string& line) {
  std::vector<std::string> out;
  std::string cur;
  for (char c : line) {
    if (c == ' ' || c == '\t' || c == '\r') {
      if (!cur.empty()) {
        out.push_back(cur);
        cur.clear();
      }
    } else {
      cur.push_back(c);
    }
  }
  if (!cur.empty()) out.push_back(cur);
  return out;
}

std::string escape_cstr(std::string_view s) {
  std::string out;
  for (char c : s) {
    if (c == '"' || c == '\\') out.push_back('\\');
    out.push_back(c);
  }
  return out;
}

bool write_file(const char* path, const std::string& text) {
  FILE* f = std::fopen(path, "wb");
  if (f == nullptr) return false;
  const bool ok = std::fwrite(text.data(), 1, text.size(), f) == text.size();
  std::fclose(f);
  return ok;
}

} // namespace

int main(int argc, char** argv) {
  if (argc != 6) {
    std::fprintf(stderr,
                 "usage: bridge_proxy_codegen <exports.txt> <out.cpp> <out.h> <out.def> <module>\n");
    return 2;
  }
  const char* exports_path = argv[1];
  const char* out_cpp = argv[2];
  const char* out_h = argv[3];
  const char* out_def = argv[4];
  const std::string alias = argv[5];
  for (char c : alias) {
    const auto u = static_cast<unsigned char>(c);
    if (!((u >= 'a' && u <= 'z') || (u >= '0' && u <= '9') || c == '_')) {
      std::fprintf(stderr, "RTC_PROXY_MODULE must match [a-z0-9_]+, got `%s`\n", alias.c_str());
      return 1;
    }
  }

  FILE* f = std::fopen(exports_path, "rb");
  if (f == nullptr) {
    std::fprintf(stderr, "bridge_proxy_codegen: cannot open %s\n", exports_path);
    return 1;
  }
  std::string text;
  char buf[8192];
  while (true) {
    const std::size_t n = std::fread(buf, 1, sizeof(buf), f);
    if (n > 0) text.append(buf, n);
    if (n < sizeof(buf)) break;
  }
  std::fclose(f);

  std::pair<std::uint32_t, std::uint64_t> default_ret{kRetConst, 0};
  std::vector<Export> list;
  std::string line;
  int lineno = 0;
  const auto handle_line = [&](const std::string& raw) -> bool {
    ++lineno;
    const std::string ctx = std::string(exports_path) + ":" + std::to_string(lineno);
    std::string code = trim(std::string_view(raw).substr(0, raw.find('#')));
    if (code.empty()) return true;
    const std::vector<std::string> toks = split_ws(code);
    if (toks.empty()) return true;
    const std::string& first = toks[0];
    if (first == "default") {
      for (std::size_t i = 1; i < toks.size(); ++i) {
        if (starts_with(toks[i], "ret=")) {
          if (!parse_ret(toks[i].substr(4), ctx, default_ret)) return false;
        } else {
          return fail(ctx, "unknown token `" + toks[i] + "` in `default`");
        }
      }
      return true;
    }
    Export e;
    if (starts_with(first, "@")) {
      char* end = nullptr;
      const long o = std::strtol(first.c_str() + 1, &end, 10);
      if (end == first.c_str() + 1 || *end != '\0') return fail(ctx, "bad ordinal `" + first + "`");
      e.has_ordinal = true;
      e.ordinal = static_cast<std::uint32_t>(o);
    } else {
      e.has_name = true;
      e.name = first;
    }
    for (std::size_t i = 1; i < toks.size(); ++i) {
      const std::string& t = toks[i];
      if (starts_with(t, "@")) {
        char* end = nullptr;
        const long o = std::strtol(t.c_str() + 1, &end, 10);
        if (end == t.c_str() + 1 || *end != '\0') return fail(ctx, "bad ordinal `" + t + "`");
        e.has_ordinal = true;
        e.ordinal = static_cast<std::uint32_t>(o);
      } else if (starts_with(t, "ret=")) {
        e.has_ret = true;
        if (!parse_ret(t.substr(4), ctx, e.ret)) return false;
      } else if (starts_with(t, "typed=")) {
        e.has_typed = true;
        e.typed = t.substr(6);
      } else if (starts_with(t, "fwd=")) {
        const std::string spec = t.substr(4);
        if (spec.find('!') == std::string::npos) return fail(ctx, "fwd must be <dll>!<function>");
        e.fwd = spec;
      } else {
        return fail(ctx, "unknown token `" + t + "`");
      }
    }
    if (e.has_typed && !e.has_name) return fail(ctx, "typed export needs a name");
    list.push_back(std::move(e));
    return true;
  };

  std::size_t pos = 0;
  while (pos <= text.size()) {
    const std::size_t nl = text.find('\n', pos);
    const std::string raw = nl == std::string::npos ? text.substr(pos) : text.substr(pos, nl - pos);
    if (!handle_line(raw)) return 1;
    if (nl == std::string::npos) break;
    pos = nl + 1;
  }
  if (list.empty()) {
    std::fprintf(stderr, "%s: no exports listed\n", exports_path);
    return 1;
  }

  const std::string gen_h_name = alias + "_generated.h";
  std::string cpp;
  cpp += "// @generated by bridge_proxy_codegen for module `" + alias + "`. Do not edit.\n";
  cpp += "#include \"proxy/abi.h\"\n#include \"proxy/runtime.h\"\n#include \"" + gen_h_name + "\"\n\n";
  cpp += "namespace {\n";
  cpp += "alignas(64) constinit proxy::Slot bridge_slots[] = {\n";
  for (const Export& e : list) {
    const std::uint32_t kind = e.has_typed ? kKindTyped : (!e.fwd.empty() ? kKindForward : kKindStub);
    const auto rk_rv = e.has_ret ? e.ret : default_ret;
    const std::string shown = e.has_name ? e.name : "#ord" + std::to_string(e.ordinal);
    char numbuf[64];
    std::snprintf(numbuf, sizeof(numbuf), "%lluULL", static_cast<unsigned long long>(rk_rv.second));
    cpp += "    {\"" + escape_cstr(shown) + "\\0\", \"" + escape_cstr(e.fwd) + "\\0\", " +
           std::to_string(kind) + ", " + std::to_string(rk_rv.first) + ", " + numbuf + "},\n";
  }
  cpp += "};\n";
  cpp += "const proxy::Info bridge_info{proxy::ABI_VERSION, " + std::to_string(list.size()) +
         ", \"" + alias + "\", bridge_slots};\n";
  cpp += "} // namespace\n\n";
  cpp += "namespace proxy::runtime {\nconst Info* info() noexcept { return &bridge_info; }\n} // namespace proxy::runtime\n\n";
  cpp += "extern \"C\" const proxy::Info* rtc_proxy_info() { return &bridge_info; }\n";
  for (std::size_t i = 0; i < list.size(); ++i) {
    if (list[i].has_typed) continue;
    cpp += "\nextern \"C\" __declspec(noinline) core::u64 rtc_x_" + std::to_string(i) +
           "(core::u64 a, core::u64 b, core::u64 c, core::u64 d) {\n"
           "  return proxy::runtime::dispatch(" +
           std::to_string(i) + ", {a, b, c, d});\n}\n";
  }

  std::string hdr;
  hdr += "// @generated by bridge_proxy_codegen for module `" + alias + "`. Do not edit.\n#pragma once\n";
  hdr += "#include \"core/base.h\"\n\nnamespace proxy::generated {\n";
  hdr += "inline constexpr core::usize SLOT_COUNT = " + std::to_string(list.size()) + ";\n";
  for (std::size_t i = 0; i < list.size(); ++i) {
    if (!list[i].has_typed) continue;
    hdr += "inline constexpr core::usize SLOT_" + upper(sanitize(list[i].typed)) + " = " +
           std::to_string(i) + ";\n";
  }
  hdr += "} // namespace proxy::generated\n";

  std::string def = "EXPORTS\n    rtc_proxy_info\n";
  // Cross-DLL contract (Rust oracle): devwrap.rs looks up
  // rtc_xmem_section_for_va in loaded modules; phys_map.rs exports it from
  // xmem.dll. Mirror it here so the C++ xmem.dll carries the same symbol.
  if (alias == "alloc_shim") def += "    rtc_xmem_section_for_va\n";
  for (std::size_t i = 0; i < list.size(); ++i) {
    const Export& e = list[i];
    std::string internal;
    if (e.has_typed) {
      internal = starts_with(e.typed, "rtc_") ? e.typed : "rtc_t_" + sanitize(e.typed);
    } else {
      internal = "rtc_x_" + std::to_string(i);
    }
    const std::string export_name =
        e.has_name ? e.name : "rtc_ord_" + std::to_string(e.ordinal);
    def += "    " + export_name + "=" + internal;
    if (e.has_ordinal) def += " @" + std::to_string(e.ordinal);
    if (!e.has_name) def += " NONAME";
    def += "\n";
    // The Rust oracle also exports every #[no_mangle] internal symbol
    // (rtc_t_*/rtc_x_* handlers); mirror that surface exactly.
    if (internal != export_name) def += "    " + internal + "\n";
  }

  if (!write_file(out_cpp, cpp) || !write_file(out_h, hdr) || !write_file(out_def, def)) {
    std::fprintf(stderr, "bridge_proxy_codegen: cannot write output for module `%s`\n", alias.c_str());
    return 1;
  }
  return 0;
}
