#include <3ds.h>
#include <citro3d.h>
#include <stdio.h>
#include <string.h>

#include "Core/Timer.hpp"
#include "Core/InputManager.hpp"
#include "ECS/ComponentManager.h"
#include "ECS/EntityManager.h"
#include "ECS/SystemManager.h"
#include "ECS/Components/Transform.hpp"
#include "ECS/Components/Renderer.hpp"
#include "Systems/RendererSystem.hpp"
#include "vshader_shbin.h" // generated from vshader.v.pica by the Makefile

#define DISPLAY_TRANSFER_FLAGS \
    (GX_TRANSFER_FLIP_VERT(0) | GX_TRANSFER_OUT_TILED(0) | GX_TRANSFER_RAW_COPY(0) | \
    GX_TRANSFER_IN_FORMAT(GX_TRANSFER_FMT_RGBA8) | GX_TRANSFER_OUT_FORMAT(GX_TRANSFER_FMT_RGB8) | \
    GX_TRANSFER_SCALING(GX_TRANSFER_SCALE_NO))

struct Vertex { float position[3]; float texcoord[2]; float normal[3]; };

static const Vertex triangle[] =
{
    { {  0.0f,  0.5f, 0.0f }, { 0.5f, 1.0f }, { 0.0f, 0.0f, 1.0f } },
    { { -0.5f, -0.5f, 0.0f }, { 0.0f, 0.0f }, { 0.0f, 0.0f, 1.0f } },
    { {  0.5f, -0.5f, 0.0f }, { 1.0f, 0.0f }, { 0.0f, 0.0f, 1.0f } },
};

int main(int argc, char** argv)
{
    gfxInitDefault();
    consoleInit(GFX_BOTTOM, NULL);
    printf("Press Start to exit.\n");

    C3D_Init(C3D_DEFAULT_CMDBUF_SIZE);
    C3D_RenderTarget* target = C3D_RenderTargetCreate(240, 400, GPU_RB_RGBA8, GPU_RB_DEPTH24_STENCIL8);
    C3D_RenderTargetSetOutput(target, GFX_TOP, GFX_LEFT, DISPLAY_TRANSFER_FLAGS);

    DVLB_s* shaderBinary = DVLB_ParseFile((u32*)vshader_shbin, vshader_shbin_size);
    shaderProgram_s program;
    shaderProgramInit(&program);
    shaderProgramSetVsh(&program, &shaderBinary->DVLE[0]);
    C3D_BindProgram(&program);
    C3D_CullFace(GPU_CULL_NONE); // show both sides while testing

    // 1. Components, 2. systems and their signatures, 3. entities
    REGISTER_COMPONENT(Transform);
    REGISTER_COMPONENT(Renderer);

    auto rendererSystem = SystemManager::GetInstance()->RegisterSystem<RendererSystem>();
    rendererSystem->Init(&program);

    void* vbo = linearAlloc(sizeof(triangle));
    memcpy(vbo, triangle, sizeof(triangle));

    Transform transform;
    transform.position = FVec3_New(0.0f, 0.0f, -2.0f);

    Renderer renderer;
    renderer.vboData = vbo;
    renderer.vertexCount = 3;
    renderer.vertexStride = sizeof(Vertex);
    AttrInfo_Init(&renderer.attrInfo);
    AttrInfo_AddLoader(&renderer.attrInfo, 0, GPU_FLOAT, 3); // v0 = position
    AttrInfo_AddLoader(&renderer.attrInfo, 1, GPU_FLOAT, 2); // v1 = texcoord
    AttrInfo_AddLoader(&renderer.attrInfo, 2, GPU_FLOAT, 3); // v2 = normal
    renderer.matMatrix.r[1] = FVec4_New(1.0f, 0.5f, 0.1f, 1.0f); // diffuse: orange

    Entity entity = EntityManager::GetInstance()->CreateEntity();
    EntityManager::GetInstance()->AddComponent<Transform>(entity, transform);
    EntityManager::GetInstance()->AddComponent<Renderer>(entity, renderer);

    C3D_Mtx projection, view;
    Mtx_PerspTilt(&projection, C3D_AngleFromDegrees(60.0f), C3D_AspectRatioTop, 0.01f, 100.0f, false);
    Mtx_Identity(&view);

    Timer timeManager;
    while (aptMainLoop())
    {
        timeManager.Tick();
        float dt = timeManager.GetDeltaTime();

        InputManager::GetInstance()->Update(dt);
        if (InputManager::GetInstance()->GetKeyDown() & KEY_START) break;

        ComponentManager::GetInstance()->GetComponent<Transform>(entity).rotation.y += 90.0f * dt;

        C3D_FrameBegin(C3D_FRAME_SYNCDRAW); // also waits for VBlank
        C3D_RenderTargetClear(target, C3D_CLEAR_ALL, 0x203040FF, 0);
        C3D_FrameDrawOn(target);
        rendererSystem->Draw(projection, view);
        C3D_FrameEnd(0);
    }

    linearFree(vbo);
    shaderProgramFree(&program);
    DVLB_Free(shaderBinary);
    C3D_Fini();
    gfxExit();
    return 0;
}