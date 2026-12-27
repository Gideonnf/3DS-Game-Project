#ifndef TRANSFORM_COMPONENT_H
#define TRANSFORM_COMPONENT_H

#include "../../Math/Vec3.h"

struct Transform
{
    Vec3f position{ 0.0f, 0.0f, 0.0f };
    Vec3f rotation{ 0.0f, 0.0f, 0.0f }; // in degrees
    Vec3f scale{ 1.0f, 1.0f, 1.0f };
};

#endif
