#version 410 core


uniform mat4 P;
uniform mat4 V;

uniform sampler2D gPosition;
uniform sampler2D gNormal;

uniform sampler2D texNoise;
uniform vec2 noiseScale;

#define SAMPLE_COUNT 16
uniform vec3 samples[SAMPLE_COUNT];

const float radius = 0.2;
const float bias = 0.005;

out float FragColor;

in vec2 TexCoords;


vec4 toView(vec3 pos) {
    return V * vec4(pos, 1.0);
} 

void main(void) {
	vec3 worldPos = texture(gPosition, TexCoords).xyz;
    if (dot(worldPos, worldPos) == 0.0) discard;
    vec3 fragPos = toView(worldPos).xyz;

    mat3 N         = transpose(inverse(mat3(V)));
    vec3 normal    = N * texture(gNormal, TexCoords).xyz;
    vec3 randomVec = texture(texNoise, TexCoords * noiseScale).xyz;

    vec3 tangent   = normalize(randomVec - normal * dot(randomVec, normal));
    vec3 bitangent = cross(normal, tangent);
    mat3 TBN       = mat3(tangent, bitangent, normal);

    float occlusion = 0.0;
    for(int i = 0; i < SAMPLE_COUNT; ++i) {
        // get sample position
        vec3 samplePos = TBN * samples[i]; // from tangent to view-space
        float stepLen = radius * -fragPos.z;
        samplePos = fragPos + samplePos * stepLen;

        vec4 offset = vec4(samplePos, 1.0);
        offset      = P * offset;    // from view to clip-space
        offset.xyz /= offset.w;               // perspective divide
        offset.xyz  = offset.xyz * 0.5 + 0.5; // transform to range 0.0 - 1.0

        vec3 sampledPos = texture(gPosition, offset.xy).xyz;
        if (dot(sampledPos, sampledPos) == 0.0) continue;

        float sampleDepth = toView(sampledPos).z;
        if (sampleDepth < samplePos.z + bias) continue;

        occlusion += smoothstep(0.0, 1.0, radius / abs(fragPos.z - sampleDepth));
    }
    FragColor = 1.0 - (occlusion / float(SAMPLE_COUNT));
}
