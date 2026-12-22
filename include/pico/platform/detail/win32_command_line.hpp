#pragma once

#include <pico/core/api.hpp>

#include <filesystem>
#include <span>
#include <string>

namespace pico::win32::detail
{

[[nodiscard]] PICO_API std::wstring command_line(const std::filesystem::path& executable,
                                                 std::span<const std::string> arguments);

}
