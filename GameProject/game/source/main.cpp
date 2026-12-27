#include "Core/InputManager.hpp"
#include "Core/Platform.hpp"
#include "Core/Timer.hpp"
#include "ECS/ComponentManager.h"
#include "ECS/Components/Transform.hpp"
#include "ECS/EntityManager.h"
#include "TriangleView.hpp"

int main(int, char**)
{
    if (!Platform::Init("GameProject: press Start to exit"))
    {
        Platform::Shutdown();
        return 1;
    }

    REGISTER_COMPONENT(Transform);

    Transform transform;
    transform.position = { 0.0f, 0.0f, -2.0f };

    Entity entity = EntityManager::GetInstance()->CreateEntity();
    EntityManager::GetInstance()->AddComponent<Transform>(entity, transform);
    TriangleView::Init(entity);

    Timer timer;
    while (Platform::PumpEvents())
    {
        timer.Tick();
        float dt = timer.GetDeltaTime();

        InputManager::GetInstance()->Update(dt);
        if (InputManager::GetInstance()->IsPressed(BUTTON_START)) break;

        ComponentManager::GetInstance()->GetComponent<Transform>(entity).rotation.y += 90.0f * dt;

        Platform::BeginFrame();
        TriangleView::Draw();
        Platform::EndFrame();
    }

    TriangleView::Shutdown();
    Platform::Shutdown();
    return 0;
}
