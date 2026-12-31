#pragma once

#include <pico/core/api.hpp>
#include <pico/assets/asset_catalog.hpp>
#include <pico/assets/asset_key.hpp>
#include <pico/assets/asset_reference.hpp>
#include <pico/filesystem/file.hpp>
#include <atomic>
#include <filesystem>
#include <pico/jobs/serial_job_queue.hpp>
#include <memory>
#include <optional>
#include <type_traits>
#include <utility>
#include <variant>

namespace pico
{
class FileSystem;
struct AudioClip;
struct ModelAsset;
struct ShaderAsset;
struct TextureAsset;
struct SceneDocument;
using RawAsset = std::vector<std::byte>;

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
template <> struct AssetType<AudioClip>
{
    static constexpr auto kind = AssetKind::AUDIO;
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
    [[nodiscard]] Result<> accept_written_file(AssetId id);
    [[nodiscard]] std::optional<AssetEntry> find_entry(AssetKey key) const;
    [[nodiscard]] std::optional<AssetIdentity> find_identity(AssetKey key) const;
    [[nodiscard]] std::vector<AssetEntry> find_entries(AssetKind kind) const;
    [[nodiscard]] std::optional<AssetReference> stable_reference(AssetId id) const;
    [[nodiscard]] std::optional<std::filesystem::file_time_type> cooked_write_time(AssetId id) const;
    [[nodiscard]] AssetCatalog catalog() const;
    [[nodiscard]] std::uint64_t catalog_revision() const noexcept;

    [[nodiscard]] JobSystem& jobs() const noexcept { return jobs_; }

    template <class T> [[nodiscard]] JobFuture<Result<AssetHandle<T>>> load_async(AssetKey key)
    {
        return loads_.submit(
            [this, key]
            {
                return load_slot(key, detail::AssetType<T>::kind)
                    .transform([](auto slot) { return AssetHandle<T>(std::move(slot)); });
            });
    }
    template <class Reader> [[nodiscard]] auto read_async(AssetKey key, AssetKind kind, Reader reader)
    {
        using Outcome = std::invoke_result_t<Reader&, const File&>;
        return loads_.submit(
            [this, key, kind, reader = std::move(reader)]() mutable -> Outcome
            {
                PICO_TRY_ASSIGN(const auto file, open_file(key, kind));
                return reader(file);
            });
    }

    template <class T> [[nodiscard]] Result<AssetHandle<T>> load(AssetKey key) { return load_async<T>(key).get(); }

private:
    [[nodiscard]] Result<std::shared_ptr<detail::AssetSlot>> load_slot(AssetKey key, AssetKind kind);
    [[nodiscard]] Result<File> open_file(AssetKey key, AssetKind kind) const;

    struct Impl;
    std::unique_ptr<Impl> impl_;
    JobSystem& jobs_;
    SerialJobQueue loads_;
};
}
