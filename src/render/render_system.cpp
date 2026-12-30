#include "render_system.h"

#include <quill/Frontend.h>
#include <quill/LogMacros.h>

#include <cmath>

#include "basic_types.h"
#include "racing_engine/units.h"
#include "render_types.h"

namespace render {
render_system::render_system(render::graphic_context&& ctx, render::window&& window,
                             render::renderer&& renderer)
    : ctx_(std::move(ctx)),
      window_(std::move(window)),
      renderer_(std::move(renderer)),
      logger_(engine::logging_system::get_logger(engine::logging_system::Logger::render)) {}

render_system::render_system()
    : logger_(engine::logging_system::get_logger(engine::logging_system::Logger::render)) {}

std::expected<render_system, std::string> render_system::create(const render_config& config) {
  auto* logger = engine::logging_system::get_logger(engine::logging_system::Logger::render);

  LOG_TRACE_L1(logger, "RenderSystem::create() called");

  if (!std::isfinite(config.pixels_per_unit) || config.pixels_per_unit <= 0.0f) {
    return std::unexpected("invalid render scale");
  }

  auto ctx_init = graphic_context::init();
  if (!ctx_init) {
    LOG_ERROR(logger, "failed to load graphic context: {}", ctx_init.error());
    return std::unexpected(ctx_init.error());
  }

  auto window_init = window::create(config.title, config.width, config.height);
  if (!window_init) {
    LOG_ERROR(logger, "failed to create sdl window_: {}", window_init.error());
    return std::unexpected(window_init.error());
  }
  LOG_INFO(logger, "sdl window_ created");

  auto renderer_init = renderer::create(window_init.value());
  if (!renderer_init) {
    LOG_ERROR(logger, "failed to create renderer_: {}", renderer_init.error());
    return std::unexpected(renderer_init.error());
  }
  render_system result(std::move(*ctx_init), std::move(*window_init), std::move(*renderer_init));
  auto* sdl_renderer = result.renderer_.get();
  // the software renderer truncates rotated sprites to whole units before scaling
  if (SDL_strcmp(SDL_GetRendererName(sdl_renderer), SDL_SOFTWARE_RENDERER) == 0) {
    result.software_scale_ = config.pixels_per_unit;
  } else if (!SDL_SetRenderScale(sdl_renderer, config.pixels_per_unit, config.pixels_per_unit)) {
    return std::unexpected(std::string("failed to set render scale: ") + SDL_GetError());
  }
  LOG_DEBUG(logger, "render initialized");

  return result;
}

// returns render::INVALID_TEXTURE_ID on failure
texture_id render_system::load_texture(const engine::raw_image& img) {
  return texture_system_.load_texture(renderer_, img);
}

void render_system::render_rectangle(engine::position pos, engine::rectangle rec,
                                     texture_info texture_info) const {
  auto texture = texture_system_.get_texture(texture_info.source);
  if (texture == nullptr) [[unlikely]] {
    LOG_WARNING(logger_, "invalid texture {} passed to render_rectangle, using texture with id = 0",
                texture_info.source);
    texture = texture_system_.get_texture(0);
  }
  SDL_FRect dest = {
      .x = pos.x() - rec.w * 0.5f, .y = pos.y() - rec.h * 0.5f, .w = rec.w, .h = rec.h};
  if (software_scale_ != 1.0f) {
    // round shared edges together so adjacent tiles meet at fractional zoom
    const float right = std::round((dest.x + dest.w) * software_scale_);
    const float bottom = std::round((dest.y + dest.h) * software_scale_);
    dest.x = std::round(dest.x * software_scale_);
    dest.y = std::round(dest.y * software_scale_);
    dest.w = right - dest.x;
    dest.h = bottom - dest.y;
  }

  const bool use_full_texture = texture_info.offset.z() == 0.0f || texture_info.offset.w() == 0.0f;
  const SDL_FRect src = {.x = texture_info.offset.x(),
                         .y = texture_info.offset.y(),
                         .w = texture_info.offset.z(),
                         .h = texture_info.offset.w()};

  const float angle = engine::radians_to_degrees(pos.z() + texture_info.texture_rotation);
  SDL_RenderTextureRotated(renderer_.get(), texture.get(), use_full_texture ? nullptr : &src, &dest,
                           angle, nullptr, SDL_FLIP_NONE);
}

void render_system::present() const { SDL_RenderPresent(renderer_.get()); }

void render_system::clear() const {
  SDL_SetRenderDrawColor(renderer_.get(), 0, 100, 0, 1);
  SDL_RenderClear(renderer_.get());
}
}  // namespace render
