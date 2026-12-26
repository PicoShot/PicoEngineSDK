#pragma once

#include <pico/assets/asset_id.hpp>
#include <pico/core/api.hpp>
#include <pico/core/result.hpp>
#include <pico/project/project_audio_settings.hpp>
#include <pico/project/project_build_settings.hpp>
#include <pico/project/project_graphics_settings.hpp>
#include <pico/project/project_physics_settings.hpp>
#include <pico/project/project_splash_settings.hpp>

#include <filesystem>
#include <string>
#include <string_view>

namespace pico
{

inline constexpr std::string_view PROJECT_MANIFEST_FILENAME = "project.pico";
inline constexpr int PROJECT_MANIFEST_VERSION = 1;

struct ProjectManifest
{
    int format_version = PROJECT_MANIFEST_VERSION;
    std::string engine_version;
    std::string name;
    std::string company;
    std::string version = "0.1.0";
    std::string default_scene;
    std::string game_scene;
    AssetId input_actions;
    ProjectBuildSettings build{};
    ProjectGraphicsSettings graphics{};
    ProjectPhysicsSettings physics{};
    ProjectAudioSettings audio{};
    ProjectSplashSettings splash{};
};

[[nodiscard]] PICO_API std::filesystem::path project_manifest_path(const std::filesystem::path& folder);
[[nodiscard]] PICO_API bool has_project_manifest(const std::filesystem::path& folder);
[[nodiscard]] PICO_API Result<ProjectManifest> parse_project_manifest(std::string_view text);
[[nodiscard]] PICO_API std::string serialize_project_manifest(const ProjectManifest& manifest);
[[nodiscard]] PICO_API Result<ProjectManifest> read_project_manifest(const std::filesystem::path& folder);
[[nodiscard]] PICO_API Result<> write_project_manifest(const std::filesystem::path& folder,
                                                       const ProjectManifest& manifest);
[[nodiscard]] PICO_API std::string project_folder_name(std::string_view project_name);
[[nodiscard]] PICO_API std::string project_organization(const ProjectManifest& manifest);

}
