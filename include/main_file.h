#ifndef MAIN_H
#define MAIN_H

#define GLFW_INCLUDE_NONE // Without this gl.h gets included instead of gl3.h
#define GL_SILENCE_DEPRECATION
#define GLM_FORCE_RADIANS

#include <GLFW/glfw3.h>
#include <OpenGL/gl3.h> // For includes related to OpenGL, make sure their are included after glfw3.h
#include <glm/glm.hpp>
#include <vector>

#include "constants.h"
#include "shaderprogram.h"
#include "nodes/playerNode3d.h"

extern GLFWwindow* main_window;
void resetViewportSize();

enum GeometryTextures {
    G_TEXTURE_COLOR,
    G_TEXTURE_POSITION,
    G_TEXTURE_NORMAL,
    G_TEXTURE_EMISSION,
    G_TEXTURE_MATERIAL,
    G_TEXTURE_LAST
};

extern Node3D *camera;
extern PlayerNode3D *player;
Node3D* getRoot();

extern glm::mat4 V, P;
extern GLuint gBuffer, gDepth;
GLuint gTexture(enum GeometryTextures texture);

extern std::vector<void (*)(int,int)> resize_callback;
void drawTexture(GLuint texture, Shader *shader = NULL);
void printQuery(const char* text, GLuint query, int index = -1);

#endif
