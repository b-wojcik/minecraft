#version 440 core

out vec4 FragColor;

in vec2 uv;

uniform sampler2D uAlbedo;
uniform sampler2D uNormal;
uniform sampler2D uPosition;

void applyDirLight(vec3 normal, inout vec4 color) {
	// dot(normal, normal) = 0 when normal = 0
    float intensity = 1.0 - dot(normal, normal);

	intensity += normal.x * 0.6;
    intensity += abs(normal.y * 0.75) + normal.y * 0.25;
    intensity += normal.z * 0.8;

    color.rgb *= abs(intensity);
}

void applyGammaCorrection(inout vec4 color) {
	// (1 / 2.2)
	const float gammaCorrection = 0.454545;

	color.rgb = pow(color.rgb, vec3(gammaCorrection));
}

void main() {
	vec4 color = texture(uAlbedo, uv);
	vec3 normal = texture(uNormal, uv).xyz;

	vec3 position = texture(uPosition, uv).xyz;

	applyDirLight(normal, color);
	applyGammaCorrection(color);

	FragColor = color;
}