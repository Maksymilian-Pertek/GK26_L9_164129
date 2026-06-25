#ifndef MATERIALS_H
#define MATERIALS_H

#include "shaderprogram.h"
#include "textures.h"
#include <vector>

class Material {
public:
    Shader *shader;

    struct ShaderVector {
        char name[128];
        int offset;
        int count;
    };
    struct ShaderTexture {
        char name[128];
        GLuint value;
    };

    std::vector<int> intValues;
    std::vector<float> floatValues;

    std::vector<ShaderVector> intParameters;
    std::vector<ShaderVector> floatParameters;
    std::vector<ShaderTexture> textureParameters;

    Shader* use(Shader *shader = NULL);
};

struct MaterialPack{
    size_t count;
    Material* *materials;
    MaterialPack(Material* *_materials = NULL, size_t _count = 0) : count(_count), materials(_materials){}
    operator bool() const { return materials && count > 0; }
};

void loadMaterials();
void freeMaterials();

Material* loadMaterial(const char* filename);
Material* getMaterial(const char* filename);

MaterialPack getMaterialPack(const char* path);
void freeMaterialPack(const char* path);

#endif