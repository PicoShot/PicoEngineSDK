#pragma once

#include <pico/math/aabb.hpp>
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
    float occlusion = 1.0f;
};

struct MeshLod
{
    std::uint32_t index_offset = 0;
    std::uint32_t index_count = 0;
    float error = 0.0f;
    std::uint32_t first_part = 0;
    std::uint32_t part_count = 0;
};

struct MeshPart
{
    std::uint32_t index_offset = 0;
    std::uint32_t index_count = 0;
    Aabb bounds;
};

struct MeshData
{
    std::vector<Vertex> vertices;
    std::vector<std::uint32_t> indices;
    std::vector<MeshLod> lods;
    std::vector<MeshPart> parts;
};

}
