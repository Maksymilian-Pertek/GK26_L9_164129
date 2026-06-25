#ifndef TEXTURES_H
#define TEXTURES_H

#define GL_SILENCE_DEPRECATION
#include <OpenGL/gl3.h>
#include "lodepng.h"

enum DefaultTextures {
    D_TEXTURE_BLACK,
    D_TEXTURE_WHITE,
    D_TEXTURE_NORMAL,
    D_TEXTURE_LAST
};

extern GLuint defaultTextures[D_TEXTURE_LAST];

struct TexturePack{
    size_t count;
    GLuint* textures;
    TexturePack(GLuint* _textures = NULL, size_t _count = 0) : count(_count), textures(_textures){}
    operator bool() const { return textures && count > 0; }
};

void loadTextures();
void freeTextures();

void loadTexture(GLuint tex, const char* filename, GLint min_filter, GLint mag_filter, GLint wrap_s, GLint wrap_t, bool mipmaps);
GLuint getTexture(const char* filename, GLint min_filter, GLint mag_filter, GLint wrap_s, GLint wrap_t, bool mipmaps);
GLuint getTexture(const char* filename);

TexturePack getTexturePack(const char* directory);
void freeTexturePack(const char* directory);

#endif