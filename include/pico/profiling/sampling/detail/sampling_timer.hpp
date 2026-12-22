#pragma once

namespace pico::profiler::detail
{

class SamplingTimer
{
public:
    SamplingTimer();
    ~SamplingTimer();

    SamplingTimer(const SamplingTimer&) = delete;
    SamplingTimer& operator=(const SamplingTimer&) = delete;

    void wait_for_next_sample();

private:
    void* timer_ = nullptr;
};

}
