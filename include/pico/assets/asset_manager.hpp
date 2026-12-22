#pragma once

#include <pico/core/api.hpp>
#include <pico/assets/asset_catalog.hpp>
#include <pico/assets/asset_reference.hpp>
#include <atomic>
#include <filesystem>
#include <pico/jobs/serial_job_queue.hpp>
#include <memory>
#include <optional>
#include <variant>

namespace pico
{
class FileSystem;
struct ModelAsset;
struct ShaderAsset;
struct TextureAsset;
struct SceneDocument;
using RawAsset = std::vector<std::byte>;
using AssetKey = std::variant<AssetId, StringId>;

namespace detail
{
struct AssetSlot
{
    std::atomic<std::shared_ptr<const void>> value;
};
template <class T> struct AssetType;
template <> struct AssetType<SceneDocument>
{
    static constexpr auto kind = AssetKind::SCENE;
};
template <> struct AssetType<ModelAsset>
{
    static constexpr auto kind = AssetKind::MODEL;
};
template <> struct AssetType<TextureAsset>
{
    static constexpr auto kind = AssetKind::TEXTURE;
};
template <> struct AssetType<ShaderAsset>
{
    static constexpr auto kind = AssetKind::SHADER;
};
template <> struct AssetType<RawAsset>
{
    static constexpr auto kind = AssetKind::RAW;
};
}

template <class T> class AssetHandle
{
public:
    [[nodiscard]] std::shared_ptr<const T> snapshot() const noexcept
    {
        return std::static_pointer_cast<const T>(slot_->value.load());
    }

private:
    friend class AssetManager;
    explicit AssetHandle(std::shared_ptr<detail::AssetSlot> slot) : slot_(std::move(slot)) {}
    std::shared_ptr<detail::AssetSlot> slot_;
};

class PICO_API AssetManager
{
public:
    AssetManager(const FileSystem& files, JobSystem& jobs);
    ~AssetManager();
    AssetManager(const AssetManager&) = delete;
    AssetManager& operator=(const AssetManager&) = delete;
    [[nodiscard]] Result<> open();
    [[nodiscard]] Result<> refresh(AssetCatalog catalog, std::span<const StringId> changed);
    [[nodiscard]] std::optional<AssetEntry> find_entry(AssetKey key) const;
    [[nodiscard]] std::vector<AssetEntry> find_entries(AssetKind kind) const;
    [[nodiscard]] std::optional<AssetReference> stable_reference(AssetId id) const;
    [[nodiscard]] std::optional<std::filesystem::file_time_type> cooked_write_time(AssetId id) const;
    [[nodiscard]] std::uint64_t catalog_revision() const noexcept;

    template <class T> [[nodiscard]] JobFuture<Result<AssetHandle<T>>> load_async(AssetKey key)
    {
        return loads_.submit(
            [this, key]
            {
                return load_slot(key, detail::AssetType<T>::kind)
                    .transform([](auto slot) { return AssetHandle<T>(std::move(slot)); });
            });
    }
    template <class T> [[nodiscard]] Result<AssetHandle<T>> load(AssetKey key) { return load_async<T>(key).get(); }

private:
    [[nodiscard]] Result<std::shared_ptr<detail::AssetSlot>> load_slot(AssetKey key, AssetKind kind);

    struct Impl;
    std::unique_ptr<Impl> impl_;
    SerialJobQueue loads_;
};
}
