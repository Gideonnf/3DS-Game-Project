#ifndef INPUT_MANAGER_H
#define INPUT_MANAGER_H
#include "../Singleton.hpp"
#include <3ds.h>

class InputManager : public Singleton<InputManager>
{
    private:
        u32 keyDown = 0;
        u32 keyHeld = 0;
        u32 keyUp = 0;
        circlePosition circlePos = {0, 0};
        touchPosition touchPos = {0, 0};

    public:
        InputManager() = default;
        ~InputManager() = default;
        void Update(float dt);
        void CleanUp();

    u32 GetKeyDown() const { return keyDown; } // pressed this frame
    u32 GetKeyHeld() const { return keyHeld; } // currently down
    u32 GetKeyUp() const { return keyUp; }     // released this frame
    circlePosition GetCirclePad() const { return circlePad; }
    touchPosition GetTouch() const { return touch; } // only valid while KEY_TOUCH is held
            
};



#endif