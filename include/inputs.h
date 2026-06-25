#ifndef INPUTS_H
#define INPUTS_H

#define GLFW_INCLUDE_NONE // Without this gl.h gets included instead of gl3.h
#include <GLFW/glfw3.h>

#define GLM_FORCE_RADIANS
#include <glm/glm.hpp>

extern double total_time;
extern double xpos, ypos;

extern int cursor;
void set_cursor(int mode);
float key_axis(int positive, int negative);

extern unsigned int toggles;
void toggle_on(int bits);
void toggle_off(int bits);
bool is_any_toggled(int bits);
bool are_all_toggled(int bits);

#define LIGHTS_BIT (1 << 0)
#define SSAO_BIT (1 << 1)

#define IS_SSAO_ON (toggles & SSAO_BIT)
#define IS_LIGHTS_ON (toggles & LIGHTS_BIT)

inline float exp_lerp(float a, float b, float delta){
	return b - (b - a) * exp(-delta);
}

#endif