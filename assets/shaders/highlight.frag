#version 440 core

layout (location = 0) out vec4 albedoValue;
layout (location = 1) out vec4 normalValue;
layout (location = 2) out vec4 positionValue;

in vec3 position;

uniform float uTime;

void main() {
    vec3 pos = position + vec3(0.5);

    // (1 / 16) * 0.5
    float frameMin = 0.03125;
    float frameMax = 1.0 - frameMin;

    // TODO: use a mathematical formula, not if statements
    if (
        pos.x > frameMin &&
        pos.x < frameMax
    ) {
        if (
            pos.y > frameMin && 
            pos.y < frameMax 
            ||
            pos.z > frameMin && 
            pos.z < frameMax 
        ) discard;
    }

    if (
        pos.y > frameMin &&
        pos.y < frameMax &&
        pos.z > frameMin && 
        pos.z < frameMax 
    ) discard;

    float wave = sin(uTime * 2.0) * 0.5 + 0.5;

    float timeStep = smoothstep(0.0, 1.0, wave);

    vec3 color = mix(
        vec3(0.066, 0.126, 0.228),
        vec3(0.132, 0.216, 0.318),
        timeStep
    );

    albedoValue = vec4(color, 1.0);
    normalValue = vec4(0.0, 0.0, 0.0, 1.0);
    positionValue = vec4(0.0, 0.0, 0.0, 1.0);
}