#include "loadPOFile.h"

#include "readFile.h"

#include <ctre-unicode.hpp>

#include <vector>
#include <stdexcept>

std::unordered_map<std::string, std::string> loadPOFile(const std::filesystem::path &filename) {
  std::vector<std::string> lines{"msgctxt", "msgid"};

  for (const auto &line : ctre::split<"\n">(readFile(filename))) {
    if (ctre::search<"msgctxt">(line)) {
      if (ctre::search<"msgctxt">(lines.back()))
        throw std::runtime_error("Unexpected msgctxt line in PO file.");

      lines.push_back(line.to_string());
      continue;
    }

    if (ctre::search<"msgid">(line)) {
      if (ctre::search<"msgid">(lines.back()))
        throw std::runtime_error("Unexpected msgid line in PO file.");

      lines.push_back(line.to_string());
      continue;
    }

    if (ctre::search<"msgctxt">(lines.back()))
      throw std::runtime_error("Missing msgid line in PO file.");
  }

  if (ctre::search<"msgctxt">(lines.back()))
    throw std::runtime_error("Unexpected msgctxt line in PO file.");

  {
    lines[1] = lines[(lines.size() - 1)];
    lines[0] = lines[(lines.size() - 1) - 1];

    lines.pop_back();
    lines.pop_back();
  }

  std::unordered_map<std::string, std::string> po;

  for (size_t i = 0; i < lines.size();) {
    const auto &key_str = lines[i++];
    const auto &value_str = lines[i++];

    const auto key = ctre::match<R"!(^msgctxt "([^"]+)"$)!">(key_str).get<1>();
    const auto value = ctre::match<R"!(^msgid "([\S\s]+?)"$)!">(value_str).get<1>();

    if (!key) {
      if (key_str == R"(msgctxt "")") continue;
      throw std::runtime_error("Failed to parse msgctxt line in PO file.");
    }

    if (!value) {
      if (value_str == R"(msgid "")") continue;
      throw std::runtime_error("Failed to parse msgid line in PO file.");
    }

    if (po.count(key.to_string()))
      throw std::runtime_error("Duplicate msgctxt line in PO file.");

    po[key.to_string()] = value.to_string();
  }

  return po;
}