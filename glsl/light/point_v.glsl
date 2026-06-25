#version 410 core

//Zmienne jednorodne
uniform mat4 P;
uniform mat4 V;
uniform mat4 M;

const vec2 vertexList[] = vec2[](
    vec2(-1.0, -1.0),
    vec2( 1.0, -1.0),
    vec2(-1.0,  1.0),

    vec2( 1.0,  1.0),
    vec2(-1.0,  1.0),
    vec2( 1.0, -1.0)
);

out vec2 TexCoords;

void main() {
    mat4 VM = V * M;
    vec2 pos = vertexList[gl_VertexID % 6];
    FragPos = vec4(pos, 0.0, 0.0) + VM[3];
    gl_Position = P * FragPos;
    TexCoords = (vec2[gl_Position] + 1.0) / 2.0;
}