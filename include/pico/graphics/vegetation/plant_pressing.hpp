#pragma once

#include <pico/core/api.hpp>
#include <pico/graphics/vegetation/plant_presser.hpp>

#include <memory>

namespace pico
{

class Renderer;

namespace detail
{
class PlantPressSystem;
}

class PICO_API PlantPressing
{
public:
    ~PlantPressing();

    PlantPressing(const PlantPressing&) = delete;
    PlantPressing& operator=(const PlantPressing&) = delete;

    void submit(const PlantPresser& presser);

private:
    friend class Renderer;

    explicit PlantPressing(std::unique_ptr<detail::PlantPressSystem> system) noexcept;

    std::unique_ptr<detail::PlantPressSystem> system_;
};

}
