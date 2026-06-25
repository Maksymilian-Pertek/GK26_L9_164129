#version 410 core


uniform float far_plane;

in vec4 FragPos;

void main() {
    float dst = length(FragPos.xyz);
    if (dst <= 0) discard;
    gl_FragDepth = dst / far_plane;
} 