#pragma once

#include <pico/profiling/sampling/sampled_profile.hpp>

#include <cstdint>
#include <mutex>
#include <vector>

namespace pico::profiler::detail
{

class SymbolReader
{
public:
    SymbolReader();
    ~SymbolReader();

    SymbolReader(const SymbolReader&) = delete;
    SymbolReader& operator=(const SymbolReader&) = delete;

    void read_functions_outermost_first(std::uint64_t address, std::vector<SampledFunction>& functions);

private:
    std::scoped_lock<std::mutex> exclusive_access_;
    bool ready_ = false;
};

}
