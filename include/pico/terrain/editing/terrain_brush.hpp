#pragma once

#include <pico/core/api.hpp>
#include <pico/terrain/terrain_sample_rect.hpp>

namespace pico
{

struct TerrainBrush
{
    float radius = 20.0f;
    float falloff = 0.5f;
    float strength = 0.3f;

    [[nodiscard]] PICO_API float weight_at(float distance) const noexcept;

    bool operator==(const TerrainBrush&) const = default;
};

struct TerrainDab
{
    Vec2 center{0.0f};
    float seconds = 0.0f;
};

[[nodiscard]] PICO_API TerrainSampleRect terrain_samples_within(const TerrainShape& shape, const Vec2& low,
                                                                const Vec2& high) noexcept;
[[nodiscard]] PICO_API TerrainSampleRect terrain_samples_around(const TerrainShape& shape, const Vec2& center,
                                                                float radius) noexcept;
[[nodiscard]] PICO_API Vec2 terrain_sample_position(const TerrainShape& shape, const IVec2& sample) noexcept;

}
