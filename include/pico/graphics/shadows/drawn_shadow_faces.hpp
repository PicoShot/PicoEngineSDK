#pragma once

#include <pico/graphics/light.hpp>
#include <pico/graphics/shadows/frustum.hpp>
#include <pico/graphics/shadows/local_shadow_projection.hpp>
#include <pico/graphics/shadows/shadow_casters.hpp>

#include <array>
#include <cstdint>
#include <span>

namespace pico
{
class JobSystem;
}

namespace pico::detail
{

class DrawnShadowFaces
{
public:
    void add_light(const LocalShadowLight& light) noexcept;
    void add_face_of_last_light(std::uint32_t face, const Mat4& view_projection) noexcept;

    [[nodiscard]] std::uint64_t find_reached(std::span<const ShadowCasterChange> changes, JobSystem& jobs) const;

private:
    static_assert(MAX_LOCAL_SHADOW_TILES <= 64, "One bit per shadow face must fit in the masks");

    struct Light
    {
        Vec3 position{0.0f};
        float range = 0.0f;
        std::uint64_t faces = 0;
        RenderLayerMask layers = 0;
    };

    [[nodiscard]] std::uint64_t reached_by(const ShadowCaster& caster, std::uint64_t known) const noexcept;

    std::array<Light, MAX_LOCAL_SHADOW_TILES> lights_{};
    std::array<Frustum, MAX_LOCAL_SHADOW_TILES> frustums_{};
    std::uint32_t light_count_ = 0;
    std::uint64_t faces_ = 0;
};

}
