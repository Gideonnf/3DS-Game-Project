#include "InputManager.hpp"
#include "Platform.hpp"

void InputManager::Update(float)
{
    previous = current;
    current = InputState{};
    Platform::ReadInput(current);
}

void InputManager::CleanUp()
{
}
