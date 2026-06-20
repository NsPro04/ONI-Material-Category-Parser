#include <yaml-cpp/yaml.h>
#include <ctre-unicode.hpp>
#include <uni_algo/all.h>

#include "getCurrentExePath.h"
#include "readFile.h"
#include "loadPOFile.h"

#include <print>
#include <filesystem>
#include <format>
#include <vector>
#include <algorithm>

int main() {
  std::filesystem::current_path(getCurrentExePath().parent_path());

  const ::YAML::Node elements = ::YAML::Load(readFile(u8"./solid.yaml"))["elements"];
  const auto po_data = loadPOFile(u8"./strings_template.pot");

  for (const auto element : elements) {
    if (!element["localizationID"]) continue;
    if (element["isDisabled"] && element["isDisabled"].as<bool>()) continue;

    std::vector<std::string> element_tags_raw;

    if (element["materialCategory"]) {
      element_tags_raw.push_back(element["materialCategory"].Scalar());
    }

    if (element["tags"] && element["tags"].IsSequence()) {
      for (const auto tag : element["tags"]) {
        element_tags_raw.push_back(tag.Scalar());
      }
    }

    if (std::ranges::contains(element_tags_raw, "HideFromCodex")) continue;
    if (std::ranges::contains(element_tags_raw, "HideFromSpawnTool")) continue;

    const std::string localizationID = element["localizationID"].Scalar();

    const std::string element_name = ctre::match<R"!(^<link=[^>]++>([^<]++)</link>$)!">(po_data.at(localizationID)).get<1>().to_string();

    std::vector<std::string> element_tags;

    for (const auto &tag_raw : element_tags_raw) {
      const std::string localizationID = std::format("STRINGS.MISC.TAGS.{}", una::cases::to_uppercase_utf8(tag_raw));

      if (!po_data.contains(localizationID)) continue;

      const std::string msgid = po_data.at(localizationID);

      const auto tag = ctre::match<R"!(^<link=[^>]++>([^<]++)</link>$)!">(msgid).get<1>().to_string();

      element_tags.push_back(tag.size() != 0 ? tag : msgid);
    }

    std::ranges::sort(element_tags);

    if (element_name == "Mercury") { // idk
      std::println("{}\t{}", "Solid Mercury", element_tags);
      continue;
    }

    std::println("{}\t{}", element_name, element_tags);
  }

  return 0;
}