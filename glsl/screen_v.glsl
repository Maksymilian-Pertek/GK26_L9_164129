#version 410 core


const vec2 vertexList[] = vec2[](
    vec2(-1.0, -1.0),
    vec2( 3.0, -1.0),
    vec2(-1.0,  3.0)
);

out vec2 TexCoords;

void main() {
    vec2 pos = vertexList[gl_VertexID % 3];
    gl_Position = vec4(pos, 0.0, 1.0);
    TexCoords = (pos + 1.0) / 2.0;
    
}