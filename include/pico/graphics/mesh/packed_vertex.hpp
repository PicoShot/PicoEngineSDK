#pragma once

#include <pico/core/api.hpp>
#include <pico/graphics/mesh/vertex.hpp>
#include <pico/graphics/mesh/vertex_grid.hpp>
#include <pico/math/types.hpp>

#include <array>
#include <cstdint>
#include <vector>

namespace pico
{

struct PackedVertex
{
    std::array<std::uint32_t, 2> position_and_handedness{};
    std::uint32_t normal_and_occlusion = 0;
    std::array<std::uint32_t, 2> uv_and_tangent{};
};

static_assert(sizeof(PackedVertex) == 20, "PackedVertex must match PackedVertexData in vertex.slangh");

struct PackedMesh
{
    VertexGrid grid;
    std::vector<PackedVertex> vertices;
    std::vector<std::uint32_t> indices;
    std::vector<MeshLod> lods;
    std::vector<MeshPart> parts;
};

[[nodiscard]] PICO_API PackedVertex pack_vertex(const Vertex& vertex, const VertexGrid& grid) noexcept;
[[nodiscard]] PICO_API Vec3 unpack_position(const PackedVertex& vertex, const VertexGrid& grid) noexcept;
[[nodiscard]] PICO_API Vertex unpack_vertex(const PackedVertex& vertex, const VertexGrid& grid) noexcept;
[[nodiscard]] PICO_API PackedMesh pack_mesh(MeshData mesh, float smallest_position_step = 0.0f);

}
