#include "textures.h"

#include <string>
#include <vector>
#include <map>
#include <sstream>
#include <fstream>
#include <sys/types.h>
#include <dirent.h>
#include <cstdlib>

GLuint defaultTextures[D_TEXTURE_LAST];
std::map<std::string,GLuint> texture_map;
std::map<std::string,TexturePack> texture_packs;

void loadTextures() {
    glGenTextures(D_TEXTURE_LAST, defaultTextures); //Zainicjuj uchwyty
    loadTexture(defaultTextures[D_TEXTURE_BLACK], "textures/black.png", GL_NEAREST, GL_NEAREST, GL_REPEAT, GL_REPEAT, false);
    loadTexture(defaultTextures[D_TEXTURE_WHITE], "textures/white.png", GL_NEAREST, GL_NEAREST, GL_REPEAT, GL_REPEAT, false);
    // loadTexture(defaultTextures[D_TEXTURE_NORMAL], "textures/normal.png", GL_NEAREST, GL_NEAREST, GL_REPEAT, GL_REPEAT, false);
}
void freeTextures() {
    glDeleteTextures(D_TEXTURE_LAST, defaultTextures);
}

void loadTexture(GLuint tex, const char* filename, GLint min_filter, GLint mag_filter, GLint wrap_s, GLint wrap_t, bool mipmaps) {
    //Wczytanie do pamięci komputera
    std::vector<unsigned char> image; //Alokuj wektor do wczytania obrazka
    unsigned width, height; //Zmienne do których wczytamy wymiary obrazka

    //Wczytaj obrazek
    unsigned error = lodepng::decode(image, width, height, filename);
    if (error) printf("Error %u!\n", error); 

    //Import do pamięci karty graficznej
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, tex); //Uaktywnij uchwyt
    //Wczytaj obrazek do pamięci KG skojarzonej z uchwytem
    glTexImage2D(
        GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0,
        GL_RGBA, GL_UNSIGNED_BYTE, (unsigned char*) image.data()
    );

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, min_filter);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, mag_filter);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, wrap_s);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, wrap_t);
    if (mipmaps) glGenerateMipmap(GL_TEXTURE_2D);

    std::string key = filename;
    texture_map[key] = tex;
    // printf("Texture: %s loaded!\n", filename);
    glBindTexture(GL_TEXTURE_2D, 0);
}
GLuint getTexture(const char* filename, GLint min_filter, GLint mag_filter, GLint wrap_s, GLint wrap_t, bool mipmaps) {
    std::string key = filename;
    if (texture_map.count(key)) return texture_map.at(key);
    GLuint tex;
    glGenTextures(1, &tex); //Zainicjuj uchwyty
    loadTexture(tex, filename, min_filter, mag_filter, wrap_s, wrap_t, mipmaps);
    return tex;
}
GLuint getTexture(const char* filename) {
    return getTexture(filename, GL_LINEAR, GL_LINEAR, GL_REPEAT, GL_REPEAT, false);
}

TexturePack loadTexturePackFromDirectory(const char* path) {
    DIR *dp;
    struct dirent *ent;
    std::vector<std::string> textures;
    dp = opendir (path);
    std::string key = path;

    if (dp != NULL) {
        while ((ent = readdir(dp)) != NULL) {
            if (ent->d_name[0] == '.') continue;
            // printf("%s\n", ent->d_name);
            textures.push_back(key + ent->d_name);
        }
        (void)closedir(dp);
    }
    else perror("Couldn't open the directory");

    int count = textures.size();
    if (count <= 0) return NULL;

    TexturePack pack((GLuint*)calloc(count, sizeof(GLuint)), count);
    glGenTextures(count, pack.textures); //Zainicjuj uchwyty
    for (size_t i = 0; i < count; i++) {
        loadTexture(pack.textures[i], textures[i].c_str(), GL_LINEAR, GL_LINEAR, GL_REPEAT, GL_REPEAT, false);
    }
    
    texture_packs[key] = pack;
    return pack;
}
TexturePack loadTexturePackFile(const char* path) {
    std::string key = path;
    std::ifstream fsFile(path);
    std::vector<std::string> textures;
    std::string line;
    if (!fsFile) perror("Couldn't open the pack");
    else while(std::getline(fsFile, line)) {
        textures.push_back(line);
    }

    int count = textures.size();
    if (count <= 0) return NULL;

    TexturePack pack((GLuint*)calloc(count, sizeof(GLuint)), count);
    glGenTextures(count, pack.textures); //Zainicjuj uchwyty
    for (size_t i = 0; i < count; i++) {
        loadTexture(pack.textures[i], textures[i].c_str(), GL_NEAREST, GL_NEAREST, GL_REPEAT, GL_REPEAT, false);
    }
    
    texture_packs[key] = pack;
    return pack;
}
TexturePack getTexturePack(const char* path) {
    std::string key = path;
    if (texture_packs.count(key)) return texture_packs.at(key);
    else return loadTexturePackFile(path);
}
void freeTexturePack(const char* path) {
    std::string key = path;
    if (!texture_packs.count(key)) return;
    TexturePack pack = texture_packs.at(key);
    texture_packs.erase(key);
    if (!pack) return;
    glDeleteTextures(pack.count, pack.textures);
    delete pack.textures;
}



void generateColorMIPMaps(GLuint tex) {
    glActiveTexture(GL_TEXTURE0);
    std::vector<unsigned char> reds(256 * 256 * 3,0);
    std::vector<unsigned char> greens(256 * 256 * 3, 0);
    std::vector<unsigned char> blues(256 * 256 * 3, 0);
    std::vector<unsigned char> yellows(256 * 256 * 3, 0);
    std::vector<unsigned char> magentas(256 * 256 * 3, 0);
    std::vector<unsigned char> cyans(256 * 256 * 3, 0);
    std::vector<unsigned char> whites(256 * 256 * 3, 0);
    for (int i = 0; i < 256 * 256 * 3; i += 3) {
        reds[i + 0] = 0xff; greens[i + 1] = 0xff; blues[i + 2] = 0xff;
        yellows[i + 0] = 0xff; yellows[i + 1] = 0xff;
        magentas[i + 0] = 0xff; magentas[i + 2] = 0xff;
        cyans[i + 1] = 0xff; cyans[i + 2] = 0xff;
        whites[i + 0] = 0xff; whites[i + 1] = 0xff; whites[i + 2] = 0xff;
    }
    glBindTexture(GL_TEXTURE_2D, tex);
    unsigned char* pointers[] = {
    reds.data(),greens.data(),blues.data(),yellows.data(),
    magentas.data(),cyans.data(),whites.data()};
    int dim = 256;
    for (int level = 0; level <= 8; level++) {
        glTexImage2D(GL_TEXTURE_2D, level, GL_RGB8, dim, dim, 0,
        GL_RGB, GL_UNSIGNED_BYTE, pointers[(level+1)%7]);
        dim /= 2;
    }
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
}
