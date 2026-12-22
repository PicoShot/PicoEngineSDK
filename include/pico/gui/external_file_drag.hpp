#pragma once

#include <pico/core/api.hpp>

#include <glm/vec2.hpp>

#include <string>
#include <string_view>

namespace pico::gui
{

class PICO_API ExternalFileDrag
{
public:
    void hover(glm::vec2 position);
    void add_dropped_file(std::string_view path);
    void finish();
    void submit_source();

    [[nodiscard]] bool active() const noexcept { return phase_ != Phase::Idle; }

private:
    enum class Phase
    {
        Idle,
        Hovering,
        Dropping,
        Releasing
    };

    void cancel();

    Phase phase_ = Phase::Idle;
    std::string dropped_paths_;
};

}
