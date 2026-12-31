#pragma once

#include <pico/math/types.hpp>

#include <glm/geometric.hpp>

#include <algorithm>
#include <cmath>
#include <cstdint>

namespace pico
{

struct TerrainNormal
{
    static constexpr float SCALE = 127.0f;

    std::int8_t x = 0;
    std::int8_t z = 0;

    [[nodiscard]] static TerrainNormal pack(const Vec3& normal) noexcept
    {
        return {static_cast<std::int8_t>(std::lround(normal.x * SCALE)),
                static_cast<std::int8_t>(std::lround(normal.z * SCALE))};
    }
    [[nodiscard]] Vec3 unpack() const noexcept
    {
        const float unpacked_x = static_cast<float>(x) / SCALE;
        const float unpacked_z = static_cast<float>(z) / SCALE;
        const float y = std::sqrt(std::max(1.0f - unpacked_x * unpacked_x - unpacked_z * unpacked_z, 0.0f));
        return glm::normalize(Vec3(unpacked_x, y, unpacked_z));
    }

    bool operator==(const TerrainNormal&) const = default;
};

}
