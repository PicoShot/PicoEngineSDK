#pragma once

#include <pico/graphics/frame_pacing/frame_load.hpp>

namespace pico::detail
{

class GeneratedFrameNeed
{
public:
    void update(const FrameLoad& load, double displayed_frame_seconds, double delta_seconds) noexcept;
    [[nodiscard]] bool needed() const noexcept { return needed_; }

private:
    bool needed_ = true;
    double changing_for_seconds_ = 0.0;
};

}
