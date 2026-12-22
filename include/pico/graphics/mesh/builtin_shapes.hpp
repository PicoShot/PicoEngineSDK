#pragma once

#include <pico/core/api.hpp>
#include <pico/graphics/mesh/vertex.hpp>

#include <cstdint>
#include <optional>
#include <string_view>

namespace pico
{

enum class BuiltinMesh : std::uint8_t
{
    CUBE,
    PLANE,
    QUAD,
    SPHERE,
    CYLINDER,
    CAPSULE,
};

inline constexpr std::uint32_t BUILTIN_MESH_COUNT = 6;

[[nodiscard]] PICO_API std::string_view to_string(BuiltinMesh mesh) noexcept;
[[nodiscard]] PICO_API std::optional<BuiltinMesh> builtin_mesh_from_string(std::string_view name) noexcept;

[[nodiscard]] PICO_API MeshData make_cube();
[[nodiscard]] PICO_API MeshData make_plane(std::uint32_t subdivisions);
[[nodiscard]] PICO_API MeshData make_quad();
[[nodiscard]] PICO_API MeshData make_sphere(std::uint32_t segments, std::uint32_t rings);
[[nodiscard]] PICO_API MeshData make_cylinder(std::uint32_t segments);
[[nodiscard]] PICO_API MeshData make_capsule(std::uint32_t segments, std::uint32_t rings);

[[nodiscard]] PICO_API MeshData make_builtin(BuiltinMesh mesh);

}
