#version 440 core

layout (location = 0) out vec4 albedoValue;
layout (location = 1) out vec4 normalValue;
layout (location = 2) out vec4 positionValue;

flat in float layer;
flat in vec3 normal;

in vec3 position;
in vec2 uv;

uniform sampler2DArray uTexture;

void main() {
    albedoValue = texture(uTexture, vec3(uv, layer));
    normalValue = vec4(normal, 1.0);
    positionValue = vec4(position, 1.0);
}