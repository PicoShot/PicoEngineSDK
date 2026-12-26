#pragma once

#include <pico/core/api.hpp>
#include <pico/core/result.hpp>

#include <filesystem>

namespace pico::detail
{

[[nodiscard]] PICO_API Result<> require_d3d12_runtime(const std::filesystem::path& program_folder,
                                                      const std::filesystem::path& runtime_folder);
[[nodiscard]] Result<> check_d3d12_runtime_files();

}
