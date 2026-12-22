#pragma once

#include <pico/core/api.hpp>
#include <pico/assets/asset_id.hpp>
#include <pico/core/result.hpp>

#include <string>
#include <string_view>

namespace pico
{

struct AssetReference
{
    AssetId id;
    std::string path;

    [[nodiscard]] static AssetReference to_asset(AssetId asset) { return {.id = asset, .path = {}}; }
    [[nodiscard]] static AssetReference to_path(std::string_view virtual_path)
    {
        return {.id = {}, .path = std::string(virtual_path)};
    }
    [[nodiscard]] PICO_API static AssetReference to_stable(AssetId asset, std::string_view virtual_path);
    [[nodiscard]] PICO_API static Result<AssetReference> parse(std::string_view text);

    [[nodiscard]] bool empty() const noexcept { return !is_asset() && !is_path(); }
    [[nodiscard]] bool is_asset() const noexcept { return id != AssetId{}; }
    [[nodiscard]] bool is_path() const noexcept { return !path.empty(); }
    [[nodiscard]] PICO_API std::string to_string() const;

    bool operator==(const AssetReference&) const = default;
};

}
