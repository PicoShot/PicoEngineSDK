#pragma once

#include <pico/core/api.hpp>
#include <pico/graphics/render_layers.hpp>
#include <pico/math/types.hpp>

#include <cstdint>
#include <limits>
#include <span>
#include <vector>

namespace pico
{
class JobSystem;
class RenderScene;
}

namespace pico::detail
{

struct ShadowCaster
{
    Vec4 sphere{0.0f};
    std::uint64_t transform_hash = 0;
    std::uint32_t batch = 0;
    std::uint32_t mesh = 0;
    std::uint32_t material = 0;
    RenderLayerMask layers = 0;
    bool is_shown = false;
    bool casts = false;
    bool is_moving = false;
    bool is_animated = false;

    [[nodiscard]] bool changes_every_frame() const noexcept { return is_moving || is_animated; }
    bool operator==(const ShadowCaster&) const = default;
};

struct ShadowCasterChange
{
    ShadowCaster before;
    ShadowCaster after;
    std::uint32_t slot = 0;
    float largest_texel = std::numeric_limits<float>::infinity();
    bool is_only_detail = false;
};

class ShadowCasters
{
public:
    static constexpr std::uint32_t FRAMES_UNTIL_STILL = 60;

    PICO_API void update(RenderScene& scene, JobSystem& jobs, bool is_scene_start = false);
    void set_ground_changes(std::span<const ShadowCasterChange> changes) noexcept { ground_changes_ = changes; }

    [[nodiscard]] std::span<const ShadowCasterChange> changes() const noexcept { return changes_; }
    [[nodiscard]] std::span<const ShadowCasterChange> ground_changes() const noexcept { return ground_changes_; }
    [[nodiscard]] std::span<const std::uint32_t> moving_slots() const noexcept { return moving_; }
    [[nodiscard]] std::span<const ShadowCaster> all() const noexcept { return casters_; }
    [[nodiscard]] const ShadowCaster& caster(std::uint32_t slot) const noexcept { return casters_[slot]; }

private:
    void grow(std::size_t slots);
    void read_changed_objects(RenderScene& scene, JobSystem& jobs);
    void collect_changes();
    void report_animated_casters();
    void settle_objects_that_stopped(RenderScene& scene, bool is_scene_start);

    std::vector<ShadowCaster> casters_;
    std::vector<std::uint32_t> last_moved_;
    std::vector<std::uint8_t> is_listed_;
    std::vector<std::uint8_t> has_moved_;
    std::vector<std::uint32_t> moving_;
    std::vector<std::uint32_t> touched_;
    std::vector<ShadowCasterChange> read_;
    std::vector<ShadowCasterChange> changes_;
    std::span<const ShadowCasterChange> ground_changes_;
    std::uint32_t frame_ = 0;
};

}
