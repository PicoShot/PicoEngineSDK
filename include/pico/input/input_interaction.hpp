#pragma once

#include <cstdint>

namespace pico
{

enum class InteractionType : std::uint8_t
{
    DEFAULT,
    PRESS,
    HOLD,
    TAP,
    MULTI_TAP,
};

enum class PressBehavior : std::uint8_t
{
    PRESS_ONLY,
    RELEASE_ONLY,
    PRESS_AND_RELEASE,
};

struct InputInteraction
{
    InteractionType type = InteractionType::DEFAULT;
    PressBehavior behavior = PressBehavior::PRESS_ONLY;
    float duration = 0.0f;
    float spacing = 0.0f;
    int count = 0;

    bool operator==(const InputInteraction&) const = default;

    static constexpr InputInteraction press(PressBehavior behavior = PressBehavior::PRESS_ONLY)
    {
        return {.type = InteractionType::PRESS, .behavior = behavior};
    }
    static constexpr InputInteraction hold(float seconds = 0.4f)
    {
        return {.type = InteractionType::HOLD, .duration = seconds};
    }
    static constexpr InputInteraction tap(float max_seconds = 0.2f)
    {
        return {.type = InteractionType::TAP, .duration = max_seconds};
    }
    static constexpr InputInteraction multi_tap(int taps = 2, float max_tap_seconds = 0.2f,
                                                float max_gap_seconds = 0.75f)
    {
        return {
            .type = InteractionType::MULTI_TAP, .duration = max_tap_seconds, .spacing = max_gap_seconds, .count = taps};
    }
};

}
