#pragma once

#include <pico/math/types.hpp>

#include <optional>

namespace pico::detail
{

class Motion
{
public:
    void follow(const Vec3& position, float delta_seconds) noexcept;
    void forget() noexcept { *this = {}; }

    [[nodiscard]] const Vec3& velocity() const noexcept { return velocity_; }

private:
    std::optional<Vec3> last_position_;
    Vec3 velocity_{0.0f};
    bool measured_ = false;
};

}
