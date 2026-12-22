#pragma once

#include <pico/core/api.hpp>
#include <pico/core/result.hpp>

#include <filesystem>
#include <string_view>

namespace pico::sdl
{

[[nodiscard]] PICO_API Result<std::filesystem::path> executable_directory();
[[nodiscard]] Result<std::filesystem::path> user_data_directory(std::string_view organization,
                                                                std::string_view application);
[[nodiscard]] PICO_API Result<std::filesystem::path> user_documents_directory();

}
