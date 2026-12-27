#ifndef INPUT_MANAGER_H
#define INPUT_MANAGER_H

#include <cstdint>
#include "../Singleton.hpp"

// The engine's own buttons. Each platform maps its keys to these.
enum Button : std::uint32_t
{
    BUTTON_A      = 1u << 0,
    BUTTON_B      = 1u << 1,
    BUTTON_X      = 1u << 2,
    BUTTON_Y      = 1u << 3,
    BUTTON_L      = 1u << 4,
    BUTTON_R      = 1u << 5,
    BUTTON_START  = 1u << 6,
    BUTTON_SELECT = 1u << 7,
    BUTTON_UP     = 1u << 8,
    BUTTON_DOWN   = 1u << 9,
    BUTTON_LEFT   = 1u << 10,
    BUTTON_RIGHT  = 1u << 11,
};

struct InputState
{
    std::uint32_t held = 0;                 // Button bits that are down now
    float stickX = 0.0f, stickY = 0.0f;     // -1 to 1, up is positive
    bool touching = false;
    float touchX = 0.0f, touchY = 0.0f;     // pixels on the 320x240 touch screen
};

class InputManager : public Singleton<InputManager>
{
    private:
        InputState current;
        InputState previous;

    public:
        InputManager() = default;
        ~InputManager() = default;
        void Update(float dt);
        void CleanUp();

        bool IsPressed(Button b) const { return (current.held & ~previous.held & b) != 0; }  // down this frame
        bool IsHeld(Button b) const { return (current.held & b) != 0; }
        bool IsReleased(Button b) const { return (~current.held & previous.held & b) != 0; } // up this frame
        const InputState& GetState() const { return current; }
};

#endif
