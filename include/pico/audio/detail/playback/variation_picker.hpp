#pragma once

#include <pico/audio/sound.hpp>
#include <pico/core/api.hpp>

#include <cstddef>
#include <map>
#include <optional>
#include <random>

namespace pico::detail
{

class PICO_API VariationPicker
{
public:
    VariationPicker();

    [[nodiscard]] std::optional<AssetId> pick(AssetId sound, const Sound& values);
    [[nodiscard]] float random(float lowest, float highest);

private:
    std::minstd_rand random_;
    std::map<AssetId, std::size_t> last_picked_;
};

}
