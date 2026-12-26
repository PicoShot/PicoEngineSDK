#pragma once

#include <pico/audio/detail/device/audio_device.hpp>

namespace pico::detail
{

class AudioOutput
{
public:
    AudioOutput(Mixer& mixer, bool wants_device);

    void update(float delta_seconds);

private:
    void open_device();
    void advance_silently(float delta_seconds);

    Mixer& mixer_;
    AudioDevice device_;
    bool wants_device_;
    bool device_was_running_ = false;
    bool failure_reported_ = false;
    float seconds_until_retry_ = 0.0f;
    double silent_frames_ = 0.0;
};

}
