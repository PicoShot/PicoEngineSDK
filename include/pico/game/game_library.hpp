#pragma once

#include <pico/core/api.hpp>
#include <pico/core/result.hpp>

#include <filesystem>

namespace pico
{

class GameModule;

class PICO_API GameLibrary
{
public:
    [[nodiscard]] static Result<GameLibrary> load(const std::filesystem::path& path);

    void register_game(GameModule& game) const { register_game_(game); }

private:
    using RegisterGame = void (*)(GameModule& game);

    explicit GameLibrary(RegisterGame register_game) noexcept : register_game_(register_game) {}

    RegisterGame register_game_;
};

}
