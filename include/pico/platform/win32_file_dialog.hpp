#pragma once

#include <pico/window/file_dialog.hpp>

#include <filesystem>
#include <optional>

namespace pico::win32
{

#if defined(_WIN32)
[[nodiscard]] std::optional<std::filesystem::path> show_file_dialog(void* owner_window, const FileDialog& dialog);
#endif

}
