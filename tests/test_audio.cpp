// R2: mirror of the Rust unit tests in typed_xapu.rs (oracle behavior).
#include "tests/check.h"

#include "proxy/handlers/audio_x.h"

#include <cstring>

using namespace proxy::xapu;

namespace {
Connection dummy_conn_with_tail() {
  Connection c;
  c.base = 0x10000;
  c.base_len = 0x1000;
  c.event = 0;
  c.options = 0;
  c.process_type = 1;
  c.max_streams = 1;
  c.max_queued = 1;
  c.max_frame_out = 0;
  c.tail = 0x11000;
  c.tail_len = BRIDGE_TAIL;
  c.tail_cursor = 0;
  return c;
}
u64 le64_at(const u8* p) {
  u64 v;
  std::memcpy(&v, p, 8);
  return v;
}
u32 le32_at(const u8* p) {
  u32 v;
  std::memcpy(&v, p, 4);
  return v;
}
} // namespace

#pragma warning(push)
#pragma warning(disable : 4127)
TEST(audio_connect_layout_offsets_match_the_header) {
  CHECK(CONNECT_INPUT_BYTES == 6 * 4);
  CHECK(INPUT_BASE_DATA_LENGTH == 12);
  CHECK(INPUT_OPTIONS == 20);
  CHECK(CONNECT_OUTPUT_BYTES == 16);
  CHECK(round_page(1) == 0x1000);
  CHECK(round_page(0x1000) == 0x1000);
  CHECK(round_page(0x1001) == 2 * 0x1000);
}

TEST(audio_layouts_match_mf_x_xapu_h) {
  CHECK(CMD_ID_BYTES == 24);
  CHECK(ACTIVATE_BYTES == 24 + 4 + 4 + 8 + 4 + 4 + 8);
  CHECK(PROCESS_BYTES == 24 + 4 + 4 + 4 + 4 + 4 + 8 + 4 + 8);
  CHECK(RESULT_BYTES == 24 + 4 + 8 + 8 + 4 + 4 + 4 + 8 + 4 + 4 + 8);
}
#pragma warning(pop)

TEST(audio_result_echoes_context_and_pointers) {
  u8 id[CMD_ID_BYTES]{};
  const u64 ctx = 0xDEADBEEF12345678ull;
  std::memcpy(id + 16, &ctx, 8);
  const auto r = echo_only_result(id);
  CHECK(std::memcmp(r.data() + 16, &ctx, 8) == 0);
}

TEST(audio_in_base_rejects_outside_and_null) {
  const Connection c = dummy_conn_with_tail();
  CHECK(in_base(c, 0x10000, 0x100));
  CHECK(!in_base(c, 0, 0x100));
  CHECK(!in_base(c, 0x11000, 0x100));
}

TEST(audio_synth_pointers_nonzero_and_inside_tail) {
  Connection c = dummy_conn_with_tail();
  const auto r = synth_result(c);
  const u64 out = le64_at(r.data() + 56);
  const u64 inp = le64_at(r.data() + 72);
  CHECK(out != 0);
  CHECK(inp != 0);
  CHECK(out >= c.tail && out + BRIDGE_SLICE <= c.tail + c.tail_len);
  CHECK(le32_at(r.data() + 44) == 0);
}

TEST(audio_tail_never_overlaps_title_base_data) {
  const Connection c = dummy_conn_with_tail();
  CHECK(c.tail >= c.base + c.base_len);
}
