#version 410 core


layout (location=0) out vec4 FragColor; //Zmienna wyjsciowa fragment shadera. Zapisuje sie do niej ostateczny (prawie) kolor piksela

uniform sampler2D mask;
uniform vec2 texelSize;

in vec2 TexCoords;

#define MARGIN 2
#define SIZE (MARGIN * 2)


void main(void) {
    float result = 0.0;
    for (int x = -MARGIN; x < MARGIN; ++x) {
        for (int y = -MARGIN; y < MARGIN; ++y) {
            vec2 offset = vec2(float(x), float(y)) * texelSize;
            result += texture(mask, TexCoords + offset).r;
        }
    }
    result /= SIZE * SIZE;

    // float result = texture(mask, TexCoords).r;

    FragColor.rgb = vec3(0.0);
    FragColor.a = 1.0 - result;
}
