#include "physics/floorCollision3d.h"

FloorCollision3D::FloorCollision3D(glm::vec3 origin, glm::vec2 size) : origin(origin), size(size) {}

bool FloorCollision3D::CollideCylinder(glm::vec3 bottom_s, glm::vec3 top_s, float radius, glm::vec3 &move) {
    bottom_s -= origin;
    if (bottom_s.y < -0.001f) return false;
    top_s = bottom_s + move;
    if (top_s.y >= 0.0f) return false;
    glm::vec3 point = bottom_s + move * bottom_s.y / (bottom_s.y - top_s.y);
    
    if (point.x < -radius) return false;
    if (point.z < -radius) return false;
    if (point.x > size.x + radius) return false;
    if (point.z > size.y + radius) return false;
    move.y = 0.0f;
    return true;
}