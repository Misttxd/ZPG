#pragma once

#include "ShaderProgram.h"
#include "Transformation.h"
#include "Material.h"
#include <memory>
#include <vector>



class Model;
class Texture;

enum class ObjectType;

class DrawableObject
{
public:
	Transformation transformation;
	Material material;
	ObjectType type{};


	DrawableObject(const std::shared_ptr<Model>& model, ShaderProgram& shaderProgram);



	void draw(double time = 0.0);
	void drawOutline(ShaderProgram& program, double time);

	void setInstanceMatrices(const std::vector<glm::mat4>& matrices);

	void setTexture(const Texture& newTexture, int unit = 0);

	int getId();
	void setId(int newId);

	bool alwaysOnTop = false;

	
private:
	int id;

	int instanceCount = 0;
	GLuint instanceVBO = 0;

	const Texture* textureObject = nullptr;
	int textureUnit = 0;

	glm::mat4 getModelMatrix(double time) const;
	std::shared_ptr<Model> model;
	ShaderProgram& shaderProgram;


};
