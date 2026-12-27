#include "Core/Platform.hpp"
#include "Core/InputManager.hpp"

#include <GLFW/glfw3.h>
#include <cstdio>

static GLFWwindow* window = nullptr;

static const struct { int key; Button button; } keyMap[] =
{
    { GLFW_KEY_X, BUTTON_A }, { GLFW_KEY_Z, BUTTON_B }, { GLFW_KEY_S, BUTTON_X }, { GLFW_KEY_A, BUTTON_Y },
    { GLFW_KEY_Q, BUTTON_L }, { GLFW_KEY_W, BUTTON_R },
    { GLFW_KEY_ENTER, BUTTON_START }, { GLFW_KEY_BACKSPACE, BUTTON_SELECT },
    { GLFW_KEY_UP, BUTTON_UP }, { GLFW_KEY_DOWN, BUTTON_DOWN },
    { GLFW_KEY_LEFT, BUTTON_LEFT }, { GLFW_KEY_RIGHT, BUTTON_RIGHT },
};

bool Platform::Init(const char* title)
{
    glfwSetErrorCallback([](int code, const char* text) { fprintf(stderr, "GLFW %d: %s\n", code, text); });
    if (!glfwInit()) return false;

    window = glfwCreateWindow(800, 480, title, nullptr, nullptr); // twice the 3DS top screen
    if (!window) return false;
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1); // wait for VBlank, like the 3DS build
    return true;
}

void Platform::Shutdown()
{
    glfwTerminate();
}

bool Platform::PumpEvents()
{
    glfwPollEvents();
    return !glfwWindowShouldClose(window);
}

void Platform::ReadInput(InputState& state)
{
    for (const auto& entry : keyMap)
        if (glfwGetKey(window, entry.key) == GLFW_PRESS) state.held |= entry.button;
}

std::uint64_t Platform::GetTimeMs()
{
    return static_cast<std::uint64_t>(glfwGetTime() * 1000.0);
}

void Platform::BeginFrame()
{
    int width, height;
    glfwGetFramebufferSize(window, &width, &height);
    glViewport(0, 0, width, height);
    glClearColor(0x20 / 255.0f, 0x30 / 255.0f, 0x40 / 255.0f, 1.0f); // same blue as the 3DS build
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Platform::EndFrame()
{
    glfwSwapBuffers(window);
}
