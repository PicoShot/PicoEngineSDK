#pragma once

#include <pico/core/api.hpp>

#include <string_view>

namespace pico
{

struct EngineBuild
{
    std::string_view id;
    std::string_view version;
    std::string_view configuration;
};

[[nodiscard]] PICO_API EngineBuild engine_build() noexcept;

}
