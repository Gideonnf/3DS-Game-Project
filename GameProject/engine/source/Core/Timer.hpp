#ifndef TIMER_H
#define TIMER_H
#include <cstdint>

class Timer
{
    private:
        std::uint64_t prevTime;
        float deltaTime;

    public:
        Timer();
        ~Timer() = default;
        void Tick();
        float GetDeltaTime() const { return deltaTime; }
};


#endif