#pragma once

#include <pico/core/api.hpp>
#include <pico/graphics/mesh/vertex.hpp>
#include <pico/math/types.hpp>

#include <cstdint>
#include <span>

namespace pico
{

inline constexpr std::uint32_t POSITION_CELL_BITS = 21;
inline constexpr std::uint32_t UV_CELL_BITS = 20;

struct VertexGrid
{
    Vec3 position_origin{0.0f};
    float position_step = 1.0f;
    Vec2 uv_origin{0.0f};
    float uv_step = 1.0f;
    float padding = 0.0f;
    bool operator==(const VertexGrid&) const = default;
};

static_assert(sizeof(VertexGrid) == 32, "VertexGrid must match VertexGridData in vertex.slangh");

[[nodiscard]] PICO_API float position_step(std::span<const Vertex> vertices) noexcept;
[[nodiscard]] PICO_API VertexGrid fit_vertex_grid(std::span<const Vertex> vertices,
                                                  float smallest_position_step = 0.0f) noexcept;
[[nodiscard]] PICO_API bool is_valid(const VertexGrid& grid) noexcept;

}
