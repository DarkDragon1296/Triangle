#pragma once

#include <cstddef>
namespace utils
{

class Timer {
    float delta_time = 1.0f / 60.0f;
    float previous_time = 0.0f;
    float frame_time = 0.0f;
    float accumulator = 0.0f;
    float fps = 0.0f;
    std::size_t frames = 0;

    public:
    Timer();

    void set_delta_time(float dt);
    float get_delta_time() const;
    float get_frame_time() const;
    float get_fps() const;
    std::size_t get_frames() const;
    void update_accumulator();
    bool can_step() const;
    void take_step();
};

} // namespace timer