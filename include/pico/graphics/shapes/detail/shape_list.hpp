#pragma once

#include <pico/graphics/shapes/detail/gpu_shapes.hpp>

#include <cstddef>
#include <span>
#include <vector>

namespace pico::detail
{

template <class Shape> class ShapeList
{
public:
    void add(const Shape& shape, float seconds)
    {
        shapes_.push_back(shape);
        seconds_left_.push_back(seconds);
        channels_ |= channels_of(shape.style);
        has_timed_shapes_ = has_timed_shapes_ || seconds > 0.0f;
    }

    void clear() noexcept
    {
        shapes_.clear();
        seconds_left_.clear();
        channels_ = NO_SHAPE_CHANNELS;
        has_timed_shapes_ = false;
    }

    void finish_frame(float delta_seconds)
    {
        if (!has_timed_shapes_)
        {
            clear();
            return;
        }
        channels_ = NO_SHAPE_CHANNELS;
        std::size_t kept = 0;
        for (std::size_t i = 0; i < shapes_.size(); ++i)
        {
            const float seconds_left = seconds_left_[i] - delta_seconds;
            if (seconds_left_[i] <= 0.0f || seconds_left <= 0.0f)
            {
                continue;
            }
            shapes_[kept] = shapes_[i];
            seconds_left_[kept] = seconds_left;
            channels_ |= channels_of(shapes_[kept].style);
            ++kept;
        }
        shapes_.resize(kept);
        seconds_left_.resize(kept);
        has_timed_shapes_ = kept > 0;
    }

    [[nodiscard]] std::span<const Shape> shapes() const noexcept { return shapes_; }
    [[nodiscard]] ShapeChannelMask channels() const noexcept { return channels_; }

private:
    std::vector<Shape> shapes_;
    std::vector<float> seconds_left_;
    ShapeChannelMask channels_ = NO_SHAPE_CHANNELS;
    bool has_timed_shapes_ = false;
};

}
