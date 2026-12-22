#pragma once

#include <pico/core/api.hpp>
#include <pico/profiling/zone_site.hpp>

#include <source_location>
#include <string_view>

namespace pico::profiler
{

[[nodiscard]] PICO_API const ZoneSite& permanent_zone_site(std::string_view name,
                                                           ZoneCategory category = ZoneCategory::INHERITED,
                                                           std::source_location location = {});

[[nodiscard]] PICO_API std::string_view unqualified_type_name(std::string_view qualified_name) noexcept;

}
