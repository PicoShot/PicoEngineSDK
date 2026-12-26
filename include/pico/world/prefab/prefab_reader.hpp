#pragma once

#include <pico/assets/asset_catalog.hpp>
#include <pico/core/api.hpp>
#include <pico/core/result.hpp>
#include <pico/world/prefab/prefab.hpp>

#include <functional>
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace pico
{

class ComponentRegistry;
class FileSystem;

class PICO_API PrefabReader final : public PrefabSource
{
public:
    using Locate = std::function<std::optional<AssetEntry>(AssetId)>;

    PrefabReader(const FileSystem& files, const ComponentRegistry& components, Locate locate);

    [[nodiscard]] std::shared_ptr<const Prefab> find(AssetId prefab) override;
    void forget_changed_files();
    void clear() noexcept { read_.clear(); }

private:
    struct ReadPrefab
    {
        std::optional<std::string> json;
        std::shared_ptr<const Prefab> prefab;
    };

    [[nodiscard]] std::optional<std::string> read_file(AssetId prefab) const;
    [[nodiscard]] ReadPrefab read(AssetId prefab);
    [[nodiscard]] Result<Prefab> compile(AssetId prefab, const std::string& json);

    const FileSystem& files_;
    const ComponentRegistry& components_;
    Locate locate_;
    std::map<AssetId, ReadPrefab> read_;
    std::vector<AssetId> reading_;
};

}
