#pragma once
#include "core/base.h"

#include <cstdio>
#include <vector>

namespace check {
struct Case {
  const char* name;
  void (*fn)();
};

std::vector<Case>& cases();
inline int failures = 0;

struct Reg {
  Reg(const char* name, void (*fn)()) { cases().push_back({name, fn}); }
};
} // namespace check

#define TEST(name)                                 \
  static void name();                              \
  static ::check::Reg reg_##name(#name, &name);    \
  static void name()

#define CHECK(cond)                                                        \
  do {                                                                     \
    if (!(cond)) {                                                         \
      std::printf("  FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);        \
      ++::check::failures;                                                 \
    }                                                                      \
  } while (0)
