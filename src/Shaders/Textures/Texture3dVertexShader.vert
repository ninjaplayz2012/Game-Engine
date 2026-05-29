#version 330 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec2 aTextureCoordinate;

out vec2 TextureCoordinate;

uniform mat4 CameraMatrix;
uniform mat4 ModelMatrix;

uniform float Scale;
uniform float Aspect;
uniform vec3 Offset;

void main() {
    if (Scale != 0.0) {
        vec3 scaledPos = vec3((aPos.x / Aspect) * Scale, aPos.yz * Scale) + Offset;
        gl_Position = vec4(scaledPos, 1.0);
    } else {
        vec3 scaledPos = vec3((aPos.x / Aspect), aPos.yz) + Offset;
        gl_Position = vec4(scaledPos, 1.0);
    }
    
    TextureCoordinate = aTextureCoordinate;
}
