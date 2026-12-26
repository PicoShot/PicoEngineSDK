#pragma once

#include <pico/core/api.hpp>
#include <pico/math/types.hpp>

#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>

namespace pico
{
struct Camera;

namespace gui
{
class ViewportScope;

struct DragHandle
{
    Vec3 position{0.0f};
    Vec3 axis{0.0f, 1.0f, 0.0f};
};

enum class HandleDragPhase : std::uint8_t
{
    MOVING,
    FINISHED,
    CANCELLED,
};

struct HandleDrag
{
    std::size_t handle = 0;
    float distance = 0.0f;
    HandleDragPhase phase = HandleDragPhase::MOVING;
};

class PICO_API DragHandles
{
public:
    std::optional<HandleDrag> draw(const ViewportScope& scope, const Camera& camera,
                                   std::span<const DragHandle> handles, unsigned target = 0);

    [[nodiscard]] bool dragging() const noexcept { return grabbed_.has_value(); }

private:
    struct Grab
    {
        std::size_t handle = 0;
        DragHandle start;
        float offset = 0.0f;
        float distance = 0.0f;
        unsigned target = 0;
    };

    std::optional<Grab> grabbed_;
    int frame_ = -1;
};

}
}
