#version 410 core


out vec4 FragColor; //Zmienna wyjsciowa fragment shadera. Zapisuje sie do niej ostateczny (prawie) kolor piksela

uniform sampler2D tex;

// Geometry Buffer
uniform sampler2D gColor;
uniform sampler2D gPosition;
uniform sampler2D gNormal;
uniform sampler2D gEmission;
uniform sampler2D gMaterial;

in vec2 TexCoords;

void main(void) {
    FragColor = texture(tex, TexCoords);
}
