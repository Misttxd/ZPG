#include "Model.h"

Model::Model() : VBO(0), instanceVBO(0), VAO(0), vertexCount(0)
{
}
Model::~Model()
{
	glDeleteVertexArrays(1, &VAO);
	glDeleteBuffers(1, &VBO);
	glDeleteBuffers(1, &instanceVBO);
}





void Model::create(const float* vertices, int dataSize, int floatsPerVertex)
{
	vertexCount = dataSize / (floatsPerVertex * sizeof(float));






	glGenBuffers(1, &VBO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, dataSize, vertices, GL_STATIC_DRAW);

	glGenVertexArrays(1, &VAO);
	glBindVertexArray(VAO);

	glEnableVertexAttribArray(0);

	glBindBuffer(GL_ARRAY_BUFFER, VBO);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, floatsPerVertex * sizeof(float), (GLvoid*)0); //default 6 * sizeof(float)

	if (floatsPerVertex >= 6)
	{
		glEnableVertexAttribArray(1);
		glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, floatsPerVertex * sizeof(float), (GLvoid*)(3 * sizeof(float))); //default 6 * sizeof(float)
	}

	if (floatsPerVertex == 9) //clock
	{
		glEnableVertexAttribArray(2);
		glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, floatsPerVertex * sizeof(float), (GLvoid*)(6 * sizeof(float)));
	}


	if (floatsPerVertex == 8)
	{
		glEnableVertexAttribArray(2);
		glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, floatsPerVertex * sizeof(float), (GLvoid*)(6 * sizeof(float)));
	}
}

void Model::draw()
{
	glBindVertexArray(VAO);
	glDrawArrays(GL_TRIANGLES, 0, vertexCount);
}

void Model::drawInstanced(int instanceCount)
{
	glBindVertexArray(VAO);
	glDrawArraysInstanced(GL_TRIANGLES, 0, vertexCount, instanceCount);
}

void Model::setInstanceMatrices(const std::vector<glm::mat4>& matrices)
{
	glBindVertexArray(VAO);

	if (instanceVBO == 0)
	{
		glGenBuffers(1, &instanceVBO);
	}

	glBindBuffer(GL_ARRAY_BUFFER, instanceVBO);
	glBufferData(GL_ARRAY_BUFFER, matrices.size() * sizeof(glm::mat4), matrices.data(), GL_STATIC_DRAW); //GL_STATIC_DRAW -> Matricies only made in initial generation

	for (int i = 0; i < 4; i++)
	{
		glEnableVertexAttribArray(3 + i);
		glVertexAttribPointer(3 + i, 4, GL_FLOAT, GL_FALSE, sizeof(glm::mat4), (void*)(i * sizeof(glm::vec4)) );
		glVertexAttribDivisor(3 + i, 1); //glVertexAttribDivisor -> Use same atribut value for all vrchol jedné instance, take next value for next instance
	}
}

