
#include "nodes/node3d.h"

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/euler_angles.hpp>



void Transform3D::recalculate() {
    position = glm::vec3(mat[3]);
    glm::extractEulerAngleYXZ(mat, euler.x, euler.y, euler.z);
    scale.x = glm::length(mat[0]);
    scale.x = glm::length(mat[1]);
    scale.x = glm::length(mat[2]);
}
void Transform3D::recreate() {
    glm::mat4 M = I;
    M = glm::scale(I, scale) * M;
    glm::vec3 rad = glm::radians(euler);
    M = glm::eulerAngleYXZ(rad.y, rad.x, rad.z) * M;
    M = glm::translate(I, position) * M;

    mat = M;
    inv = glm::inverse(M);
}

void Transform3D::set_mat(glm::mat4 M) {
    mat = M;
    inv = glm::inverse(M);
    recalculate();
}
void Transform3D::set_inv(glm::mat4 M) {
    inv = M;
    mat = glm::inverse(M);
    recalculate();
}

void Transform3D::set(glm::vec3 p, glm::vec3 r, glm::vec3 s) {
    position = p; euler = r; scale = s;
    recreate();
}

void Transform3D::set_position(glm::vec3 p) {
    mat[3] = glm::vec4(p, 1.0f);
    inv[3] = glm::vec4(-p, 1.0f);
    position = p;
}
void Transform3D::set_euler(glm::vec3 r) {
    euler = r;
    recreate();
}
void Transform3D::set_scale(glm::vec3 s) {
    for (size_t i = 0; i < 3; i++){
        glm::vec4 v = mat[i];
        if (v == vec4zero) {
            v[i] = s[i];
            mat[i] = v;
        }
        else mat[i] = v / scale[i] * s[i];
    }
    scale = s;
    inv = glm::inverse(mat);
}


Node3D::Node3D() {
    transform.set_mat(I);
}
Node3D::~Node3D() {
    setParent(NULL);
    size_t count = children.size();
    for (size_t i = 0; i < count; i++) {
        Node3D* child = children[i];
        if (!child) continue;
        child->parent = NULL;
        delete child;
    }
    count = collisions.size();
    for (size_t i = 0; i < count; i++) {
        if (collisions[i]->persistent) continue;
        delete collisions[i];
    }
}



glm::mat4 Node3D::getGlobalTransform() {
    glm::mat4 mat = transform.get_mat();
    if (!parent) return mat;
    return parent->toGlobal(mat);
}
glm::mat4 Node3D::getCachedGlobalTransform() { return global; }
void Node3D::setGlobalTransform(glm::mat4 global) {
    if (parent) global = parent->toLocal(global);
    transform.set_mat(global);
}

glm::mat4 Node3D::toLocal(glm::mat4 global) {
    if (parent) global = parent->toLocal(global);
    return transform.get_inv() * global;
}
glm::mat4 Node3D::toGlobal(glm::mat4 local) {
    local = transform.get_mat() * local;
    if (!parent) return local;
    return parent->toGlobal(local);
}

glm::vec3 Node3D::toLocal(glm::vec3 global) {
    if (parent) global = parent->toLocal(global);
    return transform.get_inv() * glm::vec4(global, 1.0);
}
glm::vec3 Node3D::toGlobal(glm::vec3 local) {
    local = transform.get_mat() * glm::vec4(local, 1.0);
    if (!parent) return local;
    return parent->toGlobal(local);
}



size_t Node3D::getChildCount() {
    return children.size();
}
Node3D* Node3D::getChild(size_t index) {
    return children[index];
}
void Node3D::setParent(Node3D *new_parent, bool keep_transform) {

    Node3D *grand_parent = new_parent;
    while (grand_parent) {
        if (grand_parent == this) return;
        grand_parent = grand_parent->parent;
    }
    
    if (!keep_transform) {
        glm::mat4 global = getGlobalTransform();
        if (new_parent) global = new_parent->toLocal(global);
        transform.set_mat(global);
    }
    
    if (parent) {
        std::vector<Node3D*> *children = &parent->children;
        children->erase(
        std::remove(
            children->begin(),
            children->end(),
            this
        ), children->end());
    }
    parent = new_parent;
    if (parent) parent->children.push_back(this);
}



void Node3D::propagateProcess(double delta_time) {
    process(delta_time);
    size_t count = getChildCount();
    while (count--) {
        Node3D *child = children[count];
        child->propagateProcess(delta_time);
    }
}
void Node3D::process(double delta_time) { }



bool Node3D::propagateCollision(glm::vec3 bottom_s, glm::vec3 top_s, float radius, glm::vec3 &move) {
    if (move == vec3zero) return false;
    bool collided;
    if (has_collision && CollideCylinder(bottom_s, top_s, radius, move)) collided = true;
    else collided = false;

    size_t count = getChildCount();
    while (count--) {
        if (move == vec3zero) return collided;
        Node3D *child = children[count];
        if (child->propagateCollision(bottom_s, top_s, radius, move)) collided = true;
    }
    return collided;
}
bool Node3D::CollideCylinder(glm::vec3 bottom_s, glm::vec3 top_s, float radius, glm::vec3 &move) {
    glm::mat4 global = getGlobalTransform();
    glm::mat4 inverse = glm::inverse(global);

    bottom_s = inverse * glm::vec4(bottom_s, 1.0f);
    top_s = inverse * glm::vec4(top_s, 1.0f);
    glm::vec3 local = inverse * glm::vec4(move, 0.0f);

    bool collided = false;
    size_t count = collisions.size();
    for (size_t i = 0; i < count; i++) {
        if (collisions[i]->CollideCylinder(bottom_s, top_s, radius, local)) collided = true;
        if (local == vec3zero) break;
    }

    if (!collided) return false;
    move = global * glm::vec4(local, 0.0f);
    return true;
}



bool Node3D::propagateInput(int key, int scancode, int action, int mods, bool consumed) {
    size_t count = getChildCount();
    while (count--) {
        Node3D *child = children[count];
        if (child->propagateInput(key, scancode, action, mods, consumed)) {
            consumed = true;
        }
    }

    recieveInput(key, scancode, action, mods);
    if (consumed) return true;
    return handleInput(key, scancode, action, mods);
}
bool Node3D::handleInput(int key, int scancode, int action, int mods) { return false; }
void Node3D::recieveInput(int key, int scancode, int action, int mods) { }



bool Node3D::propagateMouseDelta(double xdelta, double ydelta, bool consumed) {
    size_t count = getChildCount();
    while (count--) {
        Node3D *child = children[count];
        if (child->propagateMouseDelta(xdelta, ydelta, consumed)) {
            consumed = true;
        }
    }
    recieveMouseDelta(xdelta, ydelta);
    if (consumed) return true;
    return handleMouseDelta(xdelta, ydelta);
}
bool Node3D::handleMouseDelta(double xdelta, double ydelta) { return false; }
void Node3D::recieveMouseDelta(double xdelta, double ydelta) { }
 


void Node3D::propagateGlobalTransform(glm::mat4 to_global) {
    to_global = to_global * transform.get_mat();
    cacheGlobalTransform(to_global);
    
    size_t count = getChildCount();
    for (size_t i = 0; i < count; i++) {
        children[i]->propagateGlobalTransform(to_global);
    }
    
    // if (variant_count) {
    //     for (size_t j = 0; j < variant_count; j++) {
    //         glm::mat4 global = to_global * variants[j];
    //         cacheGlobalTransform(global);
    //         for (size_t i = 0; i < count; i++) {
    //             children[i]->propagateGlobalTransform(global);
    //         }
    //     }
    // }
    // else {
    //     cacheGlobalTransform(to_global);
    //     for (size_t i = 0; i < count; i++) {
    //         children[i]->propagateGlobalTransform(to_global);
    //     }
    // }
}
void Node3D::cacheGlobalTransform(glm::mat4 to_global) { global = to_global; }
