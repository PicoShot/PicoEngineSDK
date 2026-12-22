#pragma once

#include <pico/core/api.hpp>
#include <pico/core/layer.hpp>

#include <cstddef>
#include <memory>
#include <vector>

namespace pico
{

class PICO_API LayerStack
{
public:
    LayerStack() = default;
    ~LayerStack();

    LayerStack(const LayerStack&) = delete;
    LayerStack& operator=(const LayerStack&) = delete;

    Layer& push_layer(std::unique_ptr<Layer> layer);
    Layer& push_overlay(std::unique_ptr<Layer> layer);

    EventResult dispatch(const Event& event);
    void update(float delta_seconds);
    void render();
    void debug_ui();
    void clear();

private:
    std::vector<std::unique_ptr<Layer>> layers_;
    std::size_t overlay_start_ = 0;
};

}
