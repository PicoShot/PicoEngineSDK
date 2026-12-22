#pragma once

#include <pico/core/api.hpp>

#include <filesystem>
#include <optional>
#include <string_view>

namespace pico::win32
{

#if defined(_WIN32)
[[nodiscard]] PICO_API std::optional<std::filesystem::path> show_open_folder_dialog(void* owner_window,
                                                                                    std::string_view default_location);
#endif

}
