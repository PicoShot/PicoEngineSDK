#pragma once

#include <pico/graphics/passes/environment/environment_sky.hpp>

#include <cstdint>
#include <optional>

namespace pico::detail
{

struct SkyLightingSteps
{
    std::uint32_t first = 0;
    std::uint32_t end = 0;
};

class SkyLightingSchedule
{
public:
    explicit SkyLightingSchedule(std::uint32_t step_count) noexcept;

    [[nodiscard]] SkyLightingSteps next(const EnvironmentSky& sky);
    [[nodiscard]] const EnvironmentSky& refreshed_sky() const noexcept { return *refreshed_sky_; }

private:
    std::uint32_t step_count_;
    std::uint32_t next_step_;
    std::optional<EnvironmentSky> refreshed_sky_;
};

}
