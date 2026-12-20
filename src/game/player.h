#pragma once

#include "../engine/gfx/camera.h"

class Player {
public:
	glm::vec3 position;

	void initialize();
	void update(float deltaTime);

	const Camera& getCamera() const;

	Player() {}

	// delete copy and move constructors
	Player(const Player&) = delete;
	Player(Player&&) = delete;
private:
	bool initialized = false;

	// camera
	const glm::vec3 cameraOffset = glm::vec3(0.0f, 1.62f, 0.0f);
	Camera camera;

	// movement
	const float sensitivity = 0.08f;
	const float flySpeed = 24.0f;

	// euler angles
	float yaw = -90.0f;
	float pitch = 0.0f;

	// cursor
	float lastX = 0.0f;
	float lastY = 0.0f;
	bool firstMouse = true;

	void updateDirection(float deltaTime);
};