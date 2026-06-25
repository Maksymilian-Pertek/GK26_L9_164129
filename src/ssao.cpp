#include "ssao.h"
#include "inputs.h"
#include "main_file.h"

#include <glm/gtc/type_ptr.hpp>
#include <vector>
#include <random>

GLuint noiseTexture = 0;
GLuint ssaoBuffer = 0, ssaoValue = 0;
Shader *ssao, *blur;
int w, h;

GLuint maskQuery, ssaoQuery;

#define DOWNSCALE 1
#define SAMPLE_COUNT 16
glm::vec3 ssaoKernel[SAMPLE_COUNT];
void initializeRandomValues() {
    std::uniform_real_distribution<float> randomFloats(0.0, 1.0); // random floats between [0.0, 1.0]
    std::default_random_engine generator;

    for (unsigned int i = 0; i < SAMPLE_COUNT; ++i) {
        glm::vec3 sample(
            randomFloats(generator) * 2.0 - 1.0, 
            randomFloats(generator) * 2.0 - 1.0, 
            randomFloats(generator)
        );
        sample  = glm::normalize(sample);
        sample *= randomFloats(generator);
        
        float scale = (float)i / SAMPLE_COUNT; 
        scale = 0.1f + scale * scale * 0.9f;
        sample *= scale;
        ssaoKernel[i] = sample;
    }

    glm::vec3 ssaoNoise[16];
    for (unsigned int i = 0; i < 16; i++) {
        glm::vec3 noise(
            randomFloats(generator) * 2.0 - 1.0, 
            randomFloats(generator) * 2.0 - 1.0, 
            0.0f); 
        ssaoNoise[i] = noise;
    }

    if (!noiseTexture) glGenTextures(1, &noiseTexture);
    glBindTexture(GL_TEXTURE_2D, noiseTexture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB16F, 4, 4, 0, GL_RGB, GL_FLOAT, &ssaoNoise[0]);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
}
void setScreenSize(int width, int height) {
    w = width >> DOWNSCALE;
    h = height >> DOWNSCALE;

    glBindTexture(GL_TEXTURE_2D, ssaoValue);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RED, w, h, 0, GL_RED, GL_FLOAT, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
}


GLuint maskSSAO() {
    glBeginQuery(GL_TIME_ELAPSED, maskQuery);
    glBindFramebuffer(GL_FRAMEBUFFER, ssaoBuffer);
    glClear(GL_COLOR_BUFFER_BIT);
    glViewport(0, 0, w, h);

	glDisable(GL_BLEND);
	glDisable(GL_DEPTH_TEST);
	glDisable(GL_DEPTH_WRITEMASK);
    
    ssao->use();
	glUniformMatrix4fv(ssao->u("P"), 1, false, glm::value_ptr(P));
    glUniformMatrix4fv(ssao->u("V"), 1, false, glm::value_ptr(V));
    glUniform3fv(ssao->u("samples"), SAMPLE_COUNT, glm::value_ptr(ssaoKernel[0]));
    glUniform2f(ssao->u("noiseScale"), w / 4.0f, h / 4.0f);

    glUniform1i(ssao->u("gPosition"), G_TEXTURE_POSITION);
    glUniform1i(ssao->u("gNormal"), G_TEXTURE_NORMAL);

    glActiveTexture(ACTIVATE(G_TEXTURE_LAST));
    glBindTexture(GL_TEXTURE_2D, noiseTexture);
    glUniform1i(ssao->u("texNoise"), G_TEXTURE_LAST);

    glDrawArrays(GL_TRIANGLES, 0, 3);
    glEndQuery(GL_TIME_ELAPSED);
    resetViewportSize();
    return ssaoValue;
}
void renderSSAO() {
    // GLuint mask = maskSSAO();
    glBeginQuery(GL_TIME_ELAPSED, ssaoQuery);
	// glBindFramebuffer(GL_FRAMEBUFFER, 0);

	glEnable(GL_BLEND);
	glDisable(GL_DEPTH_TEST);
	glDisable(GL_DEPTH_WRITEMASK);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); 

    blur->use();
    glUniform2f(blur->u("texelSize"), 1.0f / w, 1.0f / h);

    glActiveTexture(ACTIVATE(G_TEXTURE_LAST));
    glBindTexture(GL_TEXTURE_2D, ssaoValue);
    glUniform1i(blur->u("mask"), G_TEXTURE_LAST);
    
    glDrawArrays(GL_TRIANGLES, 0, 3);
    glEndQuery(GL_TIME_ELAPSED);
}


void initSSAO() {
    toggle_on(SSAO_BIT);
    initializeRandomValues();

    if (!ssaoValue) glGenTextures(1, &ssaoValue);
    if (!ssaoBuffer) glGenFramebuffers(1, &ssaoBuffer);

    if (!maskQuery) glGenQueries(1, &maskQuery);
    if (!ssaoQuery) glGenQueries(1, &ssaoQuery);

	glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, ssaoValue);

    glBindFramebuffer(GL_FRAMEBUFFER, ssaoBuffer);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, ssaoValue, 0);

    resize_callback.push_back(&setScreenSize);

    blur = new Shader("glsl/screen_v.glsl", NULL, "glsl/ssao/blur_f.glsl");
    ssao = new Shader("glsl/screen_v.glsl", NULL, "glsl/ssao/ssao_f.glsl");
}
void freeSSAO() {
    glDeleteTextures(1, &noiseTexture);

    glDeleteFramebuffers(1, &ssaoBuffer);
    glDeleteTextures(1, &ssaoValue);

    glDeleteQueries(1, &maskQuery);
    glDeleteQueries(1, &ssaoQuery);

	delete ssao;
    delete blur;
}