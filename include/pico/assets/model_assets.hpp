#pragma once

#include <pico/core/api.hpp>
#include <pico/assets/asset_id.hpp>
#include <pico/assets/asset_manager.hpp>
#include <pico/graphics/model/model.hpp>
#include <pico/graphics/model/model_upload.hpp>

#include <cstdint>
#include <filesystem>
#include <future>
#include <map>
#include <memory>
#include <optional>

namespace pico
{

class MaterialAssets;
class ModelLibrary;

enum class ModelLoadState : std::uint8_t
{
    LOADING,
    READY,
    FAILED,
};

class ModelSlot
{
public:
    [[nodiscard]] ModelLoadState state() const noexcept { return state_; }
    [[nodiscard]] const ModelRef& model() const noexcept { return model_; }
    [[nodiscard]] std::uint64_t revision() const noexcept { return revision_; }

private:
    friend class ModelAssets;
    ModelLoadState state_ = ModelLoadState::LOADING;
    ModelRef model_;
    std::uint64_t revision_ = 0;
};

using ModelHandle = std::shared_ptr<const ModelSlot>;

class PICO_API ModelAssets
{
public:
    static constexpr std::uint64_t UPLOAD_BYTES_PER_FRAME = 8ull * 1024 * 1024;

    ModelAssets(AssetManager& assets, ModelLibrary& models, MaterialAssets& materials) noexcept
        : assets_(assets), models_(models), materials_(materials)
    {
    }

    ModelAssets(const ModelAssets&) = delete;
    ModelAssets& operator=(const ModelAssets&) = delete;

    [[nodiscard]] ModelHandle acquire(AssetId id);
    void update();

private:
    using PendingAsset = JobFuture<Result<AssetHandle<ModelAsset>>>;

    struct TrackedModel
    {
        std::weak_ptr<ModelSlot> slot;
        std::optional<std::filesystem::file_time_type> cooked_write_time;
        PendingAsset decoding;
        std::optional<ModelUpload> upload;
    };

    void begin_load(AssetId id, TrackedModel& tracked);
    [[nodiscard]] bool can_find_missing_replacement(const TrackedModel& tracked) const;
    void reload_changed_models();
    void begin_decoded_uploads();
    void advance_uploads();
    static void publish(ModelSlot& slot, ModelRef model);
    static void fail(AssetId id, ModelSlot& slot, const Error& error);

    AssetManager& assets_;
    ModelLibrary& models_;
    MaterialAssets& materials_;
    std::map<AssetId, TrackedModel> tracked_;
    std::uint64_t observed_catalog_revision_ = 0;
};

}
