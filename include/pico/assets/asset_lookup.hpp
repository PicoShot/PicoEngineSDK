#pragma once

#include <pico/assets/asset_catalog.hpp>
#include <pico/assets/asset_reference.hpp>
#include <pico/core/result.hpp>

namespace pico
{

class AssetManager;

[[nodiscard]] Result<AssetEntry> find_asset(const AssetManager& assets, const AssetReference& reference,
                                            AssetKind kind);
[[nodiscard]] Result<AssetEntry> find_material(const AssetManager& assets, const AssetReference& reference);
[[nodiscard]] Result<AssetEntry> find_physics_material(const AssetManager& assets, const AssetReference& reference);
[[nodiscard]] Result<AssetEntry> find_sound(const AssetManager& assets, const AssetReference& reference);
[[nodiscard]] Result<AssetEntry> find_terrain(const AssetManager& assets, const AssetReference& reference);
[[nodiscard]] Result<AssetEntry> find_input_actions(const AssetManager& assets, const AssetReference& reference);

}
