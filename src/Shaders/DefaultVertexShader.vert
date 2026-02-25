#version 330 core

layout (location = 0) in vec3 aPos;

uniform float uScale;
uniform float uAspect;
uniform vec3 uOffset;


void main() {
    vec3 scaledPos = vec3((aPos.x / uAspect) * uScale, aPos.yz * uScale) + uOffset;
    gl_Position = vec4(scaledPos, 1.0);
}
