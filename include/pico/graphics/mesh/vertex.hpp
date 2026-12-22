#pragma once

#include <pico/math/types.hpp>

#include <cstdint>
#include <vector>

namespace pico
{

struct Vertex
{
    Vec3 position;
    Vec3 normal;
    Vec4 tangent;
    Vec2 uv;
};

static_assert(sizeof(Vertex) == 48, "Vertex must match VertexData in pico.slangh");

struct MeshLod
{
    std::uint32_t index_offset = 0;
    std::uint32_t index_count = 0;
    float error = 0.0f;
};

struct MeshData
{
    std::vector<Vertex> vertices;
    std::vector<std::uint32_t> indices;
    std::vector<MeshLod> lods;
};

}
