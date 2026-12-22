#pragma once

#include <pico/jobs/detail/job_state.hpp>

#include <cstddef>
#include <memory>
#include <vector>

namespace pico::detail
{

class JobRing
{
public:
    JobRing() : slots_(INITIAL_CAPACITY) {}

    [[nodiscard]] bool empty() const noexcept { return count_ == 0; }

    void push(std::shared_ptr<JobState> job)
    {
        if (count_ == slots_.size())
        {
            grow();
        }
        slots_[(first_ + count_) & (slots_.size() - 1)] = std::move(job);
        ++count_;
    }

    [[nodiscard]] std::shared_ptr<JobState> pop() noexcept
    {
        auto job = std::move(slots_[first_]);
        first_ = (first_ + 1) & (slots_.size() - 1);
        --count_;
        return job;
    }

private:
    static constexpr std::size_t INITIAL_CAPACITY = 256;

    void grow()
    {
        std::vector<std::shared_ptr<JobState>> larger(slots_.size() * 2);
        for (std::size_t i = 0; i < count_; ++i)
        {
            larger[i] = std::move(slots_[(first_ + i) & (slots_.size() - 1)]);
        }
        slots_.swap(larger);
        first_ = 0;
    }

    std::vector<std::shared_ptr<JobState>> slots_;
    std::size_t first_ = 0;
    std::size_t count_ = 0;
};

}
