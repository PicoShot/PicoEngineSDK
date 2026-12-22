#pragma once

#include <pico/platform/system_usage.hpp>

#include <cstdint>
#include <memory>

namespace pico::detail
{

class SystemCounters
{
public:
    explicit SystemCounters(std::uint64_t gpu_luid);
    ~SystemCounters();

    SystemCounters(const SystemCounters&) = delete;
    SystemCounters& operator=(const SystemCounters&) = delete;

    [[nodiscard]] SystemUsage sample();

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

}
