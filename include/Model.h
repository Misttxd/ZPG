#pragma once

#include <glad/gl.h>

#include <glm/mat4x4.hpp>
#include <vector>


class Model
{
public:
	Model();
	~Model();
	Model(const Model&) = delete;
	Model& operator=(const Model&) = delete;

	void create(const float* vertices, int dataSize, int floatsPerVertex = 6);

	void setInstanceMatrices(const std::vector<glm::mat4>& matrices);

	void draw();
	void drawInstanced(int instanceCount);


private:
	GLuint VBO;
	GLuint instanceVBO;
	GLuint VAO;
	int vertexCount;

};
