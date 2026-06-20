#pragma once

#include <unordered_map>
#include <string>
#include <filesystem>

// The first few lines of the file may need to be deleted.
std::unordered_map<std::string, std::string> loadPOFile(const std::filesystem::path &filename);