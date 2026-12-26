#pragma once

#include <pico/audio/detail/playback/listener.hpp>

#include <optional>

namespace pico
{
class World;
}

namespace pico::detail
{

[[nodiscard]] std::optional<Listener> find_listener(World& world);

}
