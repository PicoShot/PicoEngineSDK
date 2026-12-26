#pragma once

#include <pico/core/api.hpp>
#include <pico/graphics/mesh/vertex.hpp>
#include <pico/math/types.hpp>

#include <cstdint>
#include <vector>

namespace pico
{

struct PackedVertex
{
    Vec3 position;
    std::uint32_t normal = 0;
    std::uint32_t tangent = 0;
    Vec2 uv;
};

static_assert(sizeof(PackedVertex) == 28, "PackedVertex must match PackedVertexData in vertex.slangh");

struct PackedMesh
{
    std::vector<PackedVertex> vertices;
    std::vector<std::uint32_t> indices;
    std::vector<MeshLod> lods;
};

[[nodiscard]] PICO_API PackedVertex pack_vertex(const Vertex& vertex) noexcept;
[[nodiscard]] PICO_API Vertex unpack_vertex(const PackedVertex& vertex) noexcept;
[[nodiscard]] PICO_API PackedMesh pack_mesh(MeshData mesh);

}
