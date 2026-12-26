#pragma once

#include <pico/core/api.hpp>
#include <pico/core/result.hpp>
#include <pico/graphics/model/model_asset.hpp>

#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace pico
{

class File;

[[nodiscard]] PICO_API std::vector<std::byte> serialize(const ModelAsset& asset);
[[nodiscard]] PICO_API Result<ModelAsset> deserialize_model_asset(std::span<const std::byte> data);

[[nodiscard]] PICO_API Result<ModelAsset> read_model_without_texels(const File& file);
[[nodiscard]] PICO_API Result<> read_model_texels(const File& file, ModelAsset& model,
                                                  std::span<const std::uint32_t> first_mips);
[[nodiscard]] PICO_API Result<ModelAsset> read_model(const File& file);

}
