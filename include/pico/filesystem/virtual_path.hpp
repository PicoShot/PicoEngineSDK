#pragma once

#include <pico/core/api.hpp>
#include <pico/core/result.hpp>

#include <string_view>

namespace pico
{

struct VirtualPath
{
    std::string_view prefix;
    std::string_view relative;
};

[[nodiscard]] PICO_API Result<VirtualPath> parse_virtual_path(std::string_view path);

}
