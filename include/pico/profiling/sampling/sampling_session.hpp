#pragma once

#include <pico/core/api.hpp>
#include <pico/core/result.hpp>
#include <pico/jobs/job_system.hpp>
#include <pico/profiling/sampling/sampled_profile.hpp>

#include <cstddef>
#include <cstdint>
#include <memory>
#include <optional>

namespace pico::profiler
{

namespace detail
{
class StackSampler;
}

enum class SamplingState : std::uint8_t
{
    IDLE,
    CAPTURING,
    RESOLVING_SYMBOLS,
};

class PICO_API SamplingSession
{
public:
    static constexpr double MAX_CAPTURE_SECONDS = 60.0;

    explicit SamplingSession(JobSystem& jobs);
    ~SamplingSession();

    SamplingSession(const SamplingSession&) = delete;
    SamplingSession& operator=(const SamplingSession&) = delete;

    [[nodiscard]] Result<> start_on_current_thread();
    void stop();
    [[nodiscard]] bool take_finished_profile(SampledProfile& profile);

    [[nodiscard]] SamplingState state() const noexcept;
    [[nodiscard]] std::size_t captured_samples() const noexcept;
    [[nodiscard]] double captured_seconds() const noexcept;

private:
    JobSystem& jobs_;
    std::unique_ptr<detail::StackSampler> sampler_;
    JobFuture<SampledProfile> resolving_;
    double finished_capture_seconds_ = 0.0;
};

}
