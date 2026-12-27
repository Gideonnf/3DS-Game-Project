#include "Timer.hpp"
#include "Platform.hpp"

Timer::Timer()
{
    prevTime = Platform::GetTimeMs();
    deltaTime = 0.0f;
}

void Timer::Tick()
{
    std::uint64_t currTime = Platform::GetTimeMs();

    deltaTime = (currTime - prevTime) / 1000.0f;

    if (deltaTime > 0.1f)
        deltaTime = 0.1f; // Cap deltaTime to avoid large jumps

    prevTime = currTime;
}