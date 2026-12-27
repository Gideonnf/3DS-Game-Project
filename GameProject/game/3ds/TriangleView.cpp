#include "TriangleView.hpp"

#include <3ds.h>
#include <citro3d.h>
#include <cstring>

#include "ECS/EntityManager.h"
#include "ECS/SystemManager.h"
#include "Renderer.hpp"
#include "RendererSystem.hpp"

struct Vertex { float position[3]; float texcoord[2]; float normal[3]; };

static const Vertex triangle[] =
{
    { {  0.0f,  0.5f, 0.0f }, { 0.5f, 1.0f }, { 0.0f, 0.0f, 1.0f } },
    { { -0.5f, -0.5f, 0.0f }, { 0.0f, 0.0f }, { 0.0f, 0.0f, 1.0f } },
    { {  0.5f, -0.5f, 0.0f }, { 1.0f, 0.0f }, { 0.0f, 0.0f, 1.0f } },
};

static std::shared_ptr<RendererSystem> rendererSystem;
static void* vbo = nullptr;
static C3D_Mtx projection, view;

void TriangleView::Init(Entity entity)
{
    REGISTER_COMPONENT(Renderer);
    rendererSystem = SystemManager::GetInstance()->RegisterSystem<RendererSystem>();
    rendererSystem->Init();

    vbo = linearAlloc(sizeof(triangle));
    memcpy(vbo, triangle, sizeof(triangle));

    Renderer renderer;
    renderer.vboData = vbo;
    renderer.vertexCount = 3;
    renderer.vertexStride = sizeof(Vertex);
    AttrInfo_Init(&renderer.attrInfo);
    AttrInfo_AddLoader(&renderer.attrInfo, 0, GPU_FLOAT, 3); // v0 = position
    AttrInfo_AddLoader(&renderer.attrInfo, 1, GPU_FLOAT, 2); // v1 = texcoord
    AttrInfo_AddLoader(&renderer.attrInfo, 2, GPU_FLOAT, 3); // v2 = normal
    renderer.matMatrix.r[1] = FVec4_New(1.0f, 0.5f, 0.1f, 1.0f); // diffuse: orange
    EntityManager::GetInstance()->AddComponent<Renderer>(entity, renderer);

    Mtx_PerspTilt(&projection, C3D_AngleFromDegrees(60.0f), C3D_AspectRatioTop, 0.01f, 100.0f, false);
    Mtx_Identity(&view);
}

void TriangleView::Draw()
{
    rendererSystem->Draw(projection, view);
}

void TriangleView::Shutdown()
{
    rendererSystem->Shutdown();
    linearFree(vbo);
}
