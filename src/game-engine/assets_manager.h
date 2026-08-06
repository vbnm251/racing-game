#ifndef RACING_ASSETS_MANAGER_H
#define RACING_ASSETS_MANAGER_H

#include <entt/entt.hpp>
#include <expected>
#include <string>

#include "basic_types.h"
#include "car_config.h"
#include "logging_system.h"

namespace engine::assets {

struct pixels_deleter {
  void operator()(unsigned char* p) const;
};

struct image_asset {
  std::unique_ptr<unsigned char, pixels_deleter> pixels;
  int width;
  int height;
  int channels;
  explicit operator raw_image() const;
};

class assets_manager {
 public:
  static assets_manager create(std::string assets_folder_location);

  assets_manager() = default;

  assets_manager(const assets_manager&) = delete;

  assets_manager& operator=(const assets_manager&) = delete;

  assets_manager(assets_manager&&) noexcept = default;

  assets_manager& operator=(assets_manager&&) = default;

  ~assets_manager() = default;

  std::expected<raw_image, error_message> open_image(const std::string& path);

  template <typename config_type>
  std::expected<const config_type*, error_message> open_config_file(const std::string& path) {
    if (auto it = config_files_.find(path); it != config_files_.end()) {
      return entt::any_cast<config_type>(&it->second);
    }

    LOG_TRACE_L1(logger_, "opening file {}", assets_location_ + path);
    auto tbl = toml::parse_file(assets_location_ + path);
    if (!tbl) {
      LOG_WARNING(logger_, "failed to open file: {}: {}", assets_location_ + path,
                  tbl.error().description());
      return std::unexpected(std::string(tbl.error().description()));
    }

    LOG_TRACE_L1(logger_, "file {} opened, parsing started...", assets_location_ + path);

    std::expected<config_type, error_message> parsed_config = config_type::load(tbl.table());
    if (!parsed_config) {
      LOG_WARNING(logger_, "error while parsing {}: {}", path, parsed_config.error());
      return std::unexpected(parsed_config.error());
    }
    auto [it, inserted] = config_files_.insert({path, std::move(parsed_config.value())});
    return entt::any_cast<config_type>(&it->second);
    ;
  }

 private:
  logger* logger_;
  std::string assets_location_;
  std::unordered_map<std::string, entt::any> config_files_;
  std::unordered_map<std::string, image_asset> images_;
};
}  // namespace engine::assets

#endif  // RACING_ASSETS_MANAGER_H