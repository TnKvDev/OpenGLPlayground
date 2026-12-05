#version 330 

in vec3 Normal;
in vec3 FragPos;
in vec2 TexCoord;
out vec4 FragColor;
  
uniform vec3 objectColor;
uniform vec3 lightColor;
uniform vec3 lightPos;
uniform vec3 viewDir;

uniform sampler2D ourTexture;

float ambientStrenght = 0.4;
float reflection = 0.2;

void main()
{
    // Ambient
    vec3 I_a = ambientStrenght * lightColor;
     
    // diffuse
    vec3 norm = normalize(Normal);
    vec3 lightDir = normalize(lightPos - FragPos);
    vec3 I_d = max(dot(norm, lightDir) * lightColor, 0.0);

    // Specular
    float spec = pow(max(dot(viewDir, reflect(-lightDir, norm)), 0.0), 2);
    vec3 specular = reflection * spec * lightColor;  

    // vec3 result = (I_a + I_d) * objectColor;
    vec3 result = (I_a + I_d);
    // FragColor = vec4(result, 1.0);
    FragColor = texture(ourTexture, TexCoord) * vec4(result, 1.0);
}
