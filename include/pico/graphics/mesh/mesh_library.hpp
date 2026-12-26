#pragma once

#include <pico/core/api.hpp>
#include <pico/core/result.hpp>
#include <pico/graphics/mesh/builtin_shapes.hpp>
#include <pico/graphics/mesh/mesh.hpp>
#include <pico/graphics/mesh/packed_vertex.hpp>
#include <pico/graphics/mesh/vertex.hpp>

#include <array>
#include <memory>
#include <string_view>

namespace nvrhi
{
class ICommandList;
class IDevice;
}

namespace pico
{

class Renderer;

namespace detail
{
class GeometryBuffer;
class MeshTable;
class UploadCommands;
}

class PICO_API MeshLibrary
{
public:
    ~MeshLibrary();

    MeshLibrary(const MeshLibrary&) = delete;
    MeshLibrary& operator=(const MeshLibrary&) = delete;

    [[nodiscard]] Result<MeshRef> create(const MeshData& data, std::string_view name,
                                         std::shared_ptr<const CollisionMesh> collision = {});
    [[nodiscard]] Result<MeshRef> create(const PackedMesh& data, std::string_view name,
                                         std::shared_ptr<const CollisionMesh> collision = {});
    [[nodiscard]] const MeshRef& builtin(BuiltinMesh mesh) const noexcept;

private:
    friend class Renderer;

    [[nodiscard]] static Result<std::unique_ptr<MeshLibrary>> create(nvrhi::IDevice& device);
    MeshLibrary(std::unique_ptr<detail::GeometryBuffer> geometry, std::unique_ptr<detail::MeshTable> table) noexcept;
    [[nodiscard]] const detail::GeometryBuffer& geometry() const noexcept { return *geometry_; }
    [[nodiscard]] const detail::MeshTable& table() const noexcept { return *table_; }
    [[nodiscard]] Result<> upload(nvrhi::ICommandList& commands, detail::UploadCommands& uploads);

    std::unique_ptr<detail::GeometryBuffer> geometry_;
    std::unique_ptr<detail::MeshTable> table_;
    std::array<MeshRef, BUILTIN_MESH_COUNT> builtins_;
};

}
