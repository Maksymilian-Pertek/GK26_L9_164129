#version 410 core


layout (triangles) in;
layout (triangle_strip, max_vertices=18) out;

uniform mat4 P[6];
// uniform mat4 V[6];
const mat4 V[] = mat4[](
    mat4(
        0.0, 0.0, -1.0, 0.0, 
        0.0, -1.0, 0.0, 0.0, 
        -1.0, 0.0, 0.0, 0.0, 
        0.0, 0.0, 0.0, 1.0
    ),
    mat4(
        0.0, 0.0, 1.0, 0.0, 
        0.0, -1.0, 0.0, 0.0, 
        1.0, 0.0, 0.0, 0.0, 
        0.0, 0.0, 0.0, 1.0
    ),
    mat4(
        1.0, 0.0, 0.0, 0.0, 
        0.0, 0.0, -1.0, 0.0, 
        0.0, 1.0, 0.0, 0.0, 
        0.0, 0.0, 0.0, 1.0
    ),
    mat4(
        1.0, 0.0, 0.0, 0.0, 
        0.0, 0.0, 1.0, 0.0, 
        0.0, -1.0, 0.0, 0.0, 
        0.0, 0.0, 0.0, 1.0
    ),
    mat4(
        1.0, 0.0, 0.0, 0.0, 
        0.0, -1.0, 0.0, 0.0, 
        0.0, 0.0, -1.0, 0.0, 
        0.0, 0.0, 0.0, 1.0
    ),
    mat4(
        -1.0, 0.0, 0.0, 0.0, 
        0.0, -1.0, 0.0, 0.0, 
        0.0, 0.0, 1.0, 0.0, 
        0.0, 0.0, 0.0, 1.0
    )
);

out vec4 FragPos; // FragPos from GS (output per emitvertex)

void main() {
    for(int face = 0; face < 6; ++face) {
        gl_Layer = face; // built-in variable that specifies to which face we render.
        for(int i = 0; i < 3; ++i) { // for each triangle vertex
            FragPos = gl_in[i].gl_Position;
            gl_Position = P[face] * V[face] * FragPos;
            EmitVertex();
        }    
        EndPrimitive();
    }
}