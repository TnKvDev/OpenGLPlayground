#version 330 
const float PI = 3.14159265359;

in vec3 Normal;
in vec3 FragPos;
in vec2 TexCoord;

out vec4 FragColor;
  
uniform vec3 albedo;
uniform vec3 baseReflactance;
uniform vec3 emissivity;
uniform float metallic;
uniform float roughness;

uniform vec3 lightColor;
uniform vec3 lightPos;
uniform vec3 camPos;

uniform sampler2D ourTexture;

// GGX/Trowbridge-Reitz Normal Distibution Function
float D(float alpha, vec3 N, vec3 H) {
  float numerator = pow(alpha, 2.0);

  float NdotH = max(dot(N, H), 0.0);
  float denominator = PI * pow(pow(NdotH, 2.0) * (pow(alpha, 2.0) - 1.0) + 1.0, 2.0);
  denominator = max(denominator, 0.000001);

  return numerator / denominator;
}

// Schlick-Beckmann Geometry Shadowing Function
float G1(float alpha, vec3 N, vec3 X) {
  //float numerator = max(dot(N,X), 0.0);

  //float k = alpha / 2.0;
  //float denominator = max(dot(N, X), 0.0) * (1.0 - k) + k;
  //denominator = max(denominator, 0.000001);

  //return numerator / denominator;


  float NdotX = max(dot(N, X), 0.0);
  float r = (alpha + 1.0);           // alpha here is roughness, not roughness²
  float k = (r * r) / 8.0;          // Epic Games' direct lighting k
  return NdotX / (NdotX * (1.0 - k) + k);
}

// Will Smith Model
float G(float alpha, vec3 N, vec3 V, vec3 L) {
  return G1(alpha, N, V) * G1(alpha, N, L);
}

// Fresnel-Schlick Function
vec3 F(vec3 F0, vec3 V, vec3 H) {
  return F0 + (vec3(1.0) - F0) * pow(1 - max(dot(V, H), 0.0), 5.0);
}


vec3 PBR()
{

    vec3 N = normalize(Normal);
    vec3 V = normalize(camPos - FragPos);
    vec3 L = normalize(lightPos - FragPos);
    vec3 H = normalize(V + L);
    vec3 F0 = mix(baseReflactance, albedo, metallic);
    
    float alpha = roughness * roughness;

    vec3 Ks = F(F0, V, H);
    vec3 Kd = vec3(1.0) - Ks;
    Kd *= 1.0 - metallic;

    vec3 lambert = albedo / PI;

    vec3 cookTorranceNumerator = D(alpha, N, H) * G(roughness, N, V, L) * F(F0, V, H);
    float cookTorranceDenominator = 4.0 * max(dot(V,N), 0.0) * max(dot(L,N), 0.0);
    cookTorranceDenominator = max(cookTorranceDenominator, 0.000001);
    vec3 cookTorrance = cookTorranceNumerator / cookTorranceDenominator;

    vec3 BRDF = Kd * lambert + cookTorrance;
    vec3 ambient = vec3(0.0) * albedo;
    vec3 outgoingLight = ambient + emissivity + BRDF * lightColor * max(dot(L,N), 0.0);

    return outgoingLight;
    
}

void main() {

  vec3 color = PBR();

  color = color / (color + vec3(1.0));
  
  color = pow(color, vec3(1.0/2.2)); 

  FragColor = vec4(color, 1.0);
}
