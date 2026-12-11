#pragma once

#include <glad/gl.h>

class CubeMesh {
public:
	CubeMesh() {}

	void create();
	void draw();

	GLuint getVAO() const;
private:
	GLuint VAO;
};