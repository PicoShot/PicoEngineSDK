#pragma once

#include <pico/core/api.hpp>

#include <functional>

namespace pico
{

class Time;

class PICO_API GameControl
{
public:
    GameControl(Time& time, std::function<void()> quit);

    void pause() const noexcept;
    void resume() const noexcept;
    [[nodiscard]] bool paused() const noexcept;

    void quit() const;

private:
    Time* time_;
    std::function<void()> quit_;
};

}
