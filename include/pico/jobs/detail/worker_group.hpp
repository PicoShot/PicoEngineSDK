#pragma once

#include <pico/jobs/detail/job_ring.hpp>
#include <pico/jobs/detail/parallel_batch.hpp>
#include <pico/jobs/job_lane.hpp>

#include <condition_variable>
#include <cstddef>
#include <memory>
#include <mutex>
#include <thread>
#include <vector>

namespace pico::detail
{

class WorkerGroup
{
public:
    WorkerGroup(JobLane lane, std::size_t worker_count);
    ~WorkerGroup();

    WorkerGroup(const WorkerGroup&) = delete;
    WorkerGroup& operator=(const WorkerGroup&) = delete;

    [[nodiscard]] static JobLane current_lane() noexcept;
    [[nodiscard]] std::size_t worker_count() const noexcept { return workers_.size(); }

    void push(std::shared_ptr<JobState> job);
    void run_batch(ParallelBatch& batch);

private:
    void work(std::size_t worker_index);
    void help_with(ParallelBatch& batch, std::unique_lock<std::mutex>& lock);
    void wait_for_work(std::unique_lock<std::mutex>& lock);
    void remove_batch(ParallelBatch& batch);
    [[nodiscard]] ParallelBatch* find_joinable_batch() const noexcept;
    [[nodiscard]] bool has_work() const noexcept { return !jobs_.empty() || find_joinable_batch() != nullptr; }

    std::mutex mutex_;
    std::condition_variable work_available_;
    std::condition_variable helper_left_;
    JobRing jobs_;
    std::vector<ParallelBatch*> batches_;
    std::size_t sleeping_workers_ = 0;
    bool stopping_ = false;
    JobLane lane_;
    std::vector<std::thread> workers_;
};

}
