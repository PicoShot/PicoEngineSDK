#pragma once

#include <pico/assets/asset_lookup.hpp>
#include <pico/assets/asset_manager.hpp>
#include <pico/core/result.hpp>
#include <pico/log/log.hpp>

#include <cstdint>
#include <map>
#include <optional>
#include <string_view>
#include <utility>

namespace pico::detail
{

template <class T> struct EditableAssetFormat
{
    std::string_view name;
    Result<AssetEntry> (*locate)(const AssetManager&, const AssetReference&);
    Result<T> (*read)(const FileSystem&, std::string_view);
    Result<> (*write)(FileSystem&, std::string_view, const T&);
};

template <class T> class EditableAssets
{
public:
    EditableAssets(FileSystem& files, const AssetManager& assets, const EditableAssetFormat<T>& format) noexcept
        : files_(files), assets_(assets), format_(format), catalog_revision_(assets.catalog_revision())
    {
    }

    [[nodiscard]] const T* find(AssetId id)
    {
        if (id == AssetId{})
        {
            return nullptr;
        }
        follow_catalog();
        auto entry = entries_.find(id);
        if (entry == entries_.end())
        {
            entry = entries_.emplace(id, Entry{.values = read(id)}).first;
        }
        return entry->second.values ? &*entry->second.values : nullptr;
    }

    [[nodiscard]] std::uint64_t revision()
    {
        follow_catalog();
        return revision_;
    }

    [[nodiscard]] Result<> update(AssetId id, const T& values)
    {
        PICO_TRY(format_.locate(assets_, AssetReference::to_asset(id)));
        auto& entry = entries_[id];
        if (entry.values != values)
        {
            entry = {.values = values, .unsaved = true};
            ++revision_;
        }
        return {};
    }

    [[nodiscard]] Result<> save(AssetId id)
    {
        PICO_TRY_ASSIGN(const auto location, format_.locate(assets_, AssetReference::to_asset(id)));
        const auto entry = entries_.find(id);
        if (entry == entries_.end() || !entry->second.values)
        {
            return make_error(ErrorCode::INVALID_STATE, "The {} '{}' must be loaded before saving", format_.name,
                              location.path);
        }
        PICO_TRY(format_.write(files_, location.path, *entry->second.values));
        entry->second.unsaved = false;
        return {};
    }

private:
    struct Entry
    {
        std::optional<T> values;
        bool unsaved = false;
    };

    void follow_catalog()
    {
        const auto catalog_revision = assets_.catalog_revision();
        if (std::exchange(catalog_revision_, catalog_revision) != catalog_revision)
        {
            read_changed_files();
        }
    }

    [[nodiscard]] std::optional<T> read(AssetId id) const
    {
        const auto entry = format_.locate(assets_, AssetReference::to_asset(id));
        if (!entry)
        {
            PICO_LOG_WARN("A used {} asset is missing: {}", format_.name, entry.error());
            return std::nullopt;
        }
        auto values = format_.read(files_, entry->location());
        if (!values)
        {
            PICO_LOG_WARN("Could not read the {} '{}': {}", format_.name, entry->path, values.error());
            return std::nullopt;
        }
        return std::move(*values);
    }

    void read_changed_files()
    {
        for (auto& [id, entry] : entries_)
        {
            if (entry.unsaved)
            {
                continue;
            }
            if (auto values = read(id); values != entry.values)
            {
                entry.values = std::move(values);
                ++revision_;
            }
        }
    }

    FileSystem& files_;
    const AssetManager& assets_;
    EditableAssetFormat<T> format_;
    std::map<AssetId, Entry> entries_;
    std::uint64_t catalog_revision_ = 0;
    std::uint64_t revision_ = 0;
};

}
