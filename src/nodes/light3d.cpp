#include "nodes/light3d.h"
#include "nodes/model3d.h"
#include "main_file.h"

#include <glm/gtc/type_ptr.hpp>

#include <iostream>
#include <chrono>

Shader *lightShader;
Shader *shadowShader;
std::vector<Light3D*> Light3D::lights;

glm::mat4 directions[6] {
    glm::lookAt(glm::vec3(0.0), glm::vec3( 1.0,  0.0,  0.0), glm::vec3(0.0, -1.0,  0.0)),
    glm::lookAt(glm::vec3(0.0), glm::vec3(-1.0,  0.0,  0.0), glm::vec3(0.0, -1.0,  0.0)),
    glm::lookAt(glm::vec3(0.0), glm::vec3( 0.0,  1.0,  0.0), glm::vec3(0.0,  0.0,  1.0)),
    glm::lookAt(glm::vec3(0.0), glm::vec3( 0.0, -1.0,  0.0), glm::vec3(0.0,  0.0, -1.0)),
    glm::lookAt(glm::vec3(0.0), glm::vec3( 0.0,  0.0,  1.0), glm::vec3(0.0, -1.0,  0.0)),
    glm::lookAt(glm::vec3(0.0), glm::vec3( 0.0,  0.0, -1.0), glm::vec3(0.0, -1.0,  0.0))
};
void Light3D::getProjections() {
    float range = SHADOW_MAX_RANGE * light_color.a;
    float ratios[3] = {
        light_extent.x / light_extent.y,
        light_extent.x / light_extent.z,
        light_extent.z / light_extent.y
    };
    for (size_t i = 0; i < 6; i++) {
        size_t j = i >> 1;
        float ratio = ratios[j];
        float ext = light_extent[j];
        projections[i] = glm::perspective(
            glm::radians(90.0f), 
            ratio, 0.01f, range + ext
        );
    }
}

void initLights() {
    lightShader = getShader("shaders/light.sp");
    shadowShader = getShader("shaders/shadow.sp");
}



Light3D::Light3D(bool shadows) : has_shadows(shadows) {
    name = "light";
    lights.push_back(this);
    glGenQueries(1, &shadowQuery);
    glGenQueries(1, &lightQuery);

    if (!has_shadows) return;
    glGenTextures(1, &depth);
    glBindTexture(GL_TEXTURE_CUBE_MAP, depth);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE); 
    for (unsigned int i = 0; i < 6; ++i) glTexImage2D(
        GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, GL_DEPTH_COMPONENT, 
        SHADOW_MAP_RESOLUTION, SHADOW_MAP_RESOLUTION, 0,
        GL_DEPTH_COMPONENT, GL_FLOAT, NULL
    );

	glGenFramebuffers(1, &buffer);
    glBindFramebuffer(GL_FRAMEBUFFER, buffer);
    glFramebufferTexture(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, depth, 0);
    glDrawBuffer(GL_NONE);
    glReadBuffer(GL_NONE);

    getProjections();
    drawShadowMap();
}
Light3D::~Light3D() {
	lights.erase(
	std::remove(
		lights.begin(),
		lights.end(),
		this
	), lights.end());

    if (!has_shadows) return;
    glDeleteTextures(1, &depth);
	glDeleteFramebuffers(1, &buffer);
}



void Light3D::RenderLights() {
	size_t count = lights.size();
	for (size_t i = 0; i < count; i++) {
		lights[i]->drawLight();
	}
}
void Light3D::drawLight() {
    if (has_shadows && !drawn_shadows) return;
    glm::vec3 world_pos = glm::vec3(global[3]);
    glBeginQuery(GL_TIME_ELAPSED, lightQuery);
    glm::vec3 view_pos = V * glm::vec4(world_pos, 1.0);
    
    lightShader->use();
    glActiveTexture(GL_TEXTURE5);
    glBindTexture(GL_TEXTURE_CUBE_MAP, depth);
    glUniform1i(lightShader->u("shadowMap"), 5);
    float shadow_range = SHADOW_MAX_RANGE * light_color.a;
    glUniform1f(lightShader->u("far_plane"), shadow_range);
    glUniform1i(lightShader->u("draw_shadows"), has_shadows);
    // glUniformMatrix4fv(lightShader->u("M"), 1, false, glm::value_ptr(M));
    glUniform3fv(lightShader->u("lightPos"), 1, glm::value_ptr(world_pos));
    // glUniform3fv(lightShader->u("lightExtent"), 1, glm::value_ptr(light_extent));
    glUniform4fv(lightShader->u("lightColor"), 1, glm::value_ptr(light_color));
    glDrawArrays(GL_TRIANGLES, 0, 3);
    glEndQuery(GL_TIME_ELAPSED);
}

bool force_all_shadows = false;
#define shadow_budget 4
size_t shadow_index = 0;
void Light3D::RedrawShadows() {
    size_t count = lights.size();
    if (count == 0) return;
    
    if (force_all_shadows) {
        for (size_t i = 0; i < count; i++) {
            lights[i]->drawShadowMap(true);
        }
        return;
    }
    for (size_t i = 0; i < shadow_budget; ) {
        if (lights[shadow_index++]->drawShadowMap()) i++;
        if (shadow_index >= count) goto reset_index;
    }
    if (shadow_index < count) return;
reset_index: shadow_index = 0;
}
bool Light3D::drawShadowMap(bool force) {
    if (!has_shadows) return false;

    glm::vec3 world_pos = glm::vec3(global[3]);
    float range = SHADOW_MAX_RANGE * light_color.a;

    if (!force) {
        glm::vec3 player_pos = player->transform.get_position();
        if (glm::distance(world_pos, player_pos) > range) return false;
    }

    glBeginQuery(GL_TIME_ELAPSED, shadowQuery);
    glBindFramebuffer(GL_FRAMEBUFFER, buffer);
    glViewport(0, 0, SHADOW_MAP_RESOLUTION, SHADOW_MAP_RESOLUTION);
    glClear(GL_DEPTH_BUFFER_BIT);
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_DEPTH_WRITEMASK);
    
    shadowShader->use();
    glUniform1f(shadowShader->u("far_plane"), range);
    glUniformMatrix4fv(shadowShader->u("P"), 6, false, glm::value_ptr(projections[0]));
        
    glm::mat4 M = glm::translate(I, -world_pos);
    Model3D::renderGeometry(M, shadowShader);
    glEndQuery(GL_TIME_ELAPSED);
    drawn_shadows = true;
    return true;
}

void Light3D::QueryLights() {
	size_t count = lights.size();
	for (size_t i = 0; i < count; i++) {
		lights[i]->printLightQuery(i);
	}
}
void Light3D::printLightQuery(int index) {
    printQuery("Light", lightQuery, index);
    if (has_shadows) printQuery("\tShadows", shadowQuery, index);
}