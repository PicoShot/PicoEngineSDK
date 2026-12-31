#pragma once

#include <pico/core/api.hpp>
#include <pico/assets/asset_id.hpp>
#include <pico/core/hash.hpp>

#include <span>
#include <string_view>
#include <vector>

namespace pico
{
enum class AssetKind : std::uint8_t
{
    RAW,
    MODEL,
    TEXTURE,
    SHADER,
    SCENE,
    PREFAB,
    AUDIO
};

[[nodiscard]] PICO_API std::string_view asset_kind_name(AssetKind kind) noexcept;

struct AssetIdentity
{
    AssetId id;
    AssetKind kind{};
};

struct AssetEntry
{
    AssetId id;
    std::string path;
    AssetKind kind{};
    std::uint32_t version = 1;
    std::uint64_t size = 0;
    std::vector<AssetId> dependencies;

    [[nodiscard]] PICO_API std::string location() const;
};

class PICO_API AssetCatalog
{
public:
    static constexpr std::string_view PATH = "cache://catalog.pcat";
    [[nodiscard]] static Result<AssetCatalog> build(std::vector<AssetEntry> entries);
    [[nodiscard]] static Result<AssetCatalog> decode(std::span<const std::byte> data);
    [[nodiscard]] std::vector<std::byte> encode() const;
    [[nodiscard]] const AssetEntry* find(AssetId id) const noexcept;
    [[nodiscard]] const AssetEntry* find(StringId path) const noexcept;
    [[nodiscard]] std::span<const AssetEntry> entries() const noexcept { return entries_; }
    void set_size(AssetId id, std::uint64_t size) noexcept;

private:
    std::vector<AssetEntry> entries_;
    std::vector<std::pair<AssetId, std::size_t>> ids_;
    std::vector<std::pair<StringId, std::size_t>> paths_;
};
}
