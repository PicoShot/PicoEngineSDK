#pragma once

#include <pico/graphics/renderer.hpp>
#include <pico/world/world.hpp>

#include <vector>

namespace pico::detail
{

struct RenderProxy
{
    RenderObjectId id;
    const Mesh* mesh = nullptr;
    const Material* material = nullptr;
};

template <> inline constexpr bool engine_managed<RenderProxy> = true;

struct WorldRenderBridgeConfig
{
    bool scene_driven_effects = false;
    bool submit_world_cameras = true;
    bool wait_for_pipelines = false;
};

class WorldRenderBridge
{
public:
    WorldRenderBridge(World& world, Renderer& renderer, JobSystem& jobs, WorldRenderBridgeConfig config = {});
    ~WorldRenderBridge();

    WorldRenderBridge(const WorldRenderBridge&) = delete;
    WorldRenderBridge& operator=(const WorldRenderBridge&) = delete;

    void set_submit_world_cameras(bool enabled) noexcept { config_.submit_world_cameras = enabled; }
    void render();

private:
    struct PendingView
    {
        int priority = 0;
        Camera camera;
    };

    void sync_objects();
    void find_woken_and_sleeping();
    void sync_entity(entt::entity entity);
    void submit_cameras();
    void submit_lights();
    void submit_reflection_probes();
    void submit_terrains();
    void submit_waters();
    void submit_plant_pressers();
    void on_render_source_changed(entt::registry& registry, entt::entity entity);
    void on_proxy_destroyed(entt::registry& registry, entt::entity entity);

    World& world_;
    Renderer& renderer_;
    JobSystem& jobs_;
    WorldRenderBridgeConfig config_{};
    SceneId shown_scene_ = SceneId::GAME;
    std::vector<entt::entity> pending_;
    std::vector<entt::entity> awaiting_pipelines_;
    std::vector<PendingView> views_;
    std::vector<PlantPresser> plant_pressers_;
};

}
