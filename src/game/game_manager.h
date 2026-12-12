#pragma once

#include "../engine/framework.h"
#include "world/world.h"

class GameManager {
public:
	GameManager() {}

	void initialize();
	void run();
private:
	bool initialized = false;

	bool showWireframe = false;
	World world;

	// shaders
	ShaderProgram voxelProgram;
	ShaderProgram highlightProgram;
	ShaderProgram postprocProgram;

	// highlight
	glm::vec3 highlightPos;
	bool drawHighlight;

	CubeMesh highlightMesh;

	// camera
	FPCamera camera;
	glm::mat4 cameraProjection;

	// post processing render plane
	PlaneMesh screenMesh;

	void update(float deltatime);
	void draw();

	void setDrawOptions();
	void loadShaders();
	void loadTextures();

	GLuint frameBufferObject;
	GLuint renderBufferObject;

	GLuint albedoTexture;
	GLuint normalTexture;
	GLuint positionTexture;

	void createFramebuffer();
};