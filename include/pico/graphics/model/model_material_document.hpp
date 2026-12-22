#pragma once

#include <pico/core/api.hpp>
#include <pico/assets/asset_reference.hpp>
#include <pico/core/result.hpp>
#include <pico/graphics/material/material_document.hpp>
#include <pico/graphics/model/model_asset.hpp>

#include <cstdint>
#include <functional>

namespace pico
{

using ModelTextureLocator = std::function<Result<AssetReference>(std::int32_t texture_index)>;

[[nodiscard]] PICO_API Result<MaterialDocument> model_material_document(const ModelMaterialAsset& material,
                                                                        const ModelTextureLocator& locate_texture);

}
