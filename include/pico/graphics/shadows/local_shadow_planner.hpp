#pragma once

#include <pico/core/api.hpp>
#include <pico/core/geometry.hpp>
#include <pico/graphics/detail/gpu_scene_data.hpp>
#include <pico/graphics/light.hpp>
#include <pico/graphics/shadows/frustum.hpp>
#include <pico/graphics/shadows/local_shadow_projection.hpp>
#include <pico/graphics/shadows/shadow_casters.hpp>
#include <pico/graphics/shadows/shadow_raster.hpp>
#include <pico/graphics/shadows/shadow_tile_allocator.hpp>
#include <pico/math/types.hpp>

#include <array>
#include <cstdint>
#include <span>
#include <unordered_map>
#include <vector>

namespace pico
{
class JobSystem;
}

namespace pico::detail
{

struct ShadowViewer
{
    Frustum frustum;
    Vec3 position{0.0f};
    float pixel_scale = 1.0f;
    bool is_orthographic = false;
};

class LocalShadowPlanner
{
public:
    static constexpr float FADE_SECONDS = 0.3f;

    PICO_API explicit LocalShadowPlanner(std::uint32_t largest_tile) noexcept;

    PICO_API void plan(std::span<const LocalShadowLight> lights, std::span<const ShadowViewer> viewers,
                       float delta_seconds);
    PICO_API void find_outdated(std::span<const ShadowCasterChange> changes, JobSystem& jobs);
    PICO_API void add_outdated_to(ShadowRasters& rasters);
    PICO_API void forget() noexcept;

    [[nodiscard]] std::span<const GpuLocalShadow> tiles() const noexcept { return tiles_; }
    [[nodiscard]] std::int32_t first_tile(std::size_t light) const noexcept { return first_tiles_[light]; }
    [[nodiscard]] std::uint32_t atlas_size() const noexcept { return allocator_.atlas_size(); }
    [[nodiscard]] std::uint32_t largest_tile() const noexcept { return largest_tile_; }

private:
    static constexpr std::uint32_t NO_LIGHT = UINT32_MAX;

    struct Face
    {
        Mat4 view_projection{1.0f};
        Rect tile;
        bool is_drawn = false;
    };

    struct Shadow
    {
        std::array<Face, 6> faces{};
        LocalShadowLight light;
        std::uint32_t light_index = NO_LIGHT;
        std::uint32_t tile_size = 0;
        float strength = 1.0f;
        bool is_kept = false;
    };

    struct Candidate
    {
        std::uint32_t light = 0;
        std::uint32_t tile_size = 0;
        float importance = 0.0f;
    };

    [[nodiscard]] Shadow* find(std::uint64_t id) noexcept;
    void index_shadows();
    [[nodiscard]] Candidate rate(const LocalShadowLight& light, std::uint32_t index,
                                 std::span<const ShadowViewer> viewers);
    void choose_lights(std::span<const LocalShadowLight> lights, std::span<const ShadowViewer> viewers);
    void fit_tile_sizes(std::span<const LocalShadowLight> lights);
    void release_tiles(Shadow& shadow) noexcept;
    [[nodiscard]] bool allocate_tiles(Shadow& shadow, std::uint32_t tile_size) noexcept;
    void remove_finished(float delta_seconds);
    void place_shadows(std::span<const LocalShadowLight> lights, float delta_seconds);
    void repack();
    void write_tiles();

    std::uint32_t largest_tile_ = 0;
    ShadowTileAllocator allocator_;
    std::vector<Candidate> candidates_;
    std::vector<Shadow> shadows_;
    std::unordered_map<std::uint64_t, std::uint32_t> shadow_slots_;
    std::vector<std::uint64_t> waiting_;
    std::vector<std::uint64_t> was_waiting_;
    std::vector<std::int32_t> first_tiles_;
    std::vector<GpuLocalShadow> tiles_;
};

}
