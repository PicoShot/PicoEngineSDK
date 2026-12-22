#pragma once

#include <pico/reflection/describe.hpp>

#include <array>
#include <cstdint>
#include <string_view>

namespace pico
{

enum class DebugViewMode : std::uint32_t
{
    LIT = 0,
    UNLIT = 1,
    WIREFRAME = 2,
    NORMALS = 3,
    ROUGHNESS = 4,
    METALLIC = 5,
    AMBIENT_OCCLUSION = 6,
    SSR = 7,
    SSILVB = 8,
    VCT_DIFFUSE = 9,
    VCT_SPECULAR = 10,
    VCT_VOXELS = 11,
    VOLUMETRIC_FOG = 12,
    SHADOW_CASCADES = 13,
    LIGHT_CLUSTERS = 14,
    LOD_LEVELS = 15,
    AA_EDGES = 16,
    FSR_DEBUG = 17,
};

enum class DebugViewCategory : std::uint8_t
{
    SHADING = 0,
    SURFACE = 1,
    LIGHTING = 2,
    DIAGNOSTICS = 3,
};

inline constexpr std::array<DebugViewMode, 18> ALL_DEBUG_VIEW_MODES = {
    DebugViewMode::LIT,
    DebugViewMode::UNLIT,
    DebugViewMode::WIREFRAME,
    DebugViewMode::NORMALS,
    DebugViewMode::ROUGHNESS,
    DebugViewMode::METALLIC,
    DebugViewMode::AMBIENT_OCCLUSION,
    DebugViewMode::SSR,
    DebugViewMode::SSILVB,
    DebugViewMode::VCT_DIFFUSE,
    DebugViewMode::VCT_SPECULAR,
    DebugViewMode::VCT_VOXELS,
    DebugViewMode::VOLUMETRIC_FOG,
    DebugViewMode::SHADOW_CASCADES,
    DebugViewMode::LIGHT_CLUSTERS,
    DebugViewMode::LOD_LEVELS,
    DebugViewMode::AA_EDGES,
    DebugViewMode::FSR_DEBUG,
};

[[nodiscard]] constexpr std::string_view to_string(DebugViewMode mode) noexcept
{
    switch (mode)
    {
    case DebugViewMode::LIT:
        return "Lit";
    case DebugViewMode::UNLIT:
        return "Unlit";
    case DebugViewMode::WIREFRAME:
        return "Wireframe";
    case DebugViewMode::NORMALS:
        return "Normals";
    case DebugViewMode::ROUGHNESS:
        return "Roughness";
    case DebugViewMode::METALLIC:
        return "Metallic";
    case DebugViewMode::AMBIENT_OCCLUSION:
        return "Ambient Occlusion";
    case DebugViewMode::SSR:
        return "SSR";
    case DebugViewMode::SSILVB:
        return "SSILVB";
    case DebugViewMode::VCT_DIFFUSE:
        return "VCT Diffuse";
    case DebugViewMode::VCT_SPECULAR:
        return "VCT Specular";
    case DebugViewMode::VCT_VOXELS:
        return "VCT Voxels";
    case DebugViewMode::VOLUMETRIC_FOG:
        return "Volumetric Fog";
    case DebugViewMode::SHADOW_CASCADES:
        return "Shadow Cascades";
    case DebugViewMode::LIGHT_CLUSTERS:
        return "Light Clusters";
    case DebugViewMode::LOD_LEVELS:
        return "LOD Levels";
    case DebugViewMode::AA_EDGES:
        return "AA Edges";
    case DebugViewMode::FSR_DEBUG:
        return "FSR Debug";
    }
    return "Unknown";
}

[[nodiscard]] constexpr std::string_view to_string(DebugViewCategory category) noexcept
{
    switch (category)
    {
    case DebugViewCategory::SHADING:
        return "Shading";
    case DebugViewCategory::SURFACE:
        return "Surface";
    case DebugViewCategory::LIGHTING:
        return "Lighting & GI";
    case DebugViewCategory::DIAGNOSTICS:
        return "Diagnostics";
    }
    return "Unknown";
}

[[nodiscard]] constexpr DebugViewCategory debug_view_category(DebugViewMode mode) noexcept
{
    switch (mode)
    {
    case DebugViewMode::LIT:
    case DebugViewMode::UNLIT:
    case DebugViewMode::WIREFRAME:
        return DebugViewCategory::SHADING;
    case DebugViewMode::NORMALS:
    case DebugViewMode::ROUGHNESS:
    case DebugViewMode::METALLIC:
        return DebugViewCategory::SURFACE;
    case DebugViewMode::AMBIENT_OCCLUSION:
    case DebugViewMode::SSR:
    case DebugViewMode::SSILVB:
    case DebugViewMode::VCT_DIFFUSE:
    case DebugViewMode::VCT_SPECULAR:
    case DebugViewMode::VCT_VOXELS:
    case DebugViewMode::VOLUMETRIC_FOG:
        return DebugViewCategory::LIGHTING;
    case DebugViewMode::SHADOW_CASCADES:
    case DebugViewMode::LIGHT_CLUSTERS:
    case DebugViewMode::LOD_LEVELS:
    case DebugViewMode::AA_EDGES:
    case DebugViewMode::FSR_DEBUG:
        return DebugViewCategory::DIAGNOSTICS;
    }
    return DebugViewCategory::SHADING;
}

[[nodiscard]] constexpr bool debug_view_bypasses_post_process(DebugViewMode mode) noexcept
{
    switch (mode)
    {
    case DebugViewMode::LIT:
    case DebugViewMode::SHADOW_CASCADES:
    case DebugViewMode::LIGHT_CLUSTERS:
    case DebugViewMode::LOD_LEVELS:
        return false;
    case DebugViewMode::UNLIT:
    case DebugViewMode::WIREFRAME:
    case DebugViewMode::NORMALS:
    case DebugViewMode::ROUGHNESS:
    case DebugViewMode::METALLIC:
    case DebugViewMode::AMBIENT_OCCLUSION:
    case DebugViewMode::SSR:
    case DebugViewMode::SSILVB:
    case DebugViewMode::VCT_DIFFUSE:
    case DebugViewMode::VCT_SPECULAR:
    case DebugViewMode::VCT_VOXELS:
    case DebugViewMode::VOLUMETRIC_FOG:
    case DebugViewMode::AA_EDGES:
    case DebugViewMode::FSR_DEBUG:
        return true;
    }
    return false;
}

[[nodiscard]] constexpr bool debug_view_bypasses_tone_map(DebugViewMode mode) noexcept
{
    switch (mode)
    {
    case DebugViewMode::UNLIT:
    case DebugViewMode::WIREFRAME:
    case DebugViewMode::NORMALS:
    case DebugViewMode::ROUGHNESS:
    case DebugViewMode::METALLIC:
    case DebugViewMode::AMBIENT_OCCLUSION:
    case DebugViewMode::AA_EDGES:
    case DebugViewMode::FSR_DEBUG:
        return true;
    default:
        return false;
    }
}

constexpr auto describe(reflect::TypeTag<DebugViewMode>)
{
    return reflect::enumeration<DebugViewMode>("DebugViewMode",
                                               {{DebugViewMode::LIT, "Lit"},
                                                {DebugViewMode::UNLIT, "Unlit"},
                                                {DebugViewMode::WIREFRAME, "Wireframe"},
                                                {DebugViewMode::NORMALS, "Normals"},
                                                {DebugViewMode::ROUGHNESS, "Roughness"},
                                                {DebugViewMode::METALLIC, "Metallic"},
                                                {DebugViewMode::AMBIENT_OCCLUSION, "Ambient Occlusion"},
                                                {DebugViewMode::SSR, "SSR"},
                                                {DebugViewMode::SSILVB, "SSILVB"},
                                                {DebugViewMode::VCT_DIFFUSE, "VCT Diffuse"},
                                                {DebugViewMode::VCT_SPECULAR, "VCT Specular"},
                                                {DebugViewMode::VCT_VOXELS, "VCT Voxels"},
                                                {DebugViewMode::VOLUMETRIC_FOG, "Volumetric Fog"},
                                                {DebugViewMode::SHADOW_CASCADES, "Shadow Cascades"},
                                                {DebugViewMode::LIGHT_CLUSTERS, "Light Clusters"},
                                                {DebugViewMode::LOD_LEVELS, "LOD Levels"},
                                                {DebugViewMode::AA_EDGES, "AA Edges"},
                                                {DebugViewMode::FSR_DEBUG, "FSR Debug"}});
}

}
