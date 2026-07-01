#version 330 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec2 aTextureCoordinate;
layout (location = 2) in vec3 aNormalVector;

out vec2 TextureCoordinate;
out vec3 NormalVector;
out vec3 CurrentPosition;

uniform mat4 CameraMatrix;
uniform mat4 ModelMatrix;

uniform float Scale;
uniform vec3 Offset;
uniform float Aspect;

void main() {
    if (Scale != 0.0) {
        vec3 scaledPos = vec3((aPos.x / Aspect) * Scale, aPos.yz * Scale) + Offset;
        gl_Position = CameraMatrix * vec4(scaledPos, 1.0);
    } else {
        vec3 scaledPos = vec3((aPos.x / Aspect), aPos.yz) + Offset;
        gl_Position = CameraMatrix * vec4(scaledPos, 1.0);
    }
    
    CurrentPosition = vec3(ModelMatrix * vec4(aPos, 1.0));
    NormalVector = aNormalVector;
    TextureCoordinate = aTextureCoordinate;
}
