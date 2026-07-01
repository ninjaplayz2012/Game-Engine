#version 330 core
in vec2 TextureCoordinate;
in vec3 NormalVector;
in vec3 CurrentPosition;

uniform sampler2D SpecularMap;
uniform sampler2D Tex0;
uniform vec4 LightColor;
uniform vec3 LightPosition;
uniform vec3 CameraPosition;
uniform float Ambient;

uniform float A;
uniform float B;

out vec4 FragColor;

vec4 PointLight() {
    vec3 LightVector = LightPosition - CurrentPosition;
    float Distance = length(LightVector);
    float Intensity = 1 / (A * pow(Distance, 2) - B * Distance + 1.0);
    
    // diffuse lighting
    vec3 Normal = normalize(NormalVector);
    vec3 LightDirection = normalize(LightVector);
    float Diffuse = max(dot(Normal, LightDirection), 0.0);
    
    // specular lighting
    float SpecularLight = 0.50;
    vec3  ViewDirection = normalize(CameraPosition - CurrentPosition);
    vec3  ReflectionDirection = reflect(-LightDirection, Normal);
    float SpecularAmount = pow(max(dot(ViewDirection, ReflectionDirection), 0.0), 16);
    float Specular = SpecularAmount * SpecularLight;
    
    return (texture(Tex0, TextureCoordinate) * (Diffuse + Ambient) + texture(SpecularMap, TextureCoordinate).r * Specular * Intensity) * LightColor;
}

uniform vec3 Direction;
vec4 DirectionalLight() {
    vec3 Normal = normalize(NormalVector);
    vec3 LightDirection = normalize(-Direction);
    float Diffuse = max(dot(Normal, LightDirection), 0.0);
    
    // specular lighting
    float SpecularLight = 0.50;
    vec3  ViewDirection = normalize(CameraPosition - CurrentPosition);
    vec3  ReflectionDirection = reflect(-LightDirection, Normal);
    float SpecularAmount = pow(max(dot(ViewDirection, ReflectionDirection), 0.0), 16);
    float Specular = SpecularAmount * SpecularLight;
    
    return (texture(Tex0, TextureCoordinate) * (Diffuse + Ambient) + texture(SpecularMap, TextureCoordinate).r * Specular) * LightColor;
}

uniform float OuterCone;
uniform float InnerCone;
vec4 SpotLight() {
    // diffuse lighting
    vec3 LightVector = LightPosition - CurrentPosition;
    vec3 Normal = normalize(NormalVector);
    vec3 LightDirection = normalize(LightVector);
    float Diffuse = max(dot(Normal, LightDirection), 0.0);
    
    // specular lighting
    float SpecularLight = 0.50;
    vec3  ViewDirection = normalize(CameraPosition - CurrentPosition);
    vec3  ReflectionDirection = reflect(-LightDirection, Normal);
    float SpecularAmount = pow(max(dot(ViewDirection, ReflectionDirection), 0.0), 16);
    float Specular = SpecularAmount * SpecularLight;
    
    float angle = dot(vec3(0.0, -1.0, 0.0), -LightDirection);
    float Intensity = clamp((angle - OuterCone) / (InnerCone - OuterCone), 0.0, 1.0);
    
    return (texture(Tex0, TextureCoordinate) * (Diffuse + Ambient) + texture(SpecularMap, TextureCoordinate).r * Specular * Intensity) * LightColor;
}

uniform int LightingFunction;
void main() {
    if (LightingFunction == 1) {
        FragColor = PointLight();
    } else if (LightingFunction == 2) {
        FragColor = DirectionalLight();
    } else if (LightingFunction == 3) {
        FragColor = SpotLight();
    }
}
