#include "core/config.h"
#include "loader/inject.h"

#include <windows.h>

#include <cstdio>
#include <iterator>

int wmain(int argc, wchar_t** argv) {
  const wchar_t* argument = argc > 1 ? argv[1] : L"config/layer.toml";
  wchar_t absolute[2048] = {};
  const DWORD n = GetFullPathNameW(argument, static_cast<DWORD>(std::size(absolute)), absolute, nullptr);
  if (n == 0 || n >= std::size(absolute)) {
    std::fprintf(stderr, "bridge_launcher: config path is missing or too long\n");
    return 2;
  }
  const auto config = core::Config::load(absolute);
  if (!config) {
    std::fprintf(stderr, "bridge_launcher: config %ls: cannot read\n", absolute);
    return 2;
  }
  return loader::launch(*config, absolute);
}
