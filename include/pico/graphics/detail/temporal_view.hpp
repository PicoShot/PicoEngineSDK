#pragma once

#include <pico/core/api.hpp>
#include <pico/core/geometry.hpp>
#include <pico/graphics/camera.hpp>

#include <array>
#include <cstdint>

namespace pico::detail
{
class PICO_API TaaJitter
{
public:
    [[nodiscard]] Vec2 sample(std::uint64_t frame, std::uint32_t count) noexcept;

private:
    std::array<Vec2, 32> offsets_{};
    std::uint32_t count_ = 0;
};

struct ViewContinuity
{
    bool view = false;
    bool resolve = false;
};

class PICO_API ViewHistory
{
public:
    [[nodiscard]] ViewContinuity advance(const Camera& camera, Size render_size, std::uint64_t frame,
                                         std::uint32_t resolve_key = 0) noexcept;
    void forget() noexcept { *this = {}; }

private:
    Size render_size_{};
    Vec3 position_{};
    Quat rotation_{1.0f, 0.0f, 0.0f, 0.0f};
    Projection projection_ = Projection::PERSPECTIVE;
    float extent_ = 0.0f;
    float near_plane_ = 0.0f;
    float far_plane_ = 0.0f;
    std::uint32_t resolve_key_ = 0;
    const RenderTexture* target_ = nullptr;
    std::uint64_t frame_ = 0;
};
}
