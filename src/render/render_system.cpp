#include "render_system.h"

#include <quill/Frontend.h>
#include <quill/LogMacros.h>

#include "basic_types.h"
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

std::expected<render_system, std::string> render_system::create(render_config config) {
  auto* logger = engine::logging_system::get_logger(engine::logging_system::Logger::render);

  LOG_TRACE_L1(logger, "RenderSystem::create() called");

  auto ctx_init = graphic_context::init();
  if (!ctx_init) {
    LOG_ERROR(logger, "failed to load graphic context: {}", ctx_init.error());
    return std::unexpected(ctx_init.error());
  }

  auto window_init = window::create(std::move(config.title), config.width, config.height);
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
  LOG_DEBUG(logger, "render initialized");

  return render_system(std::move(ctx_init.value()), std::move(window_init.value()),
                       std::move(renderer_init.value()));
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
  const SDL_FRect dest = {
      .x = pos.x() - rec.w / 2, .y = pos.y() - rec.h / 2, .w = rec.w, .h = rec.h};
  const SDL_FPoint center = {.x = rec.w / 2, .y = rec.h / 2};

  const bool use_full_texture = texture_info.offset.z() == 0.0f || texture_info.offset.w() == 0.0f;
  const SDL_FRect src = {.x = texture_info.offset.x(),
                         .y = texture_info.offset.y(),
                         .w = texture_info.offset.z(),
                         .h = texture_info.offset.w()};

  SDL_RenderTextureRotated(renderer_.get(), texture.get(), use_full_texture ? nullptr : &src, &dest,
                           pos.z() + texture_info.texture_rotation, &center, SDL_FLIP_NONE);
}

void render_system::present() const { SDL_RenderPresent(renderer_.get()); }

void render_system::clear() const {
  SDL_SetRenderDrawColor(renderer_.get(), 0, 100, 0, 1);
  SDL_RenderClear(renderer_.get());
}
}  // namespace render