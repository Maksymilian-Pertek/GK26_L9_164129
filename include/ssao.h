#ifndef SSAO_H
#define SSAO_H

#define GLFW_INCLUDE_NONE
#define GL_SILENCE_DEPRECATION
#include <GLFW/glfw3.h>
#include <OpenGL/gl3.h>
#include <glm/glm.hpp>
#include "shaderprogram.h"

GLuint maskSSAO();
void renderSSAO();
void initSSAO();
void freeSSAO();

extern GLuint maskQuery, ssaoQuery;

#endif
