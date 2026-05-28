#version 330 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec4 aColor;
layout (location = 2) in vec2 aTextureCoordinate;

out vec4 Color;
out vec2 TextureCoordinate;

uniform mat4 CameraMatrix;
uniform mat4 ModelMatrix;

uniform float Scale;
uniform vec3 Tween;

void main() {
    if (Scale != 0.0) {
        gl_Position = CameraMatrix * vec4(aPos * Scale + Tween, 1.0);
    } else {
        gl_Position = CameraMatrix * vec4(aPos + Tween, 1.0);
    }
    
    Color = aColor;
    TextureCoordinate = aTextureCoordinate;
}
