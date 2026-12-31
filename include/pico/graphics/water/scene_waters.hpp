#pragma once

#include <pico/core/api.hpp>
#include <pico/graphics/water/water_desc.hpp>

#include <memory>

namespace pico
{

class Renderer;

namespace detail
{
class WaterSystem;
}

class PICO_API SceneWaters
{
public:
    ~SceneWaters();

    SceneWaters(const SceneWaters&) = delete;
    SceneWaters& operator=(const SceneWaters&) = delete;

    void submit(const WaterDesc& water);

private:
    friend class Renderer;

    explicit SceneWaters(std::unique_ptr<detail::WaterSystem> system) noexcept;

    std::unique_ptr<detail::WaterSystem> system_;
};

}
