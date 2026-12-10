#version 330 core
layout (location = 0) in vec3 aPos; // The input is a 3d position vector.

out vec4 vertexColor;

uniform float scale;

void main() {
    gl_Position = vec4((1 / scale) * aPos, 1.0);
    vertexColor = vec4(0.5, 0.3, 0.3, 1.0);
}
