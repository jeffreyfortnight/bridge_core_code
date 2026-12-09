// R2: mirror of the Rust unit tests in runtime.rs (oracle behavior).
#include "tests/check.h"

#include "proxy/runtime.h"

using namespace proxy::runtime;

TEST(runtime_forward_is_opt_in_only) {
  CHECK(!forward_flag_accepts(std::nullopt));
  CHECK(!forward_flag_accepts(""));
  CHECK(!forward_flag_accepts("0"));
  CHECK(!forward_flag_accepts("true"));
  CHECK(!forward_flag_accepts("yes"));
  CHECK(forward_flag_accepts("1"));
  CHECK(forward_flag_accepts(" 1 "));
}

TEST(runtime_override_directory_wins_and_trailing_separators_are_trimmed) {
  const auto d = trace_dir(std::string("D:\\traces\\"), std::string("C:\\Users\\x\\AppData\\Local"));
  CHECK(d && *d == "D:\\traces");
}

TEST(runtime_quoted_override_is_unquoted) {
  const auto d = trace_dir(std::string("\"D:\\a b\""), std::nullopt);
  CHECK(d && *d == "D:\\a b");
}

TEST(runtime_blank_override_falls_back_to_local_appdata) {
  const auto d = trace_dir(std::string("   "), std::string("C:\\Users\\x\\AppData\\Local"));
  CHECK(d && *d == "C:\\Users\\x\\AppData\\Local\\rtc\\logs");
}

TEST(runtime_no_directory_means_trace_off) {
  CHECK(!trace_dir(std::nullopt, std::nullopt));
  CHECK(!trace_dir(std::string(""), std::string("")));
  CHECK(!trace_dir(std::nullopt, std::string("  ")));
}

TEST(runtime_trace_path_is_one_file_per_module) {
  CHECK(trace_path("D:\\traces\\", "gfx_x") == "D:\\traces\\proxy-gfx_x.log");
  CHECK(trace_path("D:\\traces", "alloc_shim") == "D:\\traces\\proxy-alloc_shim.log");
}

TEST(runtime_sanitize_upcases_alnum_only) {
  CHECK(sanitize_byte('a') == 'A');
  CHECK(sanitize_byte('Z') == 'Z');
  CHECK(sanitize_byte('1') == '1');
  CHECK(sanitize_byte('_') == '_');
  CHECK(sanitize_byte('-') == '_');
  CHECK(sanitize_byte('/') == '_');
}

TEST(runtime_parse_ret_value_mirrors_env_override) {
  const auto arg0 = parse_ret_value("arg0");
  CHECK(arg0 && arg0->first == proxy::RET_ARG0 && arg0->second == 0);
  for (const char* s : {"zero", "FALSE", "null"}) {
    const auto v = parse_ret_value(s);
    CHECK(v && v->first == proxy::RET_CONST && v->second == 0);
  }
  const auto t = parse_ret_value("true");
  CHECK(t && t->first == proxy::RET_CONST && t->second == 1);
  const auto hex = parse_ret_value("0x80004001");
  CHECK(hex && hex->second == 0x80004001ULL);
  const auto neg = parse_ret_value("-1");
  CHECK(neg && neg->second == ~0ULL);
  const auto dec = parse_ret_value(" 42 ");
  CHECK(dec && dec->second == 42);
  CHECK(!parse_ret_value("garbage"));
  CHECK(!parse_ret_value(""));
  CHECK(!parse_ret_value("12x"));
}
