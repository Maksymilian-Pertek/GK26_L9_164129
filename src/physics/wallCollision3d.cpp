#include "physics/wallCollision3d.h"

WallCollision3D::WallCollision3D(glm::vec3 origin, glm::vec3 size) : origin(origin), size(size) {}

float dot_xz(const glm::vec3 &v1, const glm::vec3 &v2) {
    return v1.x * v2.x + v1.z * v2.z;
}
float cross_xz(const glm::vec3 &v1, const glm::vec3 &v2) {
    return v1.x * v2.z - v1.z * v2.x;
}
float lengthSq(const glm::vec3 &v) {
    return v.x * v.x + v.z * v.z;
}
float length(const glm::vec3 &v) {
    return std::sqrt(lengthSq(v));
}
glm::vec3 closest(const glm::vec3 &B, const glm::vec3 &P) {
    float t = dot_xz(P, B) / lengthSq(B);
    if (t < 0.0f) t = 0.0f;
    else
    if (t > 1.0f) t = 1.0f;
    return B * t;
}

bool WallCollision3D::CollideCylinder(glm::vec3 bottom_s, glm::vec3 top_s, float radius, glm::vec3 &move) {
    float cross = cross_xz(move, size);
    if (std::abs(cross) == 0.0f) return false;
    
    bottom_s -= origin;
    top_s -= origin;
    glm::vec3 flat = closest(size, bottom_s) - bottom_s;

    flat.y = 0.0f;
    float len = length(flat);
    if (len <= 0.0f) return false;
    if (dot_xz(flat, move) < -0.0f) return false;

    if (len > radius) flat = glm::normalize(flat) * radius;
    bottom_s += flat;
    top_s += flat;

    float t = cross_xz(-bottom_s, size) / cross;
    if (t < -0.0f || t > 1.0f) return false;

    glm::vec3 bottom_e = bottom_s + move * t;
    glm::vec3 top_e = top_s + move * t;
    if (bottom_e.y > size.y) return false;
    if (top_e.y < -0.0f) return false;

    glm::vec3 tan = size;
    tan.y = 0.0f;
    tan = glm::normalize(tan);
    tan = tan * dot_xz(tan, move);

    float u = cross_xz(-bottom_s, move) / cross;
    if (u < -0.0f || u > 1.0f) {
        if (len < radius) {
            move = tan;
            return true;
        }
        else return false;
    }

    flat.x = move.x; flat.z = move.z;
    move = tan + flat * t;
    return true;
}