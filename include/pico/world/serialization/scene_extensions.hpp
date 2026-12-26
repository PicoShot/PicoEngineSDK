#pragma once

#include <string_view>

namespace pico
{

inline constexpr std::string_view SCENE_EXTENSION = ".pscene";
inline constexpr std::string_view PREFAB_EXTENSION = ".pfab";

[[nodiscard]] constexpr bool is_scene_or_prefab(std::string_view path) noexcept
{
    return path.ends_with(SCENE_EXTENSION) || path.ends_with(PREFAB_EXTENSION);
}

}
