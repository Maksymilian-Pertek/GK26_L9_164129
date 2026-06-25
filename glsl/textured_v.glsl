#version 410 core

//Zmienne jednorodne
uniform mat4 P;
uniform mat4 V;
uniform mat4 M;

//Atrybuty
layout (location=0) in vec3 vertex; //wspórzędne wierzcholka w przestrzeni modelu
layout (location=1) in vec3 normal; //normalna powierzchni wierzchołka
layout (location=2) in vec2 texCoords; //wspórzędne teksturowania
layout (location=3) in vec3 tangent; //normalna powierzchni wierzchołka

//Zmienne interpolowane
out vec2 TexCoords;
out vec4 FragPos;
out vec3 ViewDir;
out mat3 TBN;

void main(void) {
    TexCoords = texCoords;
    
    FragPos = M * vec4(vertex, 1.0);
    gl_Position = P * V * FragPos;

    mat3 N = mat3(M);
    vec3 n = normalize(N * normal);
    vec3 t = normalize(N * tangent);
    vec3 bitangent = cross(n, t);
    vec3 b = normalize(N * bitangent);
    TBN = mat3(t, b, n);

    mat3 NBT = transpose(TBN);
    vec3 cameraTangentPos = NBT * vec3(inverse(V)[3]);
    vec3 fragTangentPos = NBT * vec3(FragPos);
    ViewDir = normalize(cameraTangentPos - fragTangentPos);
}
