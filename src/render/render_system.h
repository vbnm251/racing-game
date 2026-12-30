#ifndef RENDER_SYSTEM_H
#define RENDER_SYSTEM_H

#include <expected>

#include "basic_types.h"
#include "logging_system.h"
#include "render_types.h"
#include "sdl_handles.h"
#include "texture_system.h"

namespace render {
struct render_config {
  std::string title;
  int width;
  int height;
  float pixels_per_unit = 1.0f;
};

struct render_system {
 private:
  graphic_context ctx_;  // needs to be stored first for correct destructor call
  texture_system texture_system_;
  window window_;
  renderer renderer_;
  float software_scale_ = 1.0f;
  engine::logger* logger_;

  render_system(graphic_context&&, window&&, renderer&&);

 public:
  render_system();

  render_system(const render_system&) = delete;

  render_system& operator=(const render_system&) = delete;

  render_system(render_system&& other) = default;

  render_system& operator=(render_system&& other) = default;

  ~render_system() = default;

  static std::expected<render_system, std::string> create(const render_config& config);

  texture_id load_texture(const engine::raw_image& img);

  // destination coordinates use render units, texture offsets use pixels
  void render_rectangle(engine::position pos, engine::rectangle rec,
                        texture_info texture_info) const;

  void present() const;

  void clear() const;
};
}  // namespace render
#endif  // RENDER_SYSTEM_H
