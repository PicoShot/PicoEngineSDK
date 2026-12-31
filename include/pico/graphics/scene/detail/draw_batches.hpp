#pragma once

#include <pico/graphics/detail/gpu_scene_data.hpp>
#include <pico/graphics/material/material.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <span>
#include <unordered_map>
#include <vector>

namespace pico
{
class Mesh;
}

namespace pico::detail
{

struct ShaderProgram;
class SurfacePrograms;

enum class RenderBucket : std::uint8_t
{
    OPAQUE = 0,
    ALPHA_TEST = 1,
    TRANSPARENT = 2,
};

[[nodiscard]] constexpr RenderBucket render_bucket(AlphaMode mode) noexcept
{
    switch (mode)
    {
    case AlphaMode::OPAQUE:
        return RenderBucket::OPAQUE;
    case AlphaMode::MASK:
    case AlphaMode::DITHERED:
        return RenderBucket::ALPHA_TEST;
    case AlphaMode::BLEND:
        return RenderBucket::TRANSPARENT;
    }
    return RenderBucket::OPAQUE;
}

enum class DrawGrouping : std::uint8_t
{
    RASTER_STATE,
    PROGRAM,
};

inline constexpr std::array DRAW_GROUPINGS{DrawGrouping::RASTER_STATE, DrawGrouping::PROGRAM};

struct RasterStateDraws
{
    RenderBucket bucket = RenderBucket::OPAQUE;
    bool double_sided = false;
    const SurfacePrograms* surface = nullptr;
    std::uint32_t surface_slot = 0;
    std::uint32_t first_command = 0;
    std::uint32_t command_count = 0;
};

struct ProgramDraws
{
    ShaderProgram* program = nullptr;
    RenderBucket bucket = RenderBucket::OPAQUE;
    bool double_sided = false;
    std::uint32_t first_command = 0;
    std::uint32_t command_count = 0;
};

struct DrawGroupTable
{
    std::vector<std::uint32_t> command_groups;
    std::vector<std::uint32_t> first_commands;
};

class DrawBatches
{
public:
    [[nodiscard]] std::uint32_t assign(std::uint32_t current, const std::shared_ptr<ShaderProgram>& program,
                                       RenderBucket bucket, bool double_sided, const Mesh& mesh);
    void release(std::uint32_t batch) { remove_objects(batch, 1); }
    void add_objects(std::uint32_t batch, std::uint32_t count);
    void remove_objects(std::uint32_t batch, std::uint32_t count);

    void update();

    [[nodiscard]] std::span<const GpuDrawTemplate> commands() const noexcept { return commands_; }
    [[nodiscard]] const DrawGroupTable& group_table(DrawGrouping grouping) const noexcept
    {
        return group_tables_[static_cast<std::size_t>(grouping)];
    }
    [[nodiscard]] std::uint32_t group_count(DrawGrouping grouping) const noexcept
    {
        return static_cast<std::uint32_t>(group_table(grouping).first_commands.size());
    }
    [[nodiscard]] bool groupings_match() const noexcept { return programs_.size() == raster_states_.size(); }
    [[nodiscard]] std::span<const GpuFirstTriangles> first_triangles() const noexcept { return first_triangles_; }
    [[nodiscard]] std::span<const std::uint32_t> level_commands() const noexcept { return level_commands_; }
    [[nodiscard]] std::span<const RasterStateDraws> raster_states() const noexcept { return raster_states_; }
    [[nodiscard]] std::span<const ProgramDraws> programs() const noexcept { return programs_; }
    [[nodiscard]] std::uint32_t instance_count() const noexcept { return instance_count_; }
    [[nodiscard]] bool has_parts() const noexcept { return has_parts_; }
    [[nodiscard]] std::uint64_t revision() const noexcept { return revision_; }

private:
    struct Key
    {
        const ShaderProgram* program = nullptr;
        const Mesh* mesh = nullptr;
        RenderBucket bucket = RenderBucket::OPAQUE;
        bool double_sided = false;
        bool operator==(const Key&) const = default;
    };

    struct KeyHash
    {
        std::size_t operator()(const Key& key) const noexcept;
    };

    struct Batch
    {
        std::shared_ptr<ShaderProgram> program_owner;
        ShaderProgram* program = nullptr;
        const Mesh* mesh = nullptr;
        RenderBucket bucket = RenderBucket::OPAQUE;
        bool double_sided = false;
        std::uint32_t objects = 0;
        std::uint32_t capacity = 0;
        std::uint32_t first_instance = 0;

        [[nodiscard]] Key key() const noexcept { return {program, mesh, bucket, double_sided}; }
    };

    struct Level
    {
        std::uint32_t batch = 0;
        std::uint32_t lod = 0;
        float nearest_distance = 0.0f;
    };

    [[nodiscard]] std::uint32_t acquire(const Key& key, const std::shared_ptr<ShaderProgram>& program);
    [[nodiscard]] DrawGroupTable& mutable_group_table(DrawGrouping grouping) noexcept
    {
        return group_tables_[static_cast<std::size_t>(grouping)];
    }
    void sort_batches();
    void clear_groups();
    [[nodiscard]] bool continues_raster_state(const Batch& batch) const noexcept;
    [[nodiscard]] bool starts_program(const Batch& batch) const noexcept;
    void open_groups(const Batch& batch);
    [[nodiscard]] std::uint32_t surface_slot(const SurfacePrograms* surface) const noexcept;
    void place_instances(Batch& batch);
    void add_levels_of(std::uint32_t id);
    void add_commands_near_to_far();
    void add_command(const Level& level);
    void add_parts(const Level& level);

    std::vector<Batch> batches_;
    std::vector<std::uint32_t> free_;
    std::unordered_map<Key, std::uint32_t, KeyHash> lookup_;
    std::vector<std::uint32_t> order_;
    std::vector<GpuDrawTemplate> commands_;
    std::array<DrawGroupTable, DRAW_GROUPINGS.size()> group_tables_;
    std::vector<std::uint32_t> level_commands_;
    std::vector<GpuFirstTriangles> first_triangles_;
    std::vector<Level> levels_;
    std::vector<RasterStateDraws> raster_states_;
    std::vector<ProgramDraws> programs_;
    std::uint32_t instance_count_ = 0;
    std::uint64_t revision_ = 0;
    bool has_parts_ = false;
    bool dirty_ = false;
};

}
