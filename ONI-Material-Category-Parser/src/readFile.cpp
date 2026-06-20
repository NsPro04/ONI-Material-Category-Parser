#include "readFile.h"

#include <fstream>

std::string readFile(const std::filesystem::path &filename) {
  const size_t file_size = std::filesystem::file_size(filename);

  std::string file_data(file_size, '\0');

  std::ifstream(filename, std::ios::binary).read(file_data.data(), file_size);

  return file_data;
}