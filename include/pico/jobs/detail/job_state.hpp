#pragma once

#include <pico/jobs/job_lane.hpp>

#include <atomic>
#include <cstdint>
#include <memory>
#include <mutex>
#include <optional>
#include <type_traits>
#include <utility>
#include <vector>

namespace pico
{
class JobSystem;
}

namespace pico::detail
{

enum class JobPhase : std::uint32_t
{
    BLOCKED,
    READY,
    RUNNING,
    DONE,
};

class JobState
{
public:
    JobState(JobSystem& system, JobLane lane) noexcept : system_(system), lane_(lane) {}
    virtual ~JobState() = default;

    JobState(const JobState&) = delete;
    JobState& operator=(const JobState&) = delete;

    [[nodiscard]] JobSystem& system() const noexcept { return system_; }
    [[nodiscard]] JobLane lane() const noexcept { return lane_; }
    [[nodiscard]] JobPhase phase() const noexcept { return phase_.load(std::memory_order_acquire); }
    [[nodiscard]] bool is_done() const noexcept { return phase() == JobPhase::DONE; }
    void wait_while(JobPhase observed) const noexcept { phase_.wait(observed, std::memory_order_acquire); }

    static void add_prerequisite(const std::shared_ptr<JobState>& job, const std::shared_ptr<JobState>& prerequisite);
    [[nodiscard]] bool release_prerequisite() noexcept;
    [[nodiscard]] std::shared_ptr<JobState> unfinished_prerequisite();

    [[nodiscard]] bool try_start() noexcept;
    [[nodiscard]] std::vector<std::shared_ptr<JobState>> run_to_completion();

protected:
    virtual void execute() = 0;

private:
    JobSystem& system_;
    std::mutex links_mutex_;
    std::vector<std::shared_ptr<JobState>> prerequisites_;
    std::vector<std::shared_ptr<JobState>> successors_;
    std::atomic<std::uint32_t> unreleased_prerequisites_{1};
    std::atomic<JobPhase> phase_{JobPhase::BLOCKED};
    JobLane lane_;
};

template <class Value> class JobValueState : public JobState
{
public:
    using JobState::JobState;

    [[nodiscard]] Value take()
    {
        Value value = std::move(*value_);
        value_.reset();
        return value;
    }

    void abandon_result() noexcept { settle(); }

protected:
    void publish(Value&& value) { value_.emplace(std::move(value)); }

    void settle() noexcept
    {
        const bool other_side_settled = settled_.exchange(true, std::memory_order_acq_rel);
        if (other_side_settled)
        {
            value_.reset();
        }
    }

private:
    std::optional<Value> value_;
    std::atomic<bool> settled_{false};
};

template <class Function, class Value = std::invoke_result_t<Function&>>
class JobBody final : public JobValueState<Value>
{
public:
    template <class Source>
    JobBody(JobSystem& system, JobLane lane, Source&& function)
        : JobValueState<Value>(system, lane), function_(std::forward<Source>(function))
    {
    }

private:
    void execute() override
    {
        this->publish((*function_)());
        function_.reset();
        this->settle();
    }

    std::optional<Function> function_;
};

template <class Function> class JobBody<Function, void> final : public JobState
{
public:
    template <class Source>
    JobBody(JobSystem& system, JobLane lane, Source&& function)
        : JobState(system, lane), function_(std::forward<Source>(function))
    {
    }

private:
    void execute() override
    {
        (*function_)();
        function_.reset();
    }

    std::optional<Function> function_;
};

}
