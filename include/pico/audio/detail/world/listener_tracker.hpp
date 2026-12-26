#pragma once

#include <pico/audio/detail/playback/listener.hpp>
#include <pico/audio/detail/playback/motion.hpp>

#include <optional>

namespace pico
{
class World;
}

namespace pico::detail
{

class ListenerTracker
{
public:
    [[nodiscard]] std::optional<Listener> update(World& world, float delta_seconds);

private:
    Entity last_entity_;
    Motion motion_;
};

}
