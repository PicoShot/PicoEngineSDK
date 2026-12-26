#pragma once

#include <pico/core/api.hpp>

#include <condition_variable>
#include <memory>
#include <mutex>
#include <stop_token>
#include <thread>
#include <vector>

namespace pico::detail
{

class AudioStream;

class PICO_API StreamThread
{
public:
    StreamThread() = default;

    StreamThread(const StreamThread&) = delete;
    StreamThread& operator=(const StreamThread&) = delete;

    void add(const std::shared_ptr<AudioStream>& stream);

private:
    void run(const std::stop_token& stop);
    [[nodiscard]] bool decode_round();
    void wait_for_work(const std::stop_token& stop);
    [[nodiscard]] std::vector<std::shared_ptr<AudioStream>> current_streams();

    std::mutex mutex_;
    std::condition_variable_any stream_added_;
    std::vector<std::weak_ptr<AudioStream>> streams_;
    bool has_new_stream_ = false;
    std::jthread worker_;
};

}
