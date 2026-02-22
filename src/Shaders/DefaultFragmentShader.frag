#version 330 core
in vec4 Color;
in vec2 TextureCoordinate;

// uniform sampler2D Tex0;
// uniform bool HasTexture;
// uniform bool HasConstantColor;
// uniform vec4 ConstantColor;

out vec4 FragColor;

void main() {
    FragColor = vec4(1.0, 1.0, 1.0, 1.0);
}