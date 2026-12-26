#pragma once

#include <pico/audio/detail/mixer/reverb_settings.hpp>
#include <pico/audio/detail/playback/listener.hpp>

#include <optional>

namespace pico
{
class World;
}

namespace pico::detail
{

[[nodiscard]] ReverbSettings blend_reverb_zones(World& world, const Vec3& position);

class ReverbZones
{
public:
    [[nodiscard]] const ReverbSettings& update(World& world, const std::optional<Listener>& listener,
                                               float delta_seconds);

private:
    ReverbSettings current_;
};

}
