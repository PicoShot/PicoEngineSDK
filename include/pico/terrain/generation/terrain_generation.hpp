#pragma once

#include <pico/reflection/describe.hpp>
#include <pico/terrain/generation/terrain_erosion.hpp>
#include <pico/terrain/generation/terrain_noise.hpp>

#include <cstdint>

namespace pico
{

enum class TerrainGroundSource : std::uint8_t
{
    NOISE,
    NOISE_ON_GROUND,
    GROUND,
};

struct TerrainGeneration
{
    TerrainGroundSource source = TerrainGroundSource::NOISE;
    TerrainNoise noise;
    bool erodes = true;
    TerrainErosion erosion;

    bool operator==(const TerrainGeneration&) const = default;
};

}
