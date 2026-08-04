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

std::expected<assets_manager, std::string> assets_manager::load(std::string assets_folder_location,
                                                                assets_files files) {
  assets_manager assets_manager;
  auto logger = logging_system::get_assets_logger();
  auto car_config = load_car_config(logger, assets_folder_location + files.car_config);
  if (!car_config) {
    LOG_ERROR(logger, "failed to load car config from {}: {}",
              assets_folder_location + files.car_config, car_config.error());
    return std::unexpected(car_config.error());
  }

  assets_manager.logger_ = logger;
  assets_manager.car_config_ = car_config.value();
  assets_manager.assets_location_ = std::move(assets_folder_location);
  return assets_manager;
}

std::expected<car_config, error_message> assets_manager::load_car_config(
    logger* logger, const std::string& file_name) {
  toml::parse_result result = toml::parse_file(file_name);
  if (!result) {
    return std::unexpected(std::string(result.error().description()));
  }

  LOG_DEBUG(logger, "car config from {} opened", file_name);

  const auto& tbl = result.table();

  car_config config;
  config.default_car_texture = tbl["default_car_texture"].value_or<std::string>("");
  config.default_texture_rotation = tbl["default_texture_rotation"].value_or<float>(0.0f);

  if (auto sprites = tbl["sprites"].as_table()) {
    config.sprite_config.texture = sprites->get("path")->value_or<std::string>("");
    config.sprite_config.total_cars = sprites->get("total_cars")->value_or<int>(0);
    if (auto sprite_size = sprites->get("sprite_size")->as_array()) {
      config.sprite_config.sprite_size = {sprite_size->get(0)->value_or<float>(0.0f),
                                          sprite_size->get(1)->value_or<float>(0.0f)};
    }
    config.sprite_config.default_car = sprites->get("default_car")->value_or<int>(0);
  } else {
    LOG_WARNING(logger, "table sprites not found");
  }

  if (auto physics = tbl["physics"].as_table()) {
    config.physics.car_weight = physics->get("car_weight")->value_or<float>(0.0f);
    if (auto car_size = physics->get("car_size")->as_array()) {
      config.physics.car_size = {car_size->get(0)->value_or<float>(0.0f),
                                 car_size->get(1)->value_or<float>(0.0f)};
    }
  } else {
    LOG_WARNING(logger, "table physics not found");
  }

  return config;
}

const car_config& assets_manager::get_car_config() const { return car_config_; }

vec4 assets_manager::get_car_offset(int car_number, int width, int height) const {
  assert(car_number >= 0 && car_number < get_car_config().sprite_config.total_cars);

  const float w = get_car_config().sprite_config.sprite_size.x();
  const float h = get_car_config().sprite_config.sprite_size.y();

  const int cars_in_row = width / w;

  const float x_offset = (car_number % cars_in_row) * w;
  const float y_offset = (car_number / cars_in_row) * h;

  return {x_offset, y_offset, w, h};
}

std::expected<image_asset, error_message> assets_manager::open_image(
    const std::string& path) const {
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

  return image_asset{std::unique_ptr<unsigned char, pixels_deleter>(pixels), width, height, 4};
}
}  // namespace engine::assets