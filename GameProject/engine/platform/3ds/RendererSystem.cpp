#include "RendererSystem.hpp"

#include "ECS/SystemManager.h"
#include "ECS/ComponentManager.h"
#include "ECS/Components/Transform.hpp"
#include "Renderer.hpp"
#include "vshader_shbin.h" // generated from vshader.v.pica by CMake

void RendererSystem::Init()
{
    shaderBinary = DVLB_ParseFile((u32*)vshader_shbin, vshader_shbin_size);
    shaderProgramInit(&program);
    shaderProgramSetVsh(&program, &shaderBinary->DVLE[0]);
    C3D_BindProgram(&program);
    C3D_CullFace(GPU_CULL_NONE); // show both sides while testing

    // set up signature for system for ECS
    mSignature.set(ComponentManager::GetInstance()->GetComponentID<Transform>());
    mSignature.set(ComponentManager::GetInstance()->GetComponentID<Renderer>());
    SystemManager::GetInstance()->SetSignature<RendererSystem>(mSignature);

    uLoc_projection = shaderInstanceGetUniformLocation(program.vertexShader, "projection");
    uLoc_modelView = shaderInstanceGetUniformLocation(program.vertexShader, "modelView");
    uLoc_material = shaderInstanceGetUniformLocation(program.vertexShader, "material");
}

void RendererSystem::Draw(const C3D_Mtx& projection, const C3D_Mtx& view)
{
    // The projection is the same for every object, so send it once
    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER, uLoc_projection, &projection);

    for (Entity entity : mEntitiesSet)
    {
        auto& transform = ComponentManager::GetInstance()->GetComponent<Transform>(entity);
        auto& renderer = ComponentManager::GetInstance()->GetComponent<Renderer>(entity);

        C3D_Mtx model;
        Mtx_Identity(&model);
        Mtx_Translate(&model, transform.position.x, transform.position.y, transform.position.z, true);
        Mtx_RotateX(&model, C3D_AngleFromDegrees(transform.rotation.x), true);
        Mtx_RotateY(&model, C3D_AngleFromDegrees(transform.rotation.y), true);
        Mtx_RotateZ(&model, C3D_AngleFromDegrees(transform.rotation.z), true);
        Mtx_Scale(&model, transform.scale.x, transform.scale.y, transform.scale.z);

        C3D_Mtx modelView;
        Mtx_Multiply(&modelView, &view, &model);

        C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER, uLoc_modelView, &modelView);
        C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER, uLoc_material, &renderer.matMatrix);

        C3D_SetAttrInfo(&renderer.attrInfo);

        C3D_BufInfo* bufInfo = C3D_GetBufInfo();
        BufInfo_Init(bufInfo);
        BufInfo_Add(bufInfo, renderer.vboData, renderer.vertexStride,
                    renderer.attrInfo.attrCount, renderer.attrInfo.permutation);

        // Colour = texture x vertex colour, or just vertex colour without a texture
        C3D_TexEnv* env = C3D_GetTexEnv(0);
        C3D_TexEnvInit(env);
        if (renderer.texture)
        {
            C3D_TexBind(0, renderer.texture);
            C3D_TexEnvSrc(env, C3D_Both, GPU_TEXTURE0, GPU_PRIMARY_COLOR);
            C3D_TexEnvFunc(env, C3D_Both, GPU_MODULATE);
        }
        else
        {
            C3D_TexEnvSrc(env, C3D_Both, GPU_PRIMARY_COLOR);
            C3D_TexEnvFunc(env, C3D_Both, GPU_REPLACE);
        }

        C3D_DrawArrays(renderer.primitiveType, 0, renderer.vertexCount);
    }
}

void RendererSystem::Shutdown()
{
    shaderProgramFree(&program);
    DVLB_Free(shaderBinary);
}
