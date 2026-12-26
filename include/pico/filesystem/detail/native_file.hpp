#pragma once

#include <pico/core/result.hpp>
#include <pico/filesystem/detail/file_backend.hpp>

#include <filesystem>
#include <memory>
#include <system_error>

namespace pico::detail
{

[[nodiscard]] Result<std::unique_ptr<OpenFile>> open_native_file(const std::filesystem::path& path);
[[nodiscard]] std::error_code replace_native_file(const std::filesystem::path& source,
                                                  const std::filesystem::path& target);

}
