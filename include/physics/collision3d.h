#ifndef COLLISION_3D_H
#define COLLISION_3D_H

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

class Collision3D {
private:
    
public:
    bool persistent;
    virtual ~Collision3D() { }

    virtual bool CollideCylinder(glm::vec3 bottom_s, glm::vec3 top_s, float radius, glm::vec3 &move) = 0;
};

#endif
