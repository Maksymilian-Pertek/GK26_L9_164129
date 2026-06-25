#ifndef LIGHT_3D
#define LIGHT_3D

#include "nodes/node3d.h"
#define SHADOW_MAP_RESOLUTION 256
#define SHADOW_MAX_RANGE 64
#include <vector>

extern bool force_all_shadows;
void initLights();

class Light3D : public Node3D {
private:
    static std::vector<Light3D*> lights;
    glm::mat4 projections[6];
    GLuint buffer, depth;
    GLuint lightQuery, shadowQuery;
    bool has_shadows, drawn_shadows;

public:
    glm::vec4 light_color = glm::vec4(1.0f);
    glm::vec3 light_extent = glm::vec3(0.001f);

    Light3D(bool shadows);
    ~Light3D();
    
    static void RenderLights();
    static void RedrawShadows();

    void getProjections();
    virtual bool drawShadowMap(bool force = false);
    static void QueryLights();

protected:
    virtual void drawLight();
    virtual void printLightQuery(int index = -1);
};

#endif
