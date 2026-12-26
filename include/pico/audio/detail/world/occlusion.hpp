#pragma once

#include <pico/audio/detail/playback/listener.hpp>
#include <pico/audio/detail/playback/playing_sound.hpp>
#include <pico/physics/collision_layers.hpp>
#include <pico/physics/physics_queries.hpp>

#include <cstddef>
#include <cstdint>
#include <optional>
#include <vector>

namespace pico
{
class Physics;
}

namespace pico::detail
{

class PlayingSounds;

class Occlusion
{
public:
    static constexpr std::size_t MAX_RAYS_PER_FRAME = 16;

    void set_physics(Physics* physics) noexcept { physics_ = physics; }
    void set_blocking_layers(LayerMask layers) noexcept { blocking_layers_ = layers; }

    void update(PlayingSounds& sounds, const std::optional<Listener>& listener, float delta_seconds);

private:
    void find_sounds_to_check(PlayingSounds& sounds);
    void check(PlayingSound& sound, const Listener& listener);
    [[nodiscard]] bool is_blocked(const PlayingSound& sound, const Listener& listener);

    Physics* physics_ = nullptr;
    LayerMask blocking_layers_;
    std::uint64_t checks_ = 0;
    std::vector<PlayingSound*> to_check_;
    std::vector<QueryHit> hits_;
};

}
