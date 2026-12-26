#pragma once

#include <pico/assets/asset_id.hpp>
#include <pico/core/hash.hpp>

#include <variant>

namespace pico
{

using AssetKey = std::variant<AssetId, StringId>;

}
