#version 410 core

//Zmienne jednorodne
uniform vec4 albedoColor = vec4(1.0, 1.0, 1.0, 0.0);
uniform sampler2D albedoTex;

uniform sampler2D normalMap;
uniform float normalStrength = 1.0;

uniform sampler2D displacementMap;
uniform float paralaxStrength = 0.0;

uniform sampler2D emissionMap;
uniform vec4 emissionColor = vec4(1.0);

uniform sampler2D materialMap;
uniform float roughness = 0.0;
uniform float metallic = 0.0;
uniform float specular = 0.0;
uniform float anisotropic = 0.0;

//Zmienna wyjsciowa fragment shadera. Zapisuje sie do niej ostateczny (prawie) kolor piksela
layout (location=0) out vec4 gColor;
layout (location=1) out vec4 gPosition;
layout (location=2) out vec4 gNormal;
layout (location=3) out vec4 gEmission;
layout (location=4) out vec4 gMaterial;

//Zmienne interpolowane
in vec2 TexCoords;
in vec4 FragPos;
in vec3 ViewDir;
in mat3 TBN;

const vec3 forward = vec3(0.0, 0.0, 1.0);
vec4 getNormal(vec2 uv) {
	vec4 normal = texture(normalMap, uv);
	if (dot(normal.xyz, normal.xyz) < 0.01) return vec4(forward, 1.0);
	normal.xyz = normal.xyz * 2.0 - 1.0;
	normal.xy *= normalStrength;
	normal.xyz = normalize(normal.xyz);
	return normal;
}

vec2 paralaxUVs(vec2 texCoords) {
	if (paralaxStrength <= 0.0) return texCoords;

	// number of depth layers
    const float minLayers = 4.0;
	const float maxLayers = 16.0;
	float numLayers = mix(maxLayers, minLayers, max(dot(vec3(0.0, 0.0, 1.0), ViewDir), 0.0));
    // calculate the size of each layer
    float layerDepth = 1.0 / numLayers;
    // depth of current layer
    float currentLayerDepth = 0.0;
    // the amount to shift the texture coordinates per layer (from vector P)
    vec2 P = ViewDir.xy * paralaxStrength; 
    vec2 deltaTexCoords = P / numLayers;

	vec2  currentTexCoords     = texCoords;
	float currentDepthMapValue = texture(displacementMap, currentTexCoords).r;
	
	int i = 0;
	while(currentLayerDepth < currentDepthMapValue) {
		// shift texture coordinates along direction of P
		currentTexCoords -= deltaTexCoords;
		// get depthmap value at current texture coordinates
		currentDepthMapValue = texture(displacementMap, currentTexCoords).r;  
		// get depth of next layer
		currentLayerDepth += layerDepth;
		if (++i >= maxLayers) break;
	}

	vec2 prevTexCoords = currentTexCoords + deltaTexCoords;

	// get depth after and before collision for linear interpolation
	float afterDepth  = currentDepthMapValue - currentLayerDepth;
	float beforeDepth = texture(displacementMap, prevTexCoords).r - currentLayerDepth + layerDepth;
	
	// interpolation of texture coordinates
	float weight = afterDepth / (afterDepth - beforeDepth);
	vec2 finalTexCoords = prevTexCoords * weight + currentTexCoords * (1.0 - weight);

	return finalTexCoords;  
}

void main(void) {
	gPosition = FragPos;
	vec2 uv = TexCoords;
	// paralaxUVs(uv);
	vec3 _ = ViewDir;

	vec4 normal = getNormal(uv);
	gNormal.xyz = normalize(TBN * normal.xyz);
	gNormal.a = normal.a;

	vec4 albedo = albedoColor;
	albedo *= texture(albedoTex, uv);
	gColor = albedo;

	vec4 emission = emissionColor;
	emission *= texture(emissionMap, uv);
	gEmission = emission;

	vec4 material = vec4(
		roughness,
		metallic,
		specular,
		anisotropic
	);
	vec4 map = texture(materialMap, uv);
	material.r += 1.0 - map.r;
	material.gb += map.gb;
	gMaterial = material;
}
