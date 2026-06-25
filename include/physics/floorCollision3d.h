#ifndef FLOOR_COLLISION_3D_H
#define FLOOR_COLLISION_3D_H

#include "physics/collision3d.h"

class FloorCollision3D : public Collision3D {
private:
    
public:
    glm::vec3 origin;
    glm::vec2 size;

    FloorCollision3D(glm::vec3 origin, glm::vec2 size);

    bool CollideCylinder(glm::vec3 bottom_s, glm::vec3 top_s, float radius, glm::vec3 &move);
};

#endif
