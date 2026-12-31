#pragma once

#include <pico/core/api.hpp>
#include <pico/terrain/images/terrain_image.hpp>
#include <pico/terrain/terrain_shape.hpp>

namespace pico
{

class TerrainImageReader
{
public:
    PICO_API TerrainImageReader(const TerrainImage& image, const TerrainShape& shape);

    [[nodiscard]] PICO_API float value_at(const IVec2& sample) const noexcept;

private:
    [[nodiscard]] float pixel(const IVec2& place) const noexcept;
    [[nodiscard]] float smooth_value(const Vec2& place) const noexcept;

    TerrainImage image_;
    Vec2 pixels_per_sample_{1.0f};
    bool fits_exactly_ = false;
};

}
