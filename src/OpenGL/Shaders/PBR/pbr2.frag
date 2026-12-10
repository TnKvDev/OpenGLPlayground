#version 330 
const float PI = 3.14159265359;

in vec3 Normal;
in vec3 FragPos;
in vec2 TexCoord;

out vec4 FragColor;
  
uniform vec3 albedo;
uniform vec3 baseReflectance;   // F0 for dielectrics (was misspelled baseReflactance)
uniform vec3 baseReflactance;   // kept as alias so main.cpp doesn't need a rename yet
uniform vec3 emissivity;
uniform float metallic;
uniform float roughness;

uniform vec3 lightColor;
uniform vec3 lightPos;
uniform vec3 lightColor2;       // fill light color
uniform vec3 lightPos2;         // fill light position
uniform vec3 camPos;

uniform sampler2D ourTexture;

// GGX/Trowbridge-Reitz Normal Distribution Function
float D(float alpha, vec3 N, vec3 H) {
    float a2 = alpha * alpha;
    float NdotH = max(dot(N, H), 0.0);
    float denom = PI * pow((NdotH * NdotH) * (a2 - 1.0) + 1.0, 2.0);
    return a2 / max(denom, 0.000001);
}

// Schlick-GGX Geometry Shadowing (k remapped for direct lighting)
// NOTE: pass raw roughness here, NOT roughness^2
float G1(float roughness, vec3 N, vec3 X) {
    float NdotX = max(dot(N, X), 0.0);
    float r = roughness + 1.0;
    float k = (r * r) / 8.0;   // Epic Games direct-lighting remap
    return NdotX / max(NdotX * (1.0 - k) + k, 0.000001);
}

// Smith's combined geometry term
float G(float roughness, vec3 N, vec3 V, vec3 L) {
    return G1(roughness, N, V) * G1(roughness, N, L);
}

// Fresnel-Schlick
vec3 F(vec3 F0, vec3 V, vec3 H) {
    return F0 + (vec3(1.0) - F0) * pow(1.0 - max(dot(V, H), 0.0), 5.0);
}

// Single-light Cook-Torrance contribution
vec3 CookTorrance(vec3 N, vec3 V, vec3 L, vec3 F0, float alpha, vec3 lColor) {
    vec3 H = normalize(V + L);

    vec3 Ks = F(F0, V, H);             // Fresnel (reused for energy conservation)
    vec3 Kd = (vec3(1.0) - Ks) * (1.0 - metallic);

    vec3 lambert = albedo / PI;

    // alpha for D/G: use roughness^2 for D, raw roughness for G
    float NDF = D(alpha, N, H);
    float Geo = G(roughness, N, V, L); // <-- raw roughness, not alpha

    vec3  num   = NDF * Geo * Ks;
    float denom = 4.0 * max(dot(V, N), 0.0) * max(dot(L, N), 0.0);
    vec3  spec  = num / max(denom, 0.000001);

    float NdotL = max(dot(N, L), 0.0);
    return (Kd * lambert + spec) * lColor * NdotL;
}

vec3 PBR() {
    vec3 N = normalize(Normal);
    vec3 V = normalize(camPos - FragPos);

    // Determine F0: interpolate between dielectric default and tinted metallic
    // Support old typo uniform name as fallback
    vec3 F0 = mix(baseReflectance, albedo, metallic);

    float alpha = roughness * roughness; // perceptual roughness -> linear alpha

    // Primary light
    vec3 L1 = normalize(lightPos - FragPos);
    vec3 Lo = CookTorrance(N, V, L1, F0, alpha, lightColor);

    // Fill / secondary light
    vec3 L2 = normalize(lightPos2 - FragPos);
    Lo += CookTorrance(N, V, L2, F0, alpha, lightColor2);

    vec3 ambient = vec3(0.03) * albedo; // subtle ambient; IBL would go here
    return ambient + emissivity + Lo;

}

vec3 PBR_tex() {
    vec3 N = normalize(Normal);
    vec3 V = normalize(camPos - FragPos);

    vec3 surfaceAlbedo = albedo * texture(ourTexture, TexCoord).rgb;

    // Determine F0: interpolate between dielectric default and tinted metallic
    // Support old typo uniform name as fallback
    vec3 F0 = mix(baseReflectance, surfaceAlbedo, metallic);

    float alpha = roughness * roughness; // perceptual roughness -> linear alpha

    // Primary light
    vec3 L1 = normalize(lightPos - FragPos);
    vec3 Lo = CookTorrance(N, V, L1, F0, alpha, lightColor);

    // Fill / secondary light
    vec3 L2 = normalize(lightPos2 - FragPos);
    Lo += CookTorrance(N, V, L2, F0, alpha, lightColor2);

    vec3 ambient = vec3(0.03) * surfaceAlbedo; // subtle ambient; IBL would go here
    return ambient + emissivity + Lo;
}

void main() {
    vec3 color = PBR_tex();

    // Reinhard tone mapping
    color = color / (color + vec3(1.0));

    // Gamma correction
    color = pow(color, vec3(1.0 / 2.2));

    FragColor = vec4(color, 1.0);
}
