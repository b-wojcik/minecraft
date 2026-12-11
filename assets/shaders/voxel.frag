#version 440 core

layout (location = 0) out vec4 albedoColor;
layout (location = 1) out vec4 normalColor;

out vec4 FragColor;

flat in float layer;
flat in vec3 normal;
in vec2 uv;

uniform sampler2DArray uTexture;

void main() {
    normalColor = vec4(normal, 1.0);
    albedoColor = texture(uTexture, vec3(uv, layer));
}