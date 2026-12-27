#ifndef TRIANGLE_VIEW_H
#define TRIANGLE_VIEW_H

#include "ECS/ECSTypes.h"

// Temporary: how each platform draws the test triangle.
// The shared renderer interface replaces this later.
namespace TriangleView
{
    void Init(Entity entity);
    void Draw();
    void Shutdown();
}

#endif
