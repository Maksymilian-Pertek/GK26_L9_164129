#ifndef MODEL_3D
#define MODEL_3D

#include "nodes/node3d.h"
#include "models/model.h"
#include "materials.h"

class Model3D : public Node3D {
private:
    bool transparent;
    static std::vector<Model3D*> opaque_models;
    static std::vector<Model3D*> transparent_models;

public:
    Models::Model *model;
    Material *material;
    glm::mat4 M;

    Model3D(bool transp = false);
    virtual ~Model3D();

    bool is_transparent();
    void set_transparent(bool transparent);

    static void renderOpaque(glm::mat4 to_world = I, Shader *shader = NULL);
    static void renderGeometry(glm::mat4 to_world = I, Shader *shader = NULL);
    static void renderTransparent(glm::mat4 to_world = I, Shader *shader = NULL);

protected:
    virtual void drawMaterial(glm::mat4 to_world = I, Shader *shader = NULL);
    virtual void drawGeometry(glm::mat4 to_world = I, Shader *shader = NULL);
};

#endif
