#ifndef WALL_COLLISION_3D_H
#define WALL_COLLISION_3D_H

#include "physics/collision3d.h"

class WallCollision3D : public Collision3D {
private:
    
public:
    glm::vec3 origin;
    glm::vec3 size;

    WallCollision3D(glm::vec3 origin, glm::vec3 size);

    bool CollideCylinder(glm::vec3 bottom_s, glm::vec3 top_s, float radius, glm::vec3 &move);
};

#endif
