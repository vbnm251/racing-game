#ifndef RACING_ASSETS_MANAGER_H
#define RACING_ASSETS_MANAGER_H

#include <expected>
#include <string>

#include "basic_types.h"
#include "car_types.h"
#include "logging_system.h"

namespace engine::assets {

struct assets_files {
  std::string car_config;
};

using error_message = std::string;

struct pixels_deleter {
  void operator()(unsigned char* p) const;
};

struct image_asset {
  std::unique_ptr<unsigned char, pixels_deleter> pixels;
  int width;
  int height;
  int channels;
};

// todo: add cache [[today]]

class assets_manager {
 public:
  static std::expected<assets_manager, error_message> load(std::string assets_folder_location,
                                                           assets_files files);

  assets_manager() = default;

  assets_manager(const assets_manager&) = delete;

  assets_manager& operator=(const assets_manager&) = delete;

  assets_manager(assets_manager&&) = default;

  assets_manager& operator=(assets_manager&&) = default;

  ~assets_manager() = default;

  const car_config& get_car_config() const;

  vec4 get_car_offset(int car_number, int width, int height) const;

  std::expected<image_asset, error_message> open_image(const std::string& path) const;

 private:
  logger* logger_;
  std::string assets_location_;

  static std::expected<car_config, error_message> load_car_config(logger* logger,
                                                                  const std::string& file_name);

  car_config car_config_;
};
}  // namespace engine::assets

#endif  // RACING_ASSETS_MANAGER_H