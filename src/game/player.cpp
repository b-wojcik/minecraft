#include "player.h"

#include "../engine/core/window.h"

void Player::initialize() {
	if (initialized) {
		return;
	}
	initialized = true;

	position = glm::vec3(0.0f);
	velocity = glm::vec3(0.0f);
	gravityVelocity = glm::vec3(0.0f);

	// initialize the camera with 90.0f fov
	camera.createPerspective(
		90.0f, 
		0.0078125f, 
		(float)Window::get().width() / Window::get().height()
	);
	Window::get().hideCursor();
}

void Player::update(float deltaTime) {
	updateDirection(deltaTime);

	// movement
	if (Input::get().isKeyDown(KeyCode::W)) {
		velocity += camera.direction * flyAccel * deltaTime;
	}
	if (Input::get().isKeyDown(KeyCode::S)) {
		velocity -= camera.direction * flyAccel * deltaTime;
	}
	if (Input::get().isKeyDown(KeyCode::A)) {
		velocity -= camera.right * flyAccel * deltaTime;
	}
	if (Input::get().isKeyDown(KeyCode::D)) {
		velocity += camera.right * flyAccel * deltaTime;
	}

	// extra movement 
	if (Input::get().isKeyDown(KeyCode::LeftShift)) {
		velocity.y -= flyAccel * deltaTime;
	}
	if (Input::get().isKeyDown(KeyCode::Space)) {
		velocity.y += flyAccel * deltaTime;
	}

	float velocityLen = glm::length(velocity);
	applyDrag(deltaTime, velocityLen);
	limitVelocity(velocityLen);

	// gravity
	if (Input::get().didKeyClick(KeyCode::G)) {
		// makes the transition seem more smooth
		velocity.y = isGravity ? 0.0f : velocity.y;
		
		gravityVelocity.y = 0.0f;
		isGravity = !isGravity;
	}
	if (isGravity) {
		gravityVelocity.y -= gravityAccel * deltaTime;
	}

	position += (velocity + gravityVelocity) * deltaTime;

	camera.position = position + cameraOffset;
	camera.updateView();
}

void Player::applyDrag(float deltaTime, float velocityLen) {
	if (velocityLen == 0.0f) return;
	
	//glm::vec3 dv = -(velocity / velocityLen) * airDrag * deltaTime;
	velocity *= (1.0f - airDrag * deltaTime);
}

void Player::limitVelocity(float velocityLen) {
	if (velocityLen == 0.0f) return;

	if (velocityLen > maxVelocity) {
		velocity = (velocity / velocityLen) * maxVelocity;
	}
}

void Player::updateDirection(float deltaTime) {
	float xpos = Input::get().cursorX();
	float ypos = Input::get().cursorY();

	if (firstMouse) {
		lastX = xpos;
		lastY = ypos;
		firstMouse = false;
	}

	// calculate how much the mouse moved
	float xOffset = (xpos - lastX) * sensitivity;
	float yOffset = (ypos - lastY) * sensitivity;

	lastX = xpos;
	lastY = ypos;

	// update euler angles
	yaw += xOffset;
	pitch += yOffset;

	// pitch restricted to [-89.99 , 89.99]
	if (pitch > 89.99f) {
		pitch = 89.99;
	}
	else if (pitch < -89.99f) {
		pitch = -89.99f;
	}

	// yaw and pitch in radians
	float r_yaw = glm::radians(yaw);
	float r_pitch = glm::radians(pitch);

	// update camera direction
	camera.direction.x = cos(r_yaw) * cos(r_pitch);
	camera.direction.y = sin(r_pitch);
	camera.direction.z = sin(r_yaw) * cos(r_pitch);
	camera.direction = glm::normalize(camera.direction);

	// update camera world vectors
	camera.right = glm::normalize(
		glm::cross(glm::vec3(0.0f, 1.0f, 0.0f), -camera.direction)
	);

	camera.up = glm::normalize(
		glm::cross(-camera.direction, camera.right)
	);
}

const Camera& Player::getCamera() const {
	return camera;
}