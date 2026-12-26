#pragma once

#include <pico/core/api.hpp>
#include <pico/core/result.hpp>
#include <pico/graphics/mesh/vertex.hpp>
#include <pico/math/types.hpp>

#include <cstddef>
#include <cstdint>
#include <memory>
#include <span>
#include <string>
#include <vector>

namespace pico
{

class CollisionMesh;
using CollisionMeshRef = std::shared_ptr<const CollisionMesh>;

struct CookedCollision
{
    float unit_scale = 1.0f;
    std::span<const std::byte> convex;
    std::span<const std::byte> triangles;
};

class PICO_API CollisionMesh
{
public:
    enum class Surface : std::uint8_t
    {
        CONVEX,
        TRIANGLES,
    };

    [[nodiscard]] static Result<CollisionMeshRef> build(const MeshData& mesh);
    [[nodiscard]] static Result<CollisionMeshRef> build(std::span<const Vec3> positions,
                                                        std::span<const std::uint32_t> indices);
    [[nodiscard]] static Result<CollisionMeshRef> load(const CookedCollision& cooked);
    [[nodiscard]] static std::string format_version();

    [[nodiscard]] CookedCollision cooked() const noexcept;
    [[nodiscard]] float unit_scale() const noexcept { return unit_scale_; }
    [[nodiscard]] std::size_t triangle_count() const noexcept;
    [[nodiscard]] std::size_t byte_size() const noexcept { return convex_.byte_count + triangles_.byte_count; }
    [[nodiscard]] std::vector<Vec3> wireframe(Surface surface, std::size_t max_lines) const;

private:
    struct alignas(32) Block
    {
        std::byte bytes[32];
    };

    struct Storage
    {
        std::vector<Block> blocks;
        std::size_t byte_count = 0;

        void assign(std::span<const std::byte> source);
        [[nodiscard]] std::span<const std::byte> bytes() const noexcept;
    };

    CollisionMesh() = default;

    Storage convex_;
    Storage triangles_;
    float unit_scale_ = 1.0f;
};

}
