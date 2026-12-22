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

	// movement
	const float flyAccel = 30.24f;
	const float airDrag = 2.016f;
	const float maxVelocity = 21.6f;

	glm::vec3 velocity;

	// gravity
	const float gravityAccel = 19.62f;
	bool isGravity = false;

	glm::vec3 gravityVelocity;

	// camera
	const glm::vec3 cameraOffset = glm::vec3(0.0f, 1.62f, 0.0f);
	Camera camera;

	const float sensitivity = 0.08f;

	// euler angles
	float yaw = -90.0f;
	float pitch = 0.0f;

	// cursor
	float lastX = 0.0f;
	float lastY = 0.0f;
	bool firstMouse = true;

	void applyDrag(float deltaTime, float velocityLen);
	void limitVelocity(float velocityLen);
	void updateDirection(float deltaTime);
};