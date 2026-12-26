#pragma once

#include <pico/assets/detail/editable_assets.hpp>
#include <pico/core/api.hpp>
#include <pico/core/result.hpp>
#include <pico/physics/physics_material.hpp>

#include <cstdint>

namespace pico
{

class AssetManager;
class FileSystem;

class PICO_API PhysicsMaterialAssets final : public PhysicsMaterialSource
{
public:
    PhysicsMaterialAssets(FileSystem& files, const AssetManager& assets) noexcept;

    [[nodiscard]] const PhysicsMaterial* find(AssetId material) override { return materials_.find(material); }
    [[nodiscard]] std::uint64_t revision() override { return materials_.revision(); }

    [[nodiscard]] Result<> update(AssetId material, const PhysicsMaterial& values)
    {
        return materials_.update(material, values);
    }
    [[nodiscard]] Result<> save(AssetId material) { return materials_.save(material); }

private:
    detail::EditableAssets<PhysicsMaterial> materials_;
};

}
