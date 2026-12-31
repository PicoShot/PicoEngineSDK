#pragma once

#include <pico/core/api.hpp>
#include <pico/core/result.hpp>
#include <pico/graphics/material/material.hpp>
#include <pico/graphics/mesh/mesh.hpp>
#include <pico/graphics/outline.hpp>
#include <pico/graphics/render_layers.hpp>
#include <pico/math/types.hpp>

#include <cstdint>
#include <memory>
#include <optional>
#include <vector>

namespace pico
{

namespace detail
{
class DrawBatches;
class MaterialUsers;
struct GpuObjectData;
struct GpuTransform;
struct RenderSceneAccess;
}

struct RenderObjectId
{
    std::uint32_t index = UINT32_MAX;
    std::uint32_t generation = 0;
    bool operator==(const RenderObjectId&) const = default;
};

struct RenderObjectDesc
{
    MeshRef mesh;
    MaterialRef material;
    Mat4 transform{1.0f};
    std::uint32_t pick_id = 0;
    RenderLayer layer;
    bool pickable = true;
    bool is_movable = false;
    OutlineStyle outline = OutlineStyle::NONE;
};

struct RenderTerrainDesc
{
    MaterialRef material;
    Vec3 position{0.0f};
    std::uint32_t pick_id = 0;
    RenderLayer layer;
    OutlineStyle outline = OutlineStyle::NONE;

    bool operator==(const RenderTerrainDesc&) const = default;
};

class PICO_API RenderScene
{
public:
    RenderScene();
    ~RenderScene();

    RenderScene(const RenderScene&) = delete;
    RenderScene& operator=(const RenderScene&) = delete;

    [[nodiscard]] Result<RenderObjectId> add(const RenderObjectDesc& desc);
    [[nodiscard]] Result<RenderObjectId> add_terrain(const RenderTerrainDesc& desc);
    void remove(RenderObjectId id);
    [[nodiscard]] bool contains(RenderObjectId id) const noexcept;
    [[nodiscard]] std::size_t size() const noexcept { return mesh_count_; }

    void set_transform(RenderObjectId id, const Mat4& transform);
    void set_mesh(RenderObjectId id, MeshRef mesh);
    void set_material(RenderObjectId id, MaterialRef material);
    void set_layer(RenderObjectId id, RenderLayer layer);
    void set_outline(RenderObjectId id, OutlineStyle style);
    [[nodiscard]] bool has_outlined_objects() const noexcept { return outlined_count_ > 0; }

    [[nodiscard]] std::optional<std::uint32_t> pick_id_for_slot(std::uint32_t slot) const noexcept;

private:
    friend struct detail::RenderSceneAccess;

    struct Object
    {
        MeshRef mesh;
        MaterialRef material;
        std::uint32_t generation = 0;
        std::uint32_t pick_id = 0;
        RenderLayer layer;
        bool pickable = true;
        bool is_movable = false;
        bool is_moving = false;
        OutlineStyle outline = OutlineStyle::NONE;
        bool alive = false;
    };

    [[nodiscard]] Result<RenderObjectId> add_object(Object added, const Mat4& transform);
    [[nodiscard]] std::uint32_t take_slot();
    [[nodiscard]] std::uint32_t gpu_flags(std::uint32_t index) const noexcept;
    [[nodiscard]] Object* find(RenderObjectId id, const char* operation);
    void mark_dirty(std::uint32_t index);
    void add_transparent(std::uint32_t index);
    void remove_transparent(std::uint32_t index);
    void rebatch(std::uint32_t index);
    void sync_material_states();
    void assign_outline(Object& object, OutlineStyle style) noexcept;

    std::vector<Object> objects_;
    std::vector<detail::GpuObjectData> gpu_data_;
    std::vector<detail::GpuTransform> previous_worlds_;
    std::vector<std::uint32_t> free_slots_;
    std::vector<std::uint32_t> dirty_;
    std::vector<std::uint8_t> is_dirty_;
    std::vector<std::uint32_t> moved_;
    std::vector<std::uint8_t> is_moved_;
    std::vector<std::uint32_t> taken_dirty_;
    std::vector<std::uint32_t> transparent_slots_;
    std::vector<std::uint32_t> transparent_pos_;
    std::size_t mesh_count_ = 0;
    std::size_t outlined_count_ = 0;
    std::unique_ptr<detail::MaterialUsers> material_users_;
    std::unique_ptr<detail::DrawBatches> batches_;
};

}
