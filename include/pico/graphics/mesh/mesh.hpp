#pragma once

#include <pico/core/api.hpp>
#include <pico/graphics/lod.hpp>
#include <pico/graphics/mesh/vertex.hpp>
#include <pico/math/aabb.hpp>
#include <pico/math/types.hpp>

#include <array>
#include <cstdint>
#include <memory>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace pico
{

class CollisionMesh;

namespace detail
{
class GeometryBuffer;
class MeshTable;
struct MeshAccess;
struct MeshPlacement;
}

class PICO_API Mesh
{
public:
    ~Mesh();

    Mesh(const Mesh&) = delete;
    Mesh& operator=(const Mesh&) = delete;

    [[nodiscard]] std::string_view name() const noexcept { return name_; }
    [[nodiscard]] std::uint32_t vertex_count() const noexcept { return vertex_count_; }
    [[nodiscard]] std::uint32_t index_count() const noexcept { return lods_[0].index_count; }
    [[nodiscard]] std::uint32_t total_index_count() const noexcept { return total_index_count_; }
    [[nodiscard]] std::uint32_t lod_count() const noexcept { return lod_count_; }
    [[nodiscard]] MeshLod lod(std::uint32_t level) const noexcept
    {
        return lods_[level < lod_count_ ? level : lod_count_ - 1u];
    }
    [[nodiscard]] std::span<const MeshLod> lods() const noexcept { return std::span(lods_).first(lod_count_); }
    [[nodiscard]] std::span<const MeshPart> parts(const MeshLod& level) const noexcept
    {
        return std::span(parts_).subspan(level.first_part, level.part_count);
    }
    [[nodiscard]] const Aabb& bounds() const noexcept { return bounds_; }
    [[nodiscard]] const std::shared_ptr<const CollisionMesh>& collision() const noexcept { return collision_; }

private:
    friend struct detail::MeshAccess;
    Mesh(std::string name, const Aabb& bounds, detail::MeshPlacement placement) noexcept;

    std::string name_;
    Aabb bounds_;
    std::shared_ptr<const CollisionMesh> collision_;
    detail::GeometryBuffer& geometry_;
    detail::MeshTable& table_;
    std::uint32_t first_vertex_;
    std::uint32_t vertex_count_;
    std::uint32_t first_index_;
    std::uint32_t total_index_count_;
    std::uint32_t table_index_;
    std::uint32_t lod_count_;
    std::array<MeshLod, MAX_MESH_LODS> lods_{};
    std::vector<MeshPart> parts_;
};

using MeshRef = std::shared_ptr<const Mesh>;

}
