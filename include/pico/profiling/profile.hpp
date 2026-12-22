#pragma once

#include <pico/core/macros.hpp>
#include <pico/profiling/profiler.hpp>
#include <pico/profiling/scoped_zone.hpp>
#include <pico/profiling/zone_site.hpp>

#include <source_location>

#if defined(PICO_ENABLE_PROFILER)
#define PICO_PROFILE_DETAIL_SCOPE(name, category, id)                                                                  \
    static constexpr ::pico::profiler::ZoneSite PICO_CONCAT(pico_profile_site_,                                        \
                                                            id){name, std::source_location::current(), category};      \
    const ::pico::profiler::ScopedZone PICO_CONCAT(pico_profile_zone_, id)                                             \
    {                                                                                                                  \
        PICO_CONCAT(pico_profile_site_, id)                                                                            \
    }
#define PICO_PROFILE_SCOPE(name) PICO_PROFILE_DETAIL_SCOPE(name, ::pico::profiler::ZoneCategory::INHERITED, __LINE__)
#define PICO_PROFILE_CATEGORY_SCOPE(name, category)                                                                    \
    PICO_PROFILE_DETAIL_SCOPE(name, ::pico::profiler::ZoneCategory::category, __LINE__)
#define PICO_PROFILE_SITE(site)                                                                                        \
    const ::pico::profiler::ScopedZone PICO_CONCAT(pico_profile_zone_, __LINE__)                                       \
    {                                                                                                                  \
        site                                                                                                           \
    }
#define PICO_PROFILE_FUNCTION() PICO_PROFILE_SCOPE(__FUNCTION__)
#define PICO_PROFILE_FRAME() ::pico::profiler::end_frame()
#define PICO_PROFILE_THREAD(name) ::pico::profiler::set_thread_name(name)
#else
#define PICO_PROFILE_SCOPE(name)
#define PICO_PROFILE_CATEGORY_SCOPE(name, category)
#define PICO_PROFILE_SITE(site)
#define PICO_PROFILE_FUNCTION()
#define PICO_PROFILE_FRAME()
#define PICO_PROFILE_THREAD(name)
#endif
