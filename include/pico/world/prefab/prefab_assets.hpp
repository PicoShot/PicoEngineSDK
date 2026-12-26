#pragma once

#include <pico/core/api.hpp>
#include <pico/world/prefab/prefab.hpp>
#include <pico/world/prefab/prefab_reader.hpp>

#include <cstdint>
#include <memory>
#include <mutex>

namespace pico
{

class AssetManager;
class ComponentRegistry;
class FileSystem;

class PICO_API PrefabAssets final : public PrefabSource
{
public:
    PrefabAssets(const FileSystem& files, const AssetManager& assets, const ComponentRegistry& components);

    [[nodiscard]] std::shared_ptr<const Prefab> find(AssetId prefab) override;
    void clear();

private:
    const AssetManager& assets_;
    std::mutex mutex_;
    PrefabReader reader_;
    std::uint64_t catalog_revision_ = 0;
};

}
