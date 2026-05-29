#version 330 core
in vec3 NormalVector;
in vec3 CurrentPosition;

uniform vec4 LightColor;
uniform vec3 LightPosition;
uniform vec3 CameraPosition;
uniform float Ambient;

out vec4 FragColor;

void main() {
    // diffuse lighting
    vec3 Normal = normalize(NormalVector);
    vec3 LightDirection = normalize(LightPosition - CurrentPosition);
    float Diffuse = max(dot(Normal, LightDirection), 0.0);
    
    // specular lighting
    float SpecularLight = 0.50;
    vec3  ViewDirection = normalize(CameraPosition - CurrentPosition);
    vec3  ReflectionDirection = reflect(-LightDirection, Normal);
    float SpecularAmount = pow(max(dot(ViewDirection, ReflectionDirection), 0.0), 8);
    float Specular = SpecularAmount * SpecularLight;
    
    FragColor = Color * LightColor * (Diffuse + Ambient + Specular);
}