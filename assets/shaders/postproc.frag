#version 440 core

out vec4 FragColor;

in vec2 uv;

uniform sampler2D uAlbedo;
uniform sampler2D uNormal;

void applyDirLight(vec3 normal, inout vec4 color) {
    float intensity = normal.x * 0.6;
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

	// put normal in range [-1 , 1]
	vec3 normal = texture(uNormal, uv).rgb;
	normal -= vec3(0.5);
	normal *= 2.0;

	applyDirLight(normal, color);
	applyGammaCorrection(color);

	FragColor = color;
}