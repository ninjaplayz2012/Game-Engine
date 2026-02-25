#version 330 core
uniform vec4 uConstantColor;

out vec4 FragColor;

void main() {
    FragColor = uConstantColor;
}