#pragma once

#include <cstdint>
#include <filesystem>
#include <functional>
#include <optional>
#include <string>
#include <vector>

namespace pico
{

enum class FileDialogKind : std::uint8_t
{
    OPEN_FILE,
    SAVE_FILE,
    OPEN_FOLDER,
};

struct FileDialogFilter
{
    std::string name;
    std::vector<std::string> extensions;
};

struct FileDialog
{
    FileDialogKind kind = FileDialogKind::OPEN_FILE;
    std::filesystem::path start;
    std::vector<FileDialogFilter> filters;
};

using FileDialogCallback = std::function<void(std::optional<std::filesystem::path>)>;

}
