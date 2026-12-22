#pragma once

#include <pico/core/api.hpp>
#include <pico/jobs/detail/job_state.hpp>

#include <memory>
#include <utility>

namespace pico
{

class PICO_API JobHandle
{
public:
    JobHandle() = default;

    [[nodiscard]] bool valid() const noexcept { return state_ != nullptr; }
    [[nodiscard]] bool is_done() const noexcept { return !state_ || state_->is_done(); }
    void wait() const;

private:
    friend class JobSystem;
    template <class Value> friend class JobFuture;
    explicit JobHandle(std::shared_ptr<detail::JobState> state) noexcept : state_(std::move(state)) {}

    std::shared_ptr<detail::JobState> state_;
};

template <class Value> class JobFuture
{
public:
    JobFuture() = default;
    JobFuture(JobFuture&&) noexcept = default;
    JobFuture& operator=(JobFuture&&) noexcept = default;
    JobFuture(const JobFuture&) = delete;
    JobFuture& operator=(const JobFuture&) = delete;

    [[nodiscard]] bool valid() const noexcept { return state_ != nullptr; }
    [[nodiscard]] bool is_ready() const noexcept { return state_ && state_->is_done(); }
    [[nodiscard]] JobHandle handle() const noexcept { return JobHandle(state_); }
    void wait() const { handle().wait(); }

    [[nodiscard]] Value get()
    {
        wait();
        return std::exchange(state_, nullptr)->take();
    }

private:
    friend class JobSystem;
    explicit JobFuture(std::shared_ptr<detail::JobValueState<Value>> state) noexcept : state_(std::move(state)) {}

    std::shared_ptr<detail::JobValueState<Value>> state_;
};

}
