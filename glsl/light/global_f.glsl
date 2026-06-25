#version 410 core


// Zmienne jednorodne
uniform sampler2D gColor;
uniform vec4 global;

out vec4 FragColor; //Zmienna wyjsciowa fragment shadera. Zapisuje sie do niej ostateczny (prawie) kolor piksela

in vec2 TexCoords;

void main(void) {
    vec4 color = texture(gColor, TexCoords);
    FragColor.rgb = color.rgb * global.rgb;
    FragColor.a = global.a;
}
