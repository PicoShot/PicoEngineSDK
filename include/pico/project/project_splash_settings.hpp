#pragma once

#include <pico/assets/asset_id.hpp>
#include <pico/math/types.hpp>

namespace pico
{

inline constexpr float MAX_SPLASH_SECONDS = 10.0f;

struct ProjectSplashSettings
{
    bool enabled = true;
    AssetId image;
    bool fill_window = false;
    Vec3 background{0.06f, 0.06f, 0.07f};
    bool show_progress = true;
    float minimum_seconds = 1.5f;

    bool operator==(const ProjectSplashSettings&) const = default;
};

}
