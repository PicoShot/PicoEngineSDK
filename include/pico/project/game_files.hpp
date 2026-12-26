#pragma once

#include <pico/core/api.hpp>

#include <filesystem>
#include <string_view>

namespace pico
{

inline constexpr std::string_view GAME_LIBRARY_FILENAME = "Game.dll";

struct GameFiles
{
    std::filesystem::path executable;
    std::filesystem::path package;
    std::filesystem::path library;
};

[[nodiscard]] PICO_API GameFiles game_files_of(const std::filesystem::path& executable);

}
