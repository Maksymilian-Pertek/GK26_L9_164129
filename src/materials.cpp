#include "materials.h"
#include "constants.h"

#include <string>
#include <vector>
#include <map>
#include <sstream>
#include <fstream>
#include <sys/types.h>
#include <dirent.h>
#include <cstdlib>

std::map<std::string,Material*> material_map;
std::map<std::string,MaterialPack> material_packs;

Shader* Material::use(Shader *shader) {
    if (!shader) shader = this->shader;
    if (!shader) return NULL;
    shader->use();
    for (size_t i = 0; i < intParameters.size(); i++) {
        ShaderVector param = intParameters[i];
        switch (param.count) {
        case 1:
            glUniform1iv(shader->u(param.name), 1, &intValues[param.offset]);
            break;
        case 2:
            glUniform2iv(shader->u(param.name), 1, &intValues[param.offset]);
            break;
        case 3:
            glUniform3iv(shader->u(param.name), 1, &intValues[param.offset]);
            break;
        case 4:
            glUniform4iv(shader->u(param.name), 1, &intValues[param.offset]);
            break;
        }
    }
    for (size_t i = 0; i < floatParameters.size(); i++) {
        ShaderVector param = floatParameters[i];
        switch (param.count) {
        case 1:
            glUniform1fv(shader->u(param.name), 1, &floatValues[param.offset]);
            break;
        case 2:
            glUniform2fv(shader->u(param.name), 1, &floatValues[param.offset]);
            break;
        case 3:
            glUniform3fv(shader->u(param.name), 1, &floatValues[param.offset]);
            break;
        case 4:
            glUniform4fv(shader->u(param.name), 1, &floatValues[param.offset]);
            break;
        }
    }
    for (size_t i = 0; i < textureParameters.size(); i++) {
        ShaderTexture param = textureParameters[i];
        if (param.value >= 0) {
            glActiveTexture(ACTIVATE(i));
            glBindTexture(GL_TEXTURE_2D, param.value);
            glUniform1i(shader->u(param.name), i);
        }
        else glUniform1i(shader->u(param.name), -1);
    }
    return shader;
}

void loadMaterials() { }
void freeMaterials() { }

Material* loadMaterial(const char* path) {
    Material *material = new Material();
    std::string key = path;
    material_map[key] = material;
    
    FILE *file = fopen(path, "r");
    if (!file) return material;

    char lineHeader[128];
    while(1) {
        // read the first word of the line
        int res = fscanf(file, "%s", lineHeader);
        if (res == EOF) break; // EOF = End Of File. Quit the loop.
        // else : parse lineHeader

        if (strcmp(lineHeader, "shader") == 0) {
            char pathname[128];
            int matches = fscanf(file, "%s\n", pathname);
            if (matches < 1) material->shader = NULL;
            else material->shader = getShader(pathname);
        }
        else if (strcmp(lineHeader, "int") == 0) {
            char param_name[128];
            int values[4]; int count = 0;
            int matches = fscanf(file, "%d %s %d/%d/%d/%d",
                &count, param_name,
                &values[0], &values[1], &values[2], &values[3]
            );
            if (matches != count+1) continue;
            Material::ShaderVector param;
            strcpy(param.name, param_name);
            param.count = count;
            param.offset = material->intValues.size();
            for (size_t i = 0; i < count; i++) {
                material->intValues.push_back(values[i]);
            }
            material->intParameters.push_back(param);
        }
        else if (strcmp(lineHeader, "float") == 0) {
            char param_name[128];
            float values[4]; int count = 0;
            int matches = fscanf(file, "%d %s %f/%f/%f/%f",
                &count, param_name,
                &values[0], &values[1], &values[2], &values[3]
            );
            if (matches < count+2) continue;
            Material::ShaderVector param;
            strcpy(param.name, param_name);
            param.count = count;
            param.offset = material->floatValues.size();
            for (size_t i = 0; i < count; i++) {
                material->floatValues.push_back(values[i]);
            }
            material->floatParameters.push_back(param);
            // printf("%s(%d): %f/%f/%f/%f\n", param_name, count, values[0], values[1], values[2], values[3]);
        }
        else if (strcmp(lineHeader, "sampler") == 0) {
            char param_name[128], texture_name[128];
            int matches = fscanf(file, "%s %s",
                param_name, texture_name
            );
            if (matches < 2) continue;
            Material::ShaderTexture param;
            strcpy(param.name, param_name);
            param.value = getTexture(texture_name);
            material->textureParameters.push_back(param);
        }
    }

    return material;
}
Material* getMaterial(const char* filename) {
    std::string key = filename;
    if (material_map.count(key)) return material_map.at(key);
    return loadMaterial(filename);
}

MaterialPack loadMaterialPackFromDirectory(const char* path) {
    DIR *dp;
    struct dirent *ent;
    std::vector<std::string> materials;
    dp = opendir (path);
    std::string key = path;

    if (dp != NULL) {
        while ((ent = readdir(dp)) != NULL) {
            if (ent->d_name[0] == '.') continue;
            // printf("%s\n", ent->d_name);
            materials.push_back(key + ent->d_name);
        }
        (void)closedir(dp);
    }
    else perror("Couldn't open the directory");

    int count = materials.size();
    if (count <= 0) return NULL;

    MaterialPack pack((Material**)calloc(count, sizeof(Material*)), count);
    for (size_t i = 0; i < count; i++) {
        pack.materials[i] = loadMaterial(materials[i].c_str());
    }
    
    material_packs[key] = pack;
    return pack;
}
MaterialPack loadMaterialPackFile(const char* path) {
    std::string key = path;
    std::ifstream fsFile(path);
    std::vector<std::string> materials;
    std::string line;
    if (!fsFile) perror("Couldn't open the pack");
    else while(std::getline(fsFile, line)) {
        materials.push_back(line);
    }

    int count = materials.size();
    if (count <= 0) return NULL;

    MaterialPack pack((Material**)calloc(count, sizeof(Material*)), count);
    for (size_t i = 0; i < count; i++) {
        pack.materials[i] = loadMaterial(materials[i].c_str());
    }
    
    material_packs[key] = pack;
    return pack;
}
MaterialPack getMaterialPack(const char* path) {
    std::string key = path;
    if (material_packs.count(key)) return material_packs.at(key);
    else return loadMaterialPackFile(path);
}
void freeMaterialPack(const char* path) {
    std::string key = path;
    if (!material_packs.count(key)) return;
    MaterialPack pack = material_packs.at(key);
    material_packs.erase(key);
    if (!pack) return;
    delete pack.materials;
}