#include "getCurrentExePath.h"

#include <filesystem>
#include <limits>
#include <string>
#include <stdexcept>

#include <Windows.h>
// QueryFullProcessImageNameW
// GetCurrentProcess

std::filesystem::path getCurrentExePath() {
  DWORD path_size = (std::numeric_limits<int16_t>::max)();
  std::wstring path_str(path_size, L'\0');

  if (!QueryFullProcessImageNameW(GetCurrentProcess(), 0, path_str.data(), &path_size)) {
    throw std::runtime_error("Failed to get current executable path");
  };

  return std::filesystem::canonical(std::move(path_str)).lexically_normal();
};