#pragma once

#include <pico/graphics/reflection_probes/detail/probe_lighting.hpp>
#include <pico/graphics/reflection_probes/detail/probe_update.hpp>
#include <pico/graphics/reflection_probes/reflection_probe.hpp>

#include <cstdint>

namespace pico::detail
{

struct CapturedScene
{
    ProbeLighting lighting;
    std::uint64_t frame = 0;
    std::uint32_t size = 0;
    bool has_reflections = false;
};

struct ProbeState
{
    ReflectionProbeDesc desc;

    ReflectionPictureRef picture;
    ReflectionPictureRef previous;
    float previous_weight = 0.0f;
    float opacity = 0.0f;

    CapturedScene captured;
    std::uint64_t lights = 0;
    bool has_replaced_bake = false;
    ProbeUpdate update;

    [[nodiscard]] bool shows_bake() const noexcept
    {
        return desc.mode == ReflectionProbeMode::BAKED && !has_replaced_bake;
    }
    void show(ReflectionPictureRef shown, bool at_once) noexcept;
    void hide() noexcept;
    void fade(float delta_seconds) noexcept;
};

[[nodiscard]] std::uint32_t captured_size(const ReflectionProbeDesc& probe, ReflectionProbeSize largest) noexcept;

}
