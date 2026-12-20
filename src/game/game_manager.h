#pragma once

#include "../engine/framework.h"
#include "world/world.h"
#include "player.h"

class GameManager {
public:
	void initialize();
	void run();

	GameManager() {}
private:
	bool initialized = false;

	bool showWireframe = false;
	World world;

	Player player;

	// shaders
	ShaderProgram voxelProgram;
	ShaderProgram highlightProgram;
	ShaderProgram postprocProgram;

	// highlight
	glm::vec3 highlightPos;
	bool drawHighlight;

	CubeMesh highlightMesh;

	// camera
	glm::mat4 cameraProjection;

	// post processing render plane
	ScreenMesh screenMesh;

	void update(float deltatime);
	void draw();

	void setDrawOptions();
	void loadShaders();
	void loadTextures();

	// offscreen frame buffer setup
	GLuint frameBufferObject;
	GLuint depthBuffer;

	GLuint albedoTexture;
	GLuint normalTexture;
	GLuint positionTexture;

	int framebufferWidth;
	int framebufferHeight;

	void createFramebuffer();
	void resizeFramebuffer();
};