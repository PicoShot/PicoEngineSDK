#pragma once

#include <pico/core/api.hpp>
#include <pico/platform/system_usage.hpp>

#include <chrono>
#include <condition_variable>
#include <cstdint>
#include <mutex>
#include <stop_token>
#include <thread>

namespace pico
{

class PICO_API SystemUsageMonitor
{
public:
    static constexpr std::chrono::milliseconds SAMPLE_INTERVAL{500};

    explicit SystemUsageMonitor(std::uint64_t gpu_luid);

    SystemUsageMonitor(const SystemUsageMonitor&) = delete;
    SystemUsageMonitor& operator=(const SystemUsageMonitor&) = delete;

    [[nodiscard]] SystemUsage latest();

private:
    void sample_while_requested(std::stop_token stop);

    std::uint64_t gpu_luid_;
    std::mutex mutex_;
    std::condition_variable_any changed_;
    bool requested_ = false;
    SystemUsage latest_;
    std::jthread worker_;
};

}
