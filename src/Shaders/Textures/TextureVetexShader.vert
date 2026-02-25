#version 330 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec2 aTextureCoordinate;

out vec2 TextureCoordinate;

uniform float uAspect;
uniform vec3 uOffset
uniform float uScale;

void main() {
    gl_Position = vec4((aPos.x / uAspect) * uScale + uOffset, aPos.yz * uScale + uOffset.yz, 1);
    
    TextureCoordinate = aTextureCoordinate;
}
