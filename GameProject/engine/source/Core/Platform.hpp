#ifndef PLATFORM_H
#define PLATFORM_H

#include <cstdint>

struct InputState; // defined in InputManager.hpp

// What the engine needs from a machine. platform/3ds/Platform.cpp and
// platform/pc/Platform.cpp each implement all of it, and CMake compiles one.
namespace Platform
{
    bool Init(const char* title);
    void Shutdown();

    bool PumpEvents();          // false when the player closes the game
    void ReadInput(InputState& state);
    std::uint64_t GetTimeMs();

    void BeginFrame();          // start drawing and clear the screen
    void EndFrame();            // show the frame, waits for VBlank
}

#endif
