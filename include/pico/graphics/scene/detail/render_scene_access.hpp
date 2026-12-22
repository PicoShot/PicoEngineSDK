#pragma once

#include <pico/graphics/detail/gpu_scene_data.hpp>
#include <pico/graphics/scene/detail/draw_batches.hpp>
#include <pico/graphics/scene/render_scene.hpp>

#include <glm/geometric.hpp>

#include <algorithm>
#include <cmath>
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
        return scene.objects_[slot].layers;
    }

    [[nodiscard]] static bool is_pickable(const RenderScene& scene, std::uint32_t slot) noexcept
    {
        return scene.objects_[slot].pickable;
    }

    [[nodiscard]] static bool is_outlined(const RenderScene& scene, std::uint32_t slot) noexcept
    {
        return scene.objects_[slot].outlined;
    }

    [[nodiscard]] static std::span<const std::uint32_t> pending_dirty(const RenderScene& scene) noexcept
    {
        return scene.dirty_;
    }

    [[nodiscard]] static bool world_spheres(const RenderScene& scene, std::uint32_t slot, Vec4& current,
                                            Vec4& previous) noexcept
    {
        const auto& object = scene.objects_[slot];
        if (!object.alive || !object.mesh)
        {
            return false;
        }
        const auto& bounds = object.mesh->bounds();
        const Vec3 center = (bounds.min + bounds.max) * 0.5f;
        const float radius = glm::length(bounds.max - bounds.min) * 0.5f;
        const auto sphere = [&](const Mat4& world)
        {
            const float scale =
                std::sqrt(std::max({glm::dot(Vec3(world[0]), Vec3(world[0])), glm::dot(Vec3(world[1]), Vec3(world[1])),
                                    glm::dot(Vec3(world[2]), Vec3(world[2]))}));
            return Vec4(Vec3(world * Vec4(center, 1.0f)), radius * scale);
        };
        current = sphere(scene.gpu_data_[slot].world);
        previous = sphere(scene.gpu_data_[slot].prev_world);
        return true;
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
                scene.gpu_data_[slot].prev_world = scene.gpu_data_[slot].world;
                scene.mark_dirty(slot);
            }
        }
        scene.moved_.clear();
    }
};

}
