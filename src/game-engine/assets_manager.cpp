#define STB_IMAGE_IMPLEMENTATION
#include "assets_manager.h"

#include <stb_image.h>

#include "logging_system.h"
#include "toml++/toml.hpp"

namespace engine::assets {
void pixels_deleter::operator()(unsigned char* p) const {
  if (p) {
    stbi_image_free(p);
  }
}
image_asset::operator raw_image() const {
  return {.width = width, .height = height, .pixels = pixels.get()};
}

assets_manager assets_manager::create(std::string assets_folder_location) {
  assets_manager manager;
  manager.assets_location_ = std::move(assets_folder_location);
  manager.logger_ = engine::logging_system::get_logger(engine::logging_system::Logger::assets);
  return manager;
}

std::expected<raw_image, error_message> assets_manager::open_image(const std::string& path) {
  if (auto it = images_.find(path); it != images_.end()) {
    return raw_image(it->second);
  }
  LOG_TRACE_L1(logger_, "trying to open {}...", assets_location_ + path);

  int width, height, channels;
  unsigned char* pixels =
      stbi_load((assets_location_ + path).c_str(), &width, &height, &channels, STBI_rgb_alpha);

  if (pixels == nullptr) {
    LOG_WARNING(logger_, "failed to open file {}: {}", path + assets_location_,
                stbi_failure_reason());
    return std::unexpected(stbi_failure_reason());
  }

  LOG_DEBUG(logger_, "file {} loaded", assets_location_ + path);

  image_asset asset = {.pixels = std::unique_ptr<unsigned char, pixels_deleter>(pixels),
                       .width = width,
                       .height = height,
                       .channels = channels};

  const auto img = raw_image(asset);
  images_[path] = std::move(asset);
  return img;
}
}  // namespace engine::assets