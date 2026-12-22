#pragma once

#include <pico/core/api.hpp>

#include <filesystem>

namespace pico::detail
{

[[nodiscard]] PICO_API std::filesystem::path engine_cache_folder(const std::filesystem::path& executable_folder,
                                                                 const std::filesystem::path& shared_cache_folder);

}
