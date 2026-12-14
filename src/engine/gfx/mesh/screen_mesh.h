#pragma once

#include <glad/gl.h>

class ScreenMesh {
public:
	ScreenMesh() {};

	void create();
	void draw();

	GLuint getVAO() const;
private:
	GLuint VAO;
};