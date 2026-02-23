#version 330 core

layout (location = 0) in vec3 aPos;
// layout (location = 1) in vec4 aColor;
// layout (location = 2) in vec2 aTextureCoordinate;

// out vec4 Color;
// out vec2 TextureCoordinate;

// uniform float Scale;
// uniform vec3 Tween;
uniform float uAspect;

void main() {
    gl_Position = vec4(aPos.x / uAspect, aPos.yz, 1);
    // if (Scale != 0.0) {
    //     gl_Position = vec4((aPos + Tween.xyz) * Scale, 1.0);
    // } else {
    //     gl_Position = vec4(aPos + Tween.xyz, 1.0);
    // }
    
    // Color = aColor;
    // TextureCoordinate = aTextureCoordinate;
}
