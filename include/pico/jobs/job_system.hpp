#pragma once

#include <pico/core/api.hpp>
#include <pico/jobs/detail/worker_group.hpp>
#include <pico/jobs/job_handle.hpp>
#include <pico/jobs/job_lane.hpp>

#include <atomic>
#include <cstddef>
#include <memory>
#include <span>
#include <type_traits>
#include <utility>

namespace pico
{

struct JobSystemDesc
{
    std::size_t frame_workers = 0;
    std::size_t background_workers = 0;
};

struct JobOptions
{
    JobLane lane = JobLane::BACKGROUND;
    std::span<const JobHandle> after;
};

class PICO_API JobSystem
{
public:
    explicit JobSystem(const JobSystemDesc& desc = {});
    ~JobSystem();

    JobSystem(const JobSystem&) = delete;
    JobSystem& operator=(const JobSystem&) = delete;

    template <class Function> auto submit(Function&& function, const JobOptions& options = {})
    {
        using Stored = std::decay_t<Function>;
        using Value = std::invoke_result_t<Stored&>;
        auto job = std::make_shared<detail::JobBody<Stored>>(*this, options.lane, std::forward<Function>(function));
        schedule(job, options.after);
        if constexpr (std::is_void_v<Value>)
        {
            return JobHandle(std::move(job));
        }
        else
        {
            return JobFuture<Value>(std::move(job));
        }
    }

    template <class Body> void parallel_for(std::size_t count, std::size_t batch_size, Body&& body)
    {
        using Target = std::remove_reference_t<Body>;
        detail::ParallelBatch batch(
            count, batch_size,
            [](void* context, std::size_t begin, std::size_t end) { (*static_cast<Target*>(context))(begin, end); },
            const_cast<void*>(static_cast<const void*>(std::addressof(body))));
        run_batch(batch);
    }

    [[nodiscard]] std::size_t worker_count(JobLane lane) const noexcept { return workers(lane).worker_count(); }
    [[nodiscard]] std::size_t parallel_width() const noexcept;

private:
    friend class JobHandle;
    friend class detail::WorkerGroup;

    void schedule(const std::shared_ptr<detail::JobState>& job, std::span<const JobHandle> after);
    void run_batch(detail::ParallelBatch& batch);
    void run_if_unclaimed(detail::JobState& job);
    void run_claimed(detail::JobState& job);
    void finish(const std::shared_ptr<detail::JobState>& job);
    [[nodiscard]] detail::WorkerGroup& workers(JobLane lane) noexcept;
    [[nodiscard]] const detail::WorkerGroup& workers(JobLane lane) const noexcept;

    std::atomic<std::size_t> unfinished_jobs_{0};
    detail::WorkerGroup frame_workers_;
    detail::WorkerGroup background_workers_;
};

}
