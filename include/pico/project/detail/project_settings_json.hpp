#pragma once

#include <pico/assets/asset_id.hpp>
#include <pico/project/project_audio_settings.hpp>
#include <pico/project/project_build_settings.hpp>
#include <pico/project/project_graphics_settings.hpp>
#include <pico/project/project_physics_settings.hpp>
#include <pico/project/project_splash_settings.hpp>

#include <string_view>

namespace pico
{
class JsonValue;
class JsonWriter;
}

namespace pico::detail
{

void write_vec3(JsonWriter& json, std::string_view name, const Vec3& value);
void read_vec3(const JsonValue& json, Vec3& value);

void write_asset_id(JsonWriter& json, std::string_view name, const AssetId& id);
[[nodiscard]] AssetId read_asset_id(const JsonValue& json);

void write_build_settings(JsonWriter& json, const ProjectBuildSettings& settings);
[[nodiscard]] ProjectBuildSettings read_build_settings(const JsonValue& json);

void write_graphics_settings(JsonWriter& json, const ProjectGraphicsSettings& settings);
[[nodiscard]] ProjectGraphicsSettings read_graphics_settings(const JsonValue& json);

void write_physics_settings(JsonWriter& json, const ProjectPhysicsSettings& settings);
[[nodiscard]] ProjectPhysicsSettings read_physics_settings(const JsonValue& json);

void write_audio_settings(JsonWriter& json, const ProjectAudioSettings& settings);
[[nodiscard]] ProjectAudioSettings read_audio_settings(const JsonValue& json);

void write_splash_settings(JsonWriter& json, const ProjectSplashSettings& settings);
[[nodiscard]] ProjectSplashSettings read_splash_settings(const JsonValue& json);

}
