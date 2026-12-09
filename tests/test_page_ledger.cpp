// R2: mirror of the Rust unit tests in page_ledger.rs (oracle behavior).
#include "tests/check.h"

#include "proxy/page_ledger.h"

#include <string>

using namespace proxy::page_ledger;

TEST(page_ledger_checksum_separates_same_length_different_numbers) {
  const usize a[3] = {1, 2, 3};
  const usize b[3] = {1, 2, 4};
  const usize z[3] = {0, 0, 0};
  CHECK(checksum(a, 3) == checksum(a, 3));
  CHECK(checksum(a, 3) != checksum(b, 3));
  CHECK(checksum(a, 3) != checksum(z, 3));
  CHECK(checksum(a, 0) == 0xcbf29ce484222325ull);
}

TEST(page_ledger_site_names_are_stable) {
  CHECK(std::string(site_name(SITE_ALLOC)) == "alloc");
  CHECK(std::string(site_name(SITE_SCATTER)) == "scatter");
  CHECK(std::string(site_name(99)) == "?");
}
