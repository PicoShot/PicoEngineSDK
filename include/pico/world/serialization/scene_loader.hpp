#pragma once

#include <pico/assets/asset_manager.hpp>
#include <pico/core/api.hpp>
#include <pico/core/result.hpp>
#include <pico/jobs/job_handle.hpp>
#include <pico/world/serialization/scene_assets.hpp>
#include <pico/world/serialization/scene_blueprint.hpp>
#include <pico/world/serialization/scene_content.hpp>
#include <pico/world/serialization/scene_memory.hpp>

#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace pico
{

class ComponentRegistry;
class JobSystem;
struct SceneDocument;

struct LoadedScene
{
    AssetKey requested;
    std::string path;
    SceneBlueprint blueprint;
    SceneContent content;
};

class PICO_API SceneLoader
{
public:
    SceneLoader(AssetManager& assets, const ComponentRegistry& components, JobSystem& jobs,
                const SceneMemories& memories, const SceneContentServices& services = {});
    ~SceneLoader();

    SceneLoader(const SceneLoader&) = delete;
    SceneLoader& operator=(const SceneLoader&) = delete;

    bool request(AssetKey scene);
    void cancel(AssetKey scene);
    void cancel_all();
    void start_over(AssetKey scene);
    void start_all_over();
    void set_game_scene(AssetId scene) noexcept { game_scene_ = scene; }
    void refuse(AssetKey scene);
    void retry_failed() noexcept { failed_.clear(); }

    [[nodiscard]] bool loading() const noexcept { return !pending_.empty(); }
    [[nodiscard]] bool loading(AssetKey scene) const;
    [[nodiscard]] Result<std::optional<LoadedScene>> take_loaded();

private:
    struct PreparedScene
    {
        SceneBlueprint blueprint;
        SceneAssets assets;
    };

    using Preparation = JobFuture<Result<PreparedScene>>;

    struct PendingScene
    {
        AssetKey requested;
        std::optional<AssetEntry> entry;
        JobFuture<Result<AssetHandle<SceneDocument>>> reading;
        std::shared_ptr<const SceneDocument> document;
        Preparation preparing;
        std::optional<SceneBlueprint> blueprint;
        SceneContent content;
    };

    struct FailedScene
    {
        AssetKey requested;
        std::uint64_t catalog_revision = 0;

        bool operator==(const FailedScene&) const = default;
    };

    [[nodiscard]] std::vector<PendingScene>::const_iterator find_pending(AssetKey scene) const;
    [[nodiscard]] PendingScene begin_reading(AssetKey scene) const;
    void start_over(PendingScene& pending);
    void discard(PendingScene pending);
    void drop_finished_preparations();
    [[nodiscard]] Result<bool> advance(PendingScene& pending) const;
    [[nodiscard]] Result<> begin_preparing(PendingScene& pending) const;
    [[nodiscard]] Result<> receive_blueprint(PendingScene& pending) const;

    AssetManager& assets_;
    const ComponentRegistry& components_;
    JobSystem& jobs_;
    const SceneMemories& memories_;
    SceneContentServices services_;
    AssetId game_scene_;
    std::vector<PendingScene> pending_;
    std::vector<FailedScene> failed_;
    std::vector<Preparation> cancelled_;
};

}
