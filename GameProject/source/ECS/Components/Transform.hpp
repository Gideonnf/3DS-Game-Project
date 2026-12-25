#ifndef TRANSFORM_COMPONENT_H
#define TRANSFORM_COMPONENT_H

#include <citro3d.h>

struct Transform 
{
    C3D_FVec position = FVec3_New(0.0f, 0.0f, 0.0f); // 3D position of the entity
    C3D_FVec rotation= FVec3_New(0.0f, 0.0f, 0.0f); // 3D rotation of the entity (in degrees
    C3D_FVec scale= FVec3_New(1.0f, 1.0f, 1.0f);    // 3D scale of the entity
};

#endif