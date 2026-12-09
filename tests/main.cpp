#include "tests/check.h"

namespace check {
std::vector<Case>& cases() {
  static std::vector<Case> value;
  return value;
}
} // namespace check

int main() {
  std::size_t run = 0;
  for (const auto& test : check::cases()) {
    std::printf("[ RUN  ] %s\n", test.name);
    std::fflush(stdout);
    test.fn();
    ++run;
  }
  std::printf("%zu tests, %d failures\n", run, check::failures);
  return check::failures == 0 ? 0 : 1;
}
