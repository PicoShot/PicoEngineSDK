#pragma once

#include <pico/core/result.hpp>

#include <memory>

namespace pico::detail
{

class Mixer;

class AudioDevice
{
public:
    explicit AudioDevice(Mixer& mixer) noexcept;
    ~AudioDevice();

    AudioDevice(const AudioDevice&) = delete;
    AudioDevice& operator=(const AudioDevice&) = delete;

    [[nodiscard]] Result<> open();
    void close() noexcept;
    [[nodiscard]] bool running() const noexcept;

private:
    struct Backend;

    [[nodiscard]] Result<> open_context();

    Mixer& mixer_;
    std::unique_ptr<Backend> backend_;
};

}
