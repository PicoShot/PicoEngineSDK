#pragma once

#include <pico/core/api.hpp>
#include <pico/jobs/job_system.hpp>

#include <mutex>
#include <span>
#include <type_traits>
#include <utility>

namespace pico
{

class PICO_API SerialJobQueue
{
public:
    explicit SerialJobQueue(JobSystem& jobs, JobLane lane = JobLane::BACKGROUND) noexcept : jobs_(jobs), lane_(lane) {}
    ~SerialJobQueue() { wait_until_idle(); }

    SerialJobQueue(const SerialJobQueue&) = delete;
    SerialJobQueue& operator=(const SerialJobQueue&) = delete;

    template <class Function> auto submit(Function&& function)
    {
        const std::scoped_lock lock(mutex_);
        auto job =
            jobs_.submit(std::forward<Function>(function), {.lane = lane_, .after = std::span(&last_submitted_, 1)});
        if constexpr (std::is_same_v<decltype(job), JobHandle>)
        {
            last_submitted_ = job;
        }
        else
        {
            last_submitted_ = job.handle();
        }
        return job;
    }

    void wait_until_idle();

private:
    JobSystem& jobs_;
    JobLane lane_;
    std::mutex mutex_;
    JobHandle last_submitted_;
};

}
