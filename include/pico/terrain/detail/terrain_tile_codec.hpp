#pragma once

#include <pico/terrain/terrain_tile.hpp>

#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace pico::detail
{

enum class TerrainNormals : std::uint8_t
{
    MISSING,
    STORED,
};

struct TerrainTileSamples
{
    std::span<const std::uint16_t> heights;
    std::span<const TerrainGround> ground;
    std::span<const TerrainNormal> normals;
};

[[nodiscard]] std::size_t packed_tile_size(TerrainNormals normals) noexcept;
[[nodiscard]] std::vector<std::byte> pack_tile_samples(const TerrainTileSamples& samples);
[[nodiscard]] TerrainTileSurface unpack_tile_surface(std::span<const std::byte> packed);
[[nodiscard]] std::vector<TerrainNormal> unpack_tile_normals(std::span<const std::byte> packed);

}
