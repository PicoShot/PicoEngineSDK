#pragma once

#include <pico/core/result.hpp>
#include <pico/profiling/sampling/detail/sampled_stacks.hpp>

#include <atomic>
#include <chrono>
#include <cstddef>
#include <memory>
#include <thread>

namespace pico::profiler::detail
{

class SuspendedThreadStack;

class StackSampler
{
public:
    [[nodiscard]] static Result<std::unique_ptr<StackSampler>> start_on_current_thread(double max_seconds);
    ~StackSampler();

    StackSampler(const StackSampler&) = delete;
    StackSampler& operator=(const StackSampler&) = delete;

    [[nodiscard]] SampledStacks finish();
    [[nodiscard]] bool reached_time_limit() const noexcept { return elapsed_seconds() >= max_seconds_; }
    [[nodiscard]] double elapsed_seconds() const noexcept;
    [[nodiscard]] std::size_t sample_count() const noexcept { return sample_count_.load(std::memory_order_relaxed); }

private:
    StackSampler(std::unique_ptr<SuspendedThreadStack> target, double max_seconds);
    void sample_until_stopped(std::stop_token stop);

    std::unique_ptr<SuspendedThreadStack> target_;
    SampledStacks stacks_;
    std::atomic<std::size_t> sample_count_{0};
    std::chrono::steady_clock::time_point started_ = std::chrono::steady_clock::now();
    double max_seconds_;
    std::jthread worker_;
};

}
