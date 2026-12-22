#pragma once

#include <pico/core/api.hpp>
#include <pico/profiling/zone_site.hpp>

#include <cstdint>

namespace pico::profiler
{

class PICO_API ScopedZone
{
public:
    explicit ScopedZone(const ZoneSite& site) noexcept;
    ~ScopedZone();

    ScopedZone(const ScopedZone&) = delete;
    ScopedZone& operator=(const ScopedZone&) = delete;

private:
    const ZoneSite* site_ = nullptr;
    std::int64_t start_ns_ = 0;
    std::uint32_t depth_ = 0;
};

}
