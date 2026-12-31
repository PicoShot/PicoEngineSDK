#pragma once

#include <pico/graphics/detail/gpu_scene_data.hpp>
#include <pico/graphics/scene/detail/draw_batches.hpp>
#include <pico/graphics/scene/detail/surface_bounds.hpp>
#include <pico/graphics/scene/render_scene.hpp>

#include <glm/geometric.hpp>

#include <algorithm>
#include <cmath>
#include <optional>
#include <span>

namespace pico::detail
{

struct RenderSceneAccess
{
    [[nodiscard]] static DrawBatches& batches(RenderScene& scene) noexcept { return *scene.batches_; }
    [[nodiscard]] static const DrawBatches& batches(const RenderScene& scene) noexcept { return *scene.batches_; }

    [[nodiscard]] static std::span<const GpuObjectData> gpu_data(const RenderScene& scene) noexcept
    {
        return scene.gpu_data_;
    }

    [[nodiscard]] static std::span<const GpuTransform> previous_worlds(const RenderScene& scene) noexcept
    {
        return scene.previous_worlds_;
    }

    static void sync_material_states(RenderScene& scene) { scene.sync_material_states(); }

    [[nodiscard]] static std::span<const std::uint32_t> transparent_slots(const RenderScene& scene) noexcept
    {
        return scene.transparent_slots_;
    }

    [[nodiscard]] static const Mesh& object_mesh(const RenderScene& scene, std::uint32_t slot) noexcept
    {
        return *scene.objects_[slot].mesh;
    }

    [[nodiscard]] static const Material& object_material(const RenderScene& scene, std::uint32_t slot) noexcept
    {
        return *scene.objects_[slot].material;
    }

    [[nodiscard]] static RenderLayerMask object_layers(const RenderScene& scene, std::uint32_t slot) noexcept
    {
        return scene.objects_[slot].layer.mask();
    }

    [[nodiscard]] static bool is_pickable(const RenderScene& scene, std::uint32_t slot) noexcept
    {
        return scene.objects_[slot].pickable;
    }

    [[nodiscard]] static bool is_movable(const RenderScene& scene, std::uint32_t slot) noexcept
    {
        return scene.objects_[slot].is_movable;
    }

    [[nodiscard]] static bool is_outlined(const RenderScene& scene, std::uint32_t slot) noexcept
    {
        return scene.objects_[slot].outline != OutlineStyle::NONE;
    }

    [[nodiscard]] static std::span<const std::uint32_t> pending_dirty(const RenderScene& scene) noexcept
    {
        return scene.dirty_;
    }

    [[nodiscard]] static std::optional<Vec4> world_sphere(const RenderScene& scene, std::uint32_t slot) noexcept
    {
        const auto& object = scene.objects_[slot];
        if (!object.alive || !object.mesh)
        {
            return std::nullopt;
        }
        const auto& bounds = object.mesh->bounds();
        const auto& rows = scene.gpu_data_[slot].world.rows;
        const Vec3 center = (bounds.min + bounds.max) * 0.5f;
        const float radius = glm::length(bounds.max - bounds.min) * 0.5f;
        const Vec4 squared_scale = rows[0] * rows[0] + rows[1] * rows[1] + rows[2] * rows[2];
        const float scale = std::sqrt(std::max({squared_scale.x, squared_scale.y, squared_scale.z}));
        const float farthest = (glm::length(center) + radius) * scale;
        return Vec4(Vec4(center, 1.0f) * rows, radius * scale + surface_reach(*object.material).at(farthest));
    }

    static void set_moving(RenderScene& scene, std::uint32_t slot, bool is_moving)
    {
        auto& object = scene.objects_[slot];
        if (object.is_moving != is_moving)
        {
            object.is_moving = is_moving;
            scene.gpu_data_[slot].flags ^= OBJECT_FLAG_MOVING;
            scene.mark_dirty(slot);
        }
    }

    [[nodiscard]] static std::span<const std::uint32_t> take_dirty(RenderScene& scene) noexcept
    {
        for (const auto slot : scene.dirty_)
        {
            scene.is_dirty_[slot] = 0;
        }
        scene.taken_dirty_.swap(scene.dirty_);
        scene.dirty_.clear();
        return scene.taken_dirty_;
    }

    static void commit_transforms(RenderScene& scene) noexcept
    {
        for (const auto slot : scene.moved_)
        {
            scene.is_moved_[slot] = 0;
            if (scene.objects_[slot].alive)
            {
                scene.previous_worlds_[slot] = scene.gpu_data_[slot].world;
                scene.mark_dirty(slot);
            }
        }
        scene.moved_.clear();
    }
};

}
