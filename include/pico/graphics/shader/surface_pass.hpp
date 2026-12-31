#pragma once

#include <pico/core/api.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <string_view>

namespace pico
{

enum class SurfacePass : std::uint8_t
{
    DEPTH,
    DEPTH_ALPHA,
    VELOCITY,
    VELOCITY_ALPHA,
    SHADOW,
    SHADOW_ALPHA,
    PICK,
    PICK_ALPHA,
    OUTLINE,
    OUTLINE_ALPHA,
    VOXELIZE,
    CARD,
    TRIANGLE,
    TRIANGLE_ALPHA,
    VISIBLE_GBUFFER,
};

struct SurfacePassInfo
{
    SurfacePass pass = SurfacePass::DEPTH;
    std::string_view name;
    bool alpha_tested = false;
    bool reads_surface = false;
};

inline constexpr std::array SURFACE_PASSES{
    SurfacePassInfo{SurfacePass::DEPTH, "DEPTH", false, false},
    SurfacePassInfo{SurfacePass::DEPTH_ALPHA, "DEPTH", true, true},
    SurfacePassInfo{SurfacePass::VELOCITY, "VELOCITY", false, false},
    SurfacePassInfo{SurfacePass::VELOCITY_ALPHA, "VELOCITY", true, true},
    SurfacePassInfo{SurfacePass::SHADOW, "SHADOW", false, false},
    SurfacePassInfo{SurfacePass::SHADOW_ALPHA, "SHADOW", true, true},
    SurfacePassInfo{SurfacePass::PICK, "PICK", false, false},
    SurfacePassInfo{SurfacePass::PICK_ALPHA, "PICK", true, true},
    SurfacePassInfo{SurfacePass::OUTLINE, "OUTLINE", false, false},
    SurfacePassInfo{SurfacePass::OUTLINE_ALPHA, "OUTLINE", true, true},
    SurfacePassInfo{SurfacePass::VOXELIZE, "VOXELIZE", false, true},
    SurfacePassInfo{SurfacePass::CARD, "CARD", false, true},
    SurfacePassInfo{SurfacePass::TRIANGLE, "TRIANGLE", false, true},
    SurfacePassInfo{SurfacePass::TRIANGLE_ALPHA, "TRIANGLE", true, true},
    SurfacePassInfo{SurfacePass::VISIBLE_GBUFFER, "VISIBLE_GBUFFER", false, true},
};

inline constexpr std::size_t SURFACE_PASS_COUNT = SURFACE_PASSES.size();

struct SurfaceTraits
{
    bool changes_vertices = false;
    bool reads_scene = false;
    bool ignores_depth = false;
    float max_displacement = 0.0f;
    bool operator==(const SurfaceTraits&) const = default;
};

}
