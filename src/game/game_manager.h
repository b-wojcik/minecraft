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

	World world;

	// shaders
	ShaderProgram voxelProgram;
	ShaderProgram highlightProgram;

	// highlight
	glm::vec3 highlightPos;
	bool drawHighlight;

	CubeMesh highlightMesh;

	// camera
	glm::mat4 cameraProjection;
	glm::mat4 cameraProjView;
	FPCamera camera;

	void update(float deltatime);
	void draw();

	void setDrawOptions();
	void loadShaders();
	void loadTextures();
};