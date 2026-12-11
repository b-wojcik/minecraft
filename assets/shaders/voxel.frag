#version 440 core

layout (location = 0) out vec4 albedoValue;
layout (location = 1) out vec4 normalValue;

flat in float layer;
flat in vec3 normal;
in vec2 uv;

uniform sampler2DArray uTexture;

void main() {
    normalValue = vec4(normal, 1.0);
    albedoValue = texture(uTexture, vec3(uv, layer));
}