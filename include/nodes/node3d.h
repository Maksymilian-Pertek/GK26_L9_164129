#ifndef NODE_3D
#define NODE_3D

#define GLM_FORCE_RADIANS
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "constants.h"
#include "physics/all.h"
#include "shaderprogram.h"
#include <string>


struct Transform3D {
private:
    glm::vec3 position;
    glm::vec3 euler;
    glm::vec3 scale;
    void recalculate();

    glm::mat4 mat;
    glm::mat4 inv;
    void recreate();
    
public:
    Transform3D() {
        mat = I;
        inv = I;
        position = vec3zero;
        euler = vec3zero;
        scale = vec3one;
    }
    Transform3D(glm::mat4 M) { set_mat(M); }

    glm::vec3 get_position() { return position; }
    glm::vec3 get_euler() { return euler; }
    glm::vec3 get_scale() { return scale; }
    
    glm::mat4 get_mat() { return mat; }
    glm::mat4 get_inv() { return inv; }
    glm::mat3 get_basis() { return glm::mat3(mat); }

    void set_mat(glm::mat4 M);
    void set_inv(glm::mat4 M);
    
    void set(glm::vec3 p, glm::vec3 r, glm::vec3 s = vec3one);
    
    void set_position(glm::vec3 p);
    void set_euler(glm::vec3 r);
    void set_scale(glm::vec3 s);
};

class Node3D {
private:
    Node3D *parent;
    std::vector<Node3D*> children;

protected:
    glm::mat4 global;
    
public:
    std::string name;
    Transform3D transform;

    bool has_collision;
    std::vector<Collision3D*> collisions;

    Node3D();
    virtual ~Node3D();



    virtual glm::mat4 getGlobalTransform();
    virtual glm::mat4 getCachedGlobalTransform();
    virtual void setGlobalTransform(glm::mat4 transform);

    virtual glm::mat4 toLocal(glm::mat4 local);
    virtual glm::mat4 toGlobal(glm::mat4 local);

    virtual glm::vec3 toLocal(glm::vec3 local);
    virtual glm::vec3 toGlobal(glm::vec3 local);


    size_t getChildCount();
    Node3D* getChild(size_t index);
    void setParent(Node3D *new_parent, bool keep_transform = true);
    

    void propagateProcess(double delta_time);

    void propagateGlobalTransform(glm::mat4 to_global = I);
    virtual void cacheGlobalTransform(glm::mat4 to_global);

    bool propagateCollision(glm::vec3 bottom_s, glm::vec3 top_s, float radius, glm::vec3 &move);
    bool propagateInput(int key, int scancode, int action, int mods, bool consumed = false);
    bool propagateMouseDelta(double xdelta, double ydelta, bool consumed = false);

protected:
    virtual void process(double delta_time);

    virtual bool CollideCylinder(glm::vec3 bottom_s, glm::vec3 top_s, float radius, glm::vec3 &move);

    virtual bool handleInput(int key, int scancode, int action, int mods);
    virtual void recieveInput(int key, int scancode, int action, int mods);

    virtual bool handleMouseDelta(double xdelta, double ydelta);
    virtual void recieveMouseDelta(double xdelta, double ydelta);
};

#endif
