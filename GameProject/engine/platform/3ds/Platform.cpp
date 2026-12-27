#include "Core/Platform.hpp"
#include "Core/InputManager.hpp"

#include <3ds.h>
#include <citro3d.h>
#include <cstdio>

#define DISPLAY_TRANSFER_FLAGS \
    (GX_TRANSFER_FLIP_VERT(0) | GX_TRANSFER_OUT_TILED(0) | GX_TRANSFER_RAW_COPY(0) | \
    GX_TRANSFER_IN_FORMAT(GX_TRANSFER_FMT_RGBA8) | GX_TRANSFER_OUT_FORMAT(GX_TRANSFER_FMT_RGB8) | \
    GX_TRANSFER_SCALING(GX_TRANSFER_SCALE_NO))

static C3D_RenderTarget* target = nullptr;

static const struct { u32 key; Button button; } keyMap[] =
{
    { KEY_A, BUTTON_A }, { KEY_B, BUTTON_B }, { KEY_X, BUTTON_X }, { KEY_Y, BUTTON_Y },
    { KEY_L, BUTTON_L }, { KEY_R, BUTTON_R },
    { KEY_START, BUTTON_START }, { KEY_SELECT, BUTTON_SELECT },
    { KEY_DUP, BUTTON_UP }, { KEY_DDOWN, BUTTON_DOWN },
    { KEY_DLEFT, BUTTON_LEFT }, { KEY_DRIGHT, BUTTON_RIGHT },
};

bool Platform::Init(const char* title)
{
    gfxInitDefault();
    consoleInit(GFX_BOTTOM, nullptr);
    printf("%s\n", title);

    if (!C3D_Init(C3D_DEFAULT_CMDBUF_SIZE)) return false;
    target = C3D_RenderTargetCreate(240, 400, GPU_RB_RGBA8, GPU_RB_DEPTH24_STENCIL8);
    if (!target) return false;
    C3D_RenderTargetSetOutput(target, GFX_TOP, GFX_LEFT, DISPLAY_TRANSFER_FLAGS);
    return true;
}

void Platform::Shutdown()
{
    C3D_Fini();
    gfxExit();
}

bool Platform::PumpEvents()
{
    return aptMainLoop();
}

void Platform::ReadInput(InputState& state)
{
    hidScanInput();
    u32 keys = hidKeysHeld();
    for (const auto& entry : keyMap)
        if (keys & entry.key) state.held |= entry.button;

    circlePosition stick;
    hidCircleRead(&stick);
    state.stickX = stick.dx / 156.0f; // the circle pad reaches about 156
    state.stickY = stick.dy / 156.0f;

    state.touching = (keys & KEY_TOUCH) != 0;
    if (state.touching)
    {
        touchPosition touch;
        hidTouchRead(&touch);
        state.touchX = touch.px;
        state.touchY = touch.py;
    }
}

std::uint64_t Platform::GetTimeMs()
{
    return osGetTime();
}

void Platform::BeginFrame()
{
    C3D_FrameBegin(C3D_FRAME_SYNCDRAW); // also waits for VBlank
    C3D_RenderTargetClear(target, C3D_CLEAR_ALL, 0x203040FF, 0);
    C3D_FrameDrawOn(target);
}

void Platform::EndFrame()
{
    C3D_FrameEnd(0);
}
