#include "track_config.h"

#define JSON_NOEXCEPTION
#include <nlohmann/json.hpp>

#include "logging_system.h"

using json = nlohmann::json;

namespace config {

namespace {

surface_type parse_surface_type(const std::string& type_str) {
  if (type_str == "track") return surface_type::track;
  if (type_str == "curb") return surface_type::curb;
  if (type_str == "grass") return surface_type::grass;
  if (type_str == "sand") return surface_type::sand;
  if (type_str == "barrier") return surface_type::barrier;
  return surface_type::decoration;
}

surface_type classify_by_image_name(const std::string& image_path) {
  auto last_slash = image_path.find_last_of("/\\");
  std::string filename =
      (last_slash != std::string::npos) ? image_path.substr(last_slash + 1) : image_path;

  if (filename.starts_with("road")) return surface_type::track;

  if (filename.starts_with("barrier") || filename.find("Wall") != std::string::npos)
    return surface_type::barrier;

  if (filename.starts_with("grass")) return surface_type::grass;

  return surface_type::decoration;
}
}  // namespace

std::expected<tileset_config, engine::error_message> tileset_config::load(
    const std::string& json_str) {
  auto* logger = engine::logging_system::get_logger(engine::logging_system::Logger::assets);

  json j = json::parse(json_str, nullptr, false);
  if (j.is_discarded()) {
    return std::unexpected(std::string("tileset JSON parse error"));
  }

  tileset_config ts;
  ts.name = j.value("name", "");
  ts.tile_count = j.value("tilecount", 0);

  if (!j.contains("tiles") || !j["tiles"].is_array()) {
    return std::unexpected(std::string("tileset missing 'tiles' array"));
  }

  const auto& tiles_array = j["tiles"];
  ts.tiles.reserve(tiles_array.size());

  for (const auto& tile_json : tiles_array) {
    tile td;
    td.id = tile_json.value("id", 0u);
    td.image_path = tile_json.value("image", "");
    td.width = tile_json.value("imagewidth", 0);
    td.height = tile_json.value("imageheight", 0);

    if (tile_json.contains("type") && tile_json["type"].is_string()) {
      td.surface = parse_surface_type(tile_json["type"].get_ref<const std::string&>());
    } else {
      td.surface = classify_by_image_name(td.image_path);
    }

    LOG_TRACE_L3(logger, "tileset tile id={} image={} surface={}", td.id, td.image_path,
                 static_cast<int>(td.surface));

    ts.tiles.push_back(std::move(td));
  }

  LOG_DEBUG(logger, "tileset '{}' loaded: {} tiles", ts.name, ts.tiles.size());
  return ts;
}

std::expected<track_config, engine::error_message> track_config::load(const std::string& json_str) {
  auto* logger = engine::logging_system::get_logger(engine::logging_system::Logger::assets);

  json j = json::parse(json_str, nullptr, false);
  if (j.is_discarded()) {
    return std::unexpected(std::string("map JSON parse error"));
  }

  track_config cfg;
  cfg.map_width = j.value("width", 0);
  cfg.map_height = j.value("height", 0);
  cfg.tile_width = j.value("tilewidth", 0);
  cfg.tile_height = j.value("tileheight", 0);

  // parse tileset reference
  if (j.contains("tilesets") && j["tilesets"].is_array() && !j["tilesets"].empty()) {
    const auto& ts_ref = j["tilesets"][0];
    cfg.first_gid = ts_ref.value("firstgid", 1u);
    cfg.tileset_source = ts_ref.value("source", "");
  } else {
    cfg.first_gid = 1;
  }

  LOG_DEBUG(logger, "map {}x{} tiles, tile size {}x{} px, firstgid={}, tileset='{}'", cfg.map_width,
            cfg.map_height, cfg.tile_width, cfg.tile_height, cfg.first_gid, cfg.tileset_source);

  // parse layers
  if (!j.contains("layers") || !j["layers"].is_array()) {
    return std::unexpected(std::string("map missing 'layers' array"));
  }

  for (const auto& layer_json : j["layers"]) {
    const std::string layer_type = layer_json.value("type", "");

    if (layer_type == "tilelayer") {
      tile_layer layer;
      layer.id = layer_json.value("id", 0);
      layer.name = layer_json.value("name", "");
      layer.width = layer_json.value("width", 0);
      layer.height = layer_json.value("height", 0);

      if (layer_json.contains("data") && layer_json["data"].is_array()) {
        const auto& data_array = layer_json["data"];
        layer.data.reserve(data_array.size());
        for (const auto& val : data_array) {
          if (val.is_number_unsigned()) {
            layer.data.push_back(val.get_ref<const json::number_unsigned_t&>());
          } else if (val.is_number_integer()) {
            layer.data.push_back(
                static_cast<std::uint32_t>(val.get_ref<const json::number_integer_t&>()));
          } else {
            layer.data.push_back(0u);
          }
        }
      }

      LOG_DEBUG(logger, "  tile layer '{}' (id={}): {}x{}, {} cells", layer.name, layer.id,
                layer.width, layer.height, layer.data.size());

      cfg.tile_layers.push_back(std::move(layer));

    } else if (layer_type == "objectgroup") {
      object_layer obj_layer;
      obj_layer.id = layer_json.value("id", 0);
      obj_layer.name = layer_json.value("name", "");

      if (layer_json.contains("objects") && layer_json["objects"].is_array()) {
        for (const auto& obj_json : layer_json["objects"]) {
          map_object obj;
          obj.id = obj_json.value("id", 0);
          obj.gid = obj_json.value("gid", 0u);
          obj.x = obj_json.value("x", 0.0f);
          obj.y = obj_json.value("y", 0.0f);
          obj.width = obj_json.value("width", 0.0f);
          obj.height = obj_json.value("height", 0.0f);
          obj.rotation = obj_json.value("rotation", 0.0f);
          obj.name = obj_json.value("name", "");

          obj_layer.objects.push_back(std::move(obj));
        }
      }

      LOG_DEBUG(logger, "  object layer '{}' (id={}): {} objects", obj_layer.name, obj_layer.id,
                obj_layer.objects.size());

      cfg.object_layers.push_back(std::move(obj_layer));
    }
  }

  return cfg;
}

}  // namespace config
