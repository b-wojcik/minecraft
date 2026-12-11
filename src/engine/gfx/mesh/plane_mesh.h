#pragma once

#include <glad/gl.h>

class PlaneMesh {
public:
	PlaneMesh() {};

	void create(float scale);
	void draw();

	GLuint getVAO() const;
private:
	GLuint VAO;
};