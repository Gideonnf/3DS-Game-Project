#ifndef ECS_TEST_H
#define ECS_TEST_H

#include <cstdio>
#include "ECS/ComponentManager.h"
#include "ECS/EntityManager.h"
#include "ECS/SystemManager.h"

struct TestData { int value = 0; };
class TestSystem : public BaseSystem {};

inline int failures = 0;
#define CHECK(x) do { bool ok = (x); if (!ok) ++failures; printf("%s  %s\n", ok ? "ok  " : "FAIL", #x); } while (0)

inline void RunECSTest()
{
    auto* components = ComponentManager::GetInstance();
    auto* entities = EntityManager::GetInstance();
    auto* systems = SystemManager::GetInstance();

    REGISTER_COMPONENT(TestData);
    auto system = systems->RegisterSystem<TestSystem>();

    Signature signature;
    signature.set(components->GetComponentID<TestData>());
    systems->SetSignature<TestSystem>(signature);

    Entity a = entities->CreateEntity();
    entities->AddComponent<TestData>(a, TestData{ 7 });
    CHECK(components->GetComponent<TestData>(a).value == 7);
    CHECK(system->mEntitiesSet.size() == 1);

    Entity b = entities->CreateEntity();
    entities->CloneEntity(a, b);
    CHECK(components->GetComponent<TestData>(b).value == 7);
    CHECK(system->mEntitiesSet.size() == 2);

    entities->RemoveComponent<TestData>(a);
    CHECK(!components->HasComponent<TestData>(a));
    CHECK(system->mEntitiesSet.size() == 1);

    systems->EntityDestroyed(b);
    CHECK(system->mEntitiesSet.empty());
    CHECK(!entities->DoesEntityExist(b));

    CHECK(components->GetComponentID("TestData") != INVALID_COMPONENT);
    CHECK(components->GetComponentID("Nope") == INVALID_COMPONENT);
}

#endif