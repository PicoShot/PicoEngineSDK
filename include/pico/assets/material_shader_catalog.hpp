#pragma once

#include <pico/core/api.hpp>
#include <pico/assets/asset_reference.hpp>

#include <cstdint>
#include <span>
#include <string>
#include <vector>

namespace pico
{

class AssetManager;

struct MaterialShaderInfo
{
    AssetReference reference;
    std::string name;
    std::string path;
};

class PICO_API MaterialShaderCatalog
{
public:
    explicit MaterialShaderCatalog(AssetManager& assets) noexcept : assets_(assets) {}

    [[nodiscard]] std::span<const MaterialShaderInfo> shaders();
    [[nodiscard]] const MaterialShaderInfo* find(const AssetReference& reference);

private:
    void rebuild();

    AssetManager& assets_;
    std::vector<MaterialShaderInfo> shaders_;
    std::uint64_t built_revision_ = UINT64_MAX;
};

}
