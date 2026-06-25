#version 410 core


// Zmienne jednorodne
uniform sampler2D gEmission;

out vec4 FragColor; //Zmienna wyjsciowa fragment shadera. Zapisuje sie do niej ostateczny (prawie) kolor piksela

in vec2 TexCoords;

void main(void) {
    vec4 emission = texture(gEmission, TexCoords);
    FragColor.rgb = emission.rgb;
    FragColor.a = emission.a;
}
