#version 330 core

in VS_OUTPUT {
    vec3 fragPos;
    vec3 normal;
    vec3 color;
} fs_in;

out vec4 FragColor;

// Lighting parameters
const vec3 lightPos = vec3(10.0, 10.0, 10.0);
const vec3 viewPos = vec3(0.0, 5.0, 10.0);
const vec3 lightColor = vec3(1.0, 1.0, 1.0);

void main() {
    vec3 norm = normalize(fs_in.normal);
    vec3 lightDir = normalize(lightPos - fs_in.fragPos);
    vec3 viewDir = normalize(viewPos - fs_in.fragPos);
    vec3 reflectDir = reflect(-lightDir, norm);
    
    // Ambient
    float ambientStrength = 0.2;
    vec3 ambient = ambientStrength * fs_in.color;
    
    // Diffuse
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = diff * fs_in.color;
    
    // Specular
    float specularStrength = 0.5;
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32.0);
    vec3 specular = specularStrength * spec * lightColor;
    
    vec3 result = (ambient + diffuse + specular);
    FragColor = vec4(result, 1.0);
}
