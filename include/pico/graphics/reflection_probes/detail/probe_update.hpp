#pragma once

#include <pico/core/api.hpp>
#include <pico/graphics/reflection_probes/reflection_probe.hpp>
#include <pico/graphics/shadows/shadow_casters.hpp>

#include <cstdint>
#include <optional>
#include <vector>

namespace pico::detail
{

[[nodiscard]] PICO_API bool changes_captured_scene(const ShadowCasterChange& change) noexcept;
[[nodiscard]] PICO_API bool can_refresh(std::uint64_t asked, std::uint64_t frame, const ShadowCasters& casters,
                                        const ReflectionProbeDesc& probe);

class ProbeUpdate
{
public:
    static constexpr std::uint32_t OBJECT_REST_FRAMES = 5;
    static constexpr std::uint32_t OBJECT_LONGEST_WAIT = 240;
    static constexpr std::uint32_t LIGHT_REST_FRAMES = 30;
    static constexpr std::uint32_t MOVE_REST_FRAMES = 10;

    PICO_API void request(std::uint64_t frame) noexcept;
    PICO_API void refresh(std::uint64_t frame) noexcept;
    PICO_API void notice_object(std::uint32_t slot, std::uint64_t frame);
    PICO_API void notice_ground(std::uint64_t frame) noexcept;
    PICO_API void notice_light(std::uint64_t frame) noexcept;
    PICO_API void notice_move(std::uint64_t frame) noexcept;
    PICO_API void clear() noexcept;

    [[nodiscard]] PICO_API bool is_ready(std::uint64_t frame, const ShadowCasters& casters,
                                         const ReflectionProbeDesc& probe) const;
    [[nodiscard]] PICO_API std::uint64_t waiting_since() const noexcept;

private:
    struct Waiting
    {
        std::uint64_t first = 0;
        std::uint64_t last = 0;
    };

    [[nodiscard]] static Waiting extend(const std::optional<Waiting>& waiting, std::uint64_t frame) noexcept;
    [[nodiscard]] bool are_objects_ready(std::uint64_t frame, const ShadowCasters& casters) const;

    std::optional<std::uint64_t> requested_;
    std::optional<std::uint64_t> refreshed_;
    std::optional<Waiting> objects_;
    std::optional<Waiting> lights_;
    std::optional<Waiting> move_;
    std::vector<std::uint32_t> changed_objects_;
};

}
