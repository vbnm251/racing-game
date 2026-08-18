#ifndef RACING_ASSETS_MANAGER_H
#define RACING_ASSETS_MANAGER_H

#include <entt/entt.hpp>
#include <expected>
#include <fstream>
#include <string>

#include "basic_types.h"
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

    std::ifstream file(assets_location_ + path);
    if (!file.is_open()) {
      LOG_WARNING(logger_, "failed to open file: {}", assets_location_ + path);
      return std::unexpected("failed to open file: " + assets_location_ + path);
    }
    LOG_DEBUG(logger_, "file {} opened", assets_location_ + path);
    std::string raw_str((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
    auto parsed_config = config_type::load(raw_str);

    if (!parsed_config) {
      LOG_WARNING(logger_, "error while parsing {}: {}", path, parsed_config.error());
      return std::unexpected(parsed_config.error());
    }
    auto [it, inserted] = config_files_.insert({path, std::move(parsed_config.value())});
    return entt::any_cast<config_type>(&it->second);
  }

 private:
  logger* logger_ = logging_system::get_logger(logging_system::Logger::assets);
  std::string assets_location_;
  std::unordered_map<std::string, entt::any> config_files_;
  std::unordered_map<std::string, image_asset> images_;
};
}  // namespace engine::assets

#endif  // RACING_ASSETS_MANAGER_H