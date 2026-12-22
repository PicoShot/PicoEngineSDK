#pragma once

#include <pico/core/api.hpp>
#include <pico/assets/asset_id.hpp>

#include <map>
#include <optional>

namespace pico
{
class PICO_API AssetRegistry
{
public:
    [[nodiscard]] Result<> add(AssetId id, std::string_view source);
    [[nodiscard]] std::optional<AssetId> find_id(std::string_view source) const;
    [[nodiscard]] std::optional<std::string_view> find_path(AssetId id) const;
    [[nodiscard]] std::size_t size() const noexcept { return paths_.size(); }

    void each_source(auto&& visit) const
    {
        for (const auto& [path, id] : ids_)
            visit(path, id);
    }

private:
    std::map<AssetId, std::string> paths_;
    std::map<std::string, AssetId, std::less<>> ids_;
};
}
