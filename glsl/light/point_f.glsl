#version 410 core
#define FORCE_LAMBERT
// #define HARD_SHADOWS
// #define NO_SHADOWS


out vec4 FragColor;
in vec2 TexCoords;

// Geometry Buffer
uniform sampler2D gColor;
uniform sampler2D gPosition;
uniform sampler2D gNormal;
uniform sampler2D gMaterial;

// Shadows
uniform samplerCube shadowMap;
uniform bool draw_shadows;
uniform float far_plane;
const float bias = 0.05;
const float normal_bias = 0.1;
const float radius = 0.002;

const int shadow_samples = 20;
const vec3 offsets[20] = vec3[](
   vec3( 1,  1,  1), vec3( 1, -1,  1), vec3(-1, -1,  1), vec3(-1,  1,  1), 
   vec3( 1,  1, -1), vec3( 1, -1, -1), vec3(-1, -1, -1), vec3(-1,  1, -1),
   vec3( 1,  1,  0), vec3( 1, -1,  0), vec3(-1, -1,  0), vec3(-1,  1,  0),
   vec3( 1,  0,  1), vec3(-1,  0,  1), vec3( 1,  0, -1), vec3(-1,  0, -1),
   vec3( 0,  1,  1), vec3( 0, -1,  1), vec3( 0, -1, -1), vec3( 0,  1, -1)
);

// Light
uniform mat4 V;
uniform vec3 lightPos;
uniform vec3 lightExtent;
uniform vec4 lightColor;

const float lambertRatio = 1.0 / 3.14;

const int light_samples = 4;
const vec3 points[4] = vec3[](
    vec3( 1.0,  0.0,  1.0),
    vec3(-1.0,  0.0,  1.0),
    vec3( 1.0,  0.0, -1.0),
    vec3(-1.0,  0.0, -1.0)
);
// const vec3 points[9] = vec3[](
//     vec3( 0.0,  0.0,  0.0),
//     vec3( 1.0,  0.0,  0.0),
//     vec3(-1.0,  0.0,  0.0),
//     vec3( 0.0,  0.0,  1.0),
//     vec3( 1.0,  0.0,  1.0),
//     vec3(-1.0,  0.0,  1.0),
//     vec3( 0.0,  0.0, -1.0),
//     vec3( 1.0,  0.0, -1.0),
//     vec3(-1.0,  0.0, -1.0)
// );
const mat3 faces[6] = mat3[](
    mat3(
        1.0, 0.0, 0.0,
        0.0, 1.0, 0.0,
        0.0, 0.0, 1.0
    ),
    mat3(
        1.0, 0.0, 0.0,
        0.0, -1.0, 0.0,
        0.0, 0.0, 1.0
    ),
    mat3(
        0.0, 1.0, 0.0,
        1.0, 0.0, 0.0,
        0.0, 0.0, 1.0
    ),
    mat3(
        0.0, -1.0, 0.0,
        1.0, 0.0, 0.0,
        0.0, 0.0, 1.0
    ),
    mat3(
        1.0, 0.0, 0.0,
        0.0, 0.0, 1.0,
        0.0, 1.0, 0.0
    ),
    mat3(
        1.0, 0.0, 0.0,
        0.0, 0.0, 1.0,
        0.0, -1.0, 0.0
    )
);


// Helper methods
#define PI (3.1415926535)
#define dot01(a,b) max(dot(a,b), 0.0)
float pow2(float a) { return a * a; }
float pow4(float a) {
    a = a * a;
    return a * a;
}
float pow5(float a) {
    float aa = a * a;
    return a * aa * aa;
}


// Shadow methods
float sampleShadow(vec3 toLight, float lightDst, float diskRadius) {
    vec3 ratio = lightExtent.zxx / lightExtent.yzy;
    
    float shadow = 0.0;
    for(int i = 0; i < shadow_samples; ++i) {
        // sample Point and move it
        vec3 samplePos = offsets[i];
        samplePos *= diskRadius;
        samplePos += toLight;

        float closestDepth = texture(shadowMap, samplePos).r;
        closestDepth *= far_plane;   // undo mapping [0;1]

        closestDepth += bias + diskRadius;
        float difference = lightDst - closestDepth;
        if(difference < 0.0) continue;

        difference /= diskRadius;
        shadow += min(difference, 1.0);
    }
    return shadow / float(shadow_samples);
}


// Diffuse methods
#define ROUGHNESS material.r
#define METALLIC material.g
#define SPECULAR material.b

#define TANGENT TBN[0]
#define BITANGENT TBN[1]
#define NORMAL TBN[2]

#define DOWN vec3(0.0, -1.0, 0.0)
#define UP vec3(0.0, 1.0, 0.0)


#define oneMinusDot5(a,b) pow5(1.0 - dot01(a, b))
float DisneyDiffuse(float fresnelMax, vec3 toLight, vec3 normal, vec3 toCamera) {
    
    float incidentCoeff = oneMinusDot5(toLight, normal);
    float diffuse = mix(1.0, fresnelMax, incidentCoeff);

    float reflectCoeff = oneMinusDot5(toLight, toCamera);
    return diffuse * mix(1.0, fresnelMax, reflectCoeff);
}

float DistributionGGX(float alpha, float halfNormalAngle) {
    alpha *= alpha; halfNormalAngle *= halfNormalAngle;
    return alpha / (PI * pow2((alpha - 1.0) * halfNormalAngle + 1.0));
}
float Fresnel(float fresnelMin, float fresnelMax, float halfLightAngle) {
    return mix(fresnelMin, fresnelMax, pow5(1.0 - halfLightAngle));
}

float lambdaGGX(float a) {
    return (-1.0 + sqrt(1.0 + 1.0 / (a * a))) / 2.0;
}
float GeometricAttenuation(float alpha, float angle) {
    return 1.0 / (1.0 + lambdaGGX(angle / (alpha * sqrt(1.0 - angle * angle))));
}
float ShadowingAndMasking(float alpha, float halfLightAngle, float halfViewAngle) {
    return GeometricAttenuation(alpha, halfLightAngle) * GeometricAttenuation(alpha, halfViewAngle);
}

vec4 getLight(vec4 material, vec3 toLight, vec3 normal, vec3 toCamera) {
    // Intermediate values
    vec3 halfDir = normalize(toLight + toCamera);
    
    float halfViewAngle = dot01(toCamera, halfDir);
    float halfLightAngle = dot01(toLight, halfDir);
    float halfNormalAngle = dot01(normal, halfDir);
    
    float alpha = ROUGHNESS * ROUGHNESS;
    float fresnelMax = 0.5 + 2 * ROUGHNESS * halfLightAngle * halfLightAngle;

    return vec4(
    #ifdef FORCE_LAMBERT
        1.0,
    #else
        DisneyDiffuse(fresnelMax, toLight, normal, toCamera),
    #endif
        DistributionGGX(alpha, halfNormalAngle) *
        Fresnel(SPECULAR, fresnelMax, halfLightAngle) *
        ShadowingAndMasking(alpha, halfLightAngle, halfViewAngle),
        4.0 * halfLightAngle * halfViewAngle, 0.0
    ) * dot01(toLight, normal);
}
vec4 getLightAtFace(vec4 material, vec3 point, vec3 normal, vec3 toCamera, mat3 face) {
    // To face local space
    point /= lightExtent;
    point = face * point;

    if (point.y < 1.0) return vec4(0.0);
    point.y -= 1.0;

    normal = normalize(face * normal);
    toCamera = normalize(face * toCamera);

    // Maximum light across face
    vec4 light = vec4(0.0);
    for (int i = 0; i < light_samples; ++i) {
        vec3 toLight = normalize(points[i] - point);
        vec4 faceLight = getLight(material, toLight, normal, toCamera);
        light = max(light, faceLight);
    }

    // Additional point for consistency
    vec2 clamped = clamp(point.xz, vec2(-1.0), vec2(1.0));
    vec3 toLight = normalize(vec3(clamped.x, 0.0, clamped.y) - point);
    vec4 pointLight = getLight(material, toLight, normal, toCamera);
    light = max(light, pointLight);

    // Ligth ammount
    point.xz = max(abs(point.xz) - 1.0, 0.0);
    point = normalize(point);

    return light * point.y * point.y;
}
vec4 getLightInFace(vec4 material, vec3 point, vec3 normal, vec3 toCamera, mat3 face) {
    // To face local space
    point /= lightExtent;
    point = face * point;
    point.y -= 1.0;

    normal = normalize(face * normal);
    toCamera = normalize(face * toCamera);

    // Maximum light across face
    vec4 light = vec4(0.0);
    for (int i = 0; i < light_samples; ++i) {
        vec3 toLight = normalize(points[i] - point);
        vec4 faceLight = getLight(material, toLight, normal, toCamera);
        light = max(faceLight, light);
    }

    // Additional point for consistency
    vec2 clamped = clamp(point.xz, vec2(-1.0), vec2(1.0));
    vec3 toLight = normalize(vec3(clamped.x, 0.0, clamped.y) - point);
    vec4 pointLight = getLight(material, toLight, normal, toCamera);
    light = max(light, pointLight);
    return light;

    point.y += 1.0;
    float weight = 1.0 / pow2(1.0 + point.y);
    float sum = weight +
        1.0 / pow2(1.0 - point.y) +
        1.0 / pow2(1.0 + point.x) +
        1.0 / pow2(1.0 - point.x) +
        1.0 / pow2(1.0 + point.z) +
        1.0 / pow2(1.0 - point.z);
    // return light * weight / sum;
}




void main(void) {
    vec3 albedoColor = texture(gColor, TexCoords).rgb;
    vec4 material = texture(gMaterial, TexCoords);

    vec3 normal = texture(gNormal, TexCoords).xyz;
    if (dot(normal, normal) <= 0.01) discard;
    else normal = normalize(normal);

    vec3 tangent = normalize(cross(normal, UP));
    vec3 bitangent = normalize(cross(normal, tangent));
    mat3 TBN = mat3(tangent, bitangent, normal);

    vec3 worldPos = texture(gPosition, TexCoords).xyz;
    vec3 fromLight = worldPos - lightPos;

    // vec3 surfacePos = lightPos + clamp(fromLight, -lightExtent, lightExtent);
    // vec3 fromSurface = worldPos - surfacePos;

    #define surfacePos lightPos
    #define fromSurface fromLight

    vec3 cameraPos = vec3(inverse(V)[3]);
    vec3 toCamera = cameraPos - worldPos;

    float viewDst = length(toCamera);
    float lightDst = length(fromLight);
    // float surfDist = length(fromSurface);
    float surfDist = lightDst;
    if (surfDist >= far_plane) discard;




    float shadow = 0.0;
    #ifndef NO_SHADOWS
    if (draw_shadows) {
        vec3 shadowCoord = fromLight + normal * normal_bias;
    #ifdef HARD_SHADOWS
        float closestDepth = texture(shadowMap, shadowCoord).r;
        if (lightDst - bias > closestDepth * far_plane) discard;
    #else
        float angle = 1.0 - dot(normalize(fromLight), normal);
        float diskRadius = (1.0 + viewDst + lightDst + angle) * radius;

        shadow = sampleShadow(shadowCoord, lightDst, diskRadius);
        // shadow *= min(lightDst / (lightDst - surfDist), 1.0);
        // shadow *= min(4.0 * attenuation, 1.0);

        // float inside = dot(abs(fromLight), lightExtent);
        // inside /= dot(lightExtent, lightExtent);
        // shadow *= clamp(inside, 0.0, 1.0);
    #endif
        // if (shadow >= 1.0) discard;
    }
    #endif




    float attenuation = 1.0;

    // if (surfDist >= 0.0) {
        attenuation /= (surfDist / lightColor.a) + 1.0;
        // if (attenuation < 0.004) discard;

        // if (lightExtent.x + lightExtent.y + lightExtent.z >= 0.01) {
        //     for (int i = 0; i < 6; ++i) {
        //         light += getLightAtFace(material, fromLight, normal, toCamera, faces[i]);
        //     }
        // }
        // else {
            toCamera = normalize(toCamera);
            fromLight = normalize(fromLight);
            vec4 light = getLight(material, -fromLight, normal, toCamera);
        // }
    // }
    // else if (surfDist < 0.0) {
    //     for (int i = 0; i < 6; ++i) {
    //         vec4 faceLight = getLightInFace(material, fromLight, normal, toCamera, faces[i]);
    //         light = max(faceLight, light);
    //         // light += faceLight;
    //     }
    // }

    float diffuseValue = light.x * (1.0 - METALLIC);
    vec3 specularColor = mix(vec3(1.0), albedoColor, METALLIC);
    float denominator = light.z;
    float specularValue;
    if (specularValue > 0.0 && denominator <= 0.0) specularValue = 1.0;
    else specularValue = clamp(light.y / denominator, 0.0, 1.0);

    FragColor.rgb = albedoColor * diffuseValue;
    FragColor.rgb += specularColor * specularValue;

    FragColor.rgb *= lightColor.rgb;
    FragColor.a = diffuseValue + specularValue;

    FragColor *= attenuation;
    FragColor *= 1.0 - shadow;
}
