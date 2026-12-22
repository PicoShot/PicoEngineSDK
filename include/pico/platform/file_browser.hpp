#pragma once

#include <pico/core/api.hpp>
#include <pico/core/result.hpp>

#include <filesystem>

namespace pico
{

[[nodiscard]] PICO_API Result<> reveal_in_file_browser(const std::filesystem::path& path);
[[nodiscard]] PICO_API Result<> open_folder_in_file_browser(const std::filesystem::path& folder);
[[nodiscard]] PICO_API Result<> open_with_default_application(const std::filesystem::path& file);

}
