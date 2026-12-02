#include "DrawableObject.h"
#include "Model.h"
#include "Texture.h"

#include <glm/gtc/matrix_transform.hpp>
#include <stdexcept>

DrawableObject::DrawableObject(const std::shared_ptr<Model>& model, ShaderProgram& shaderProgram):  model(model), shaderProgram(shaderProgram), id(0)
{
	if (!model)
	{
		throw std::invalid_argument("DrawableObject must have a model.");
	}
}

void DrawableObject::draw(double time)
{
	if (instanceCount == 0)
	{
		shaderProgram.setUniform("modelMatrix", getModelMatrix(time));
	}
	shaderProgram.setMaterial(material);

	bool restoreDepthTest = alwaysOnTop && glIsEnabled(GL_DEPTH_TEST);

	if (alwaysOnTop)
	{
		glDisable(GL_DEPTH_TEST);
	}

	if (textureObject != nullptr)
	{
		textureObject->bind(textureUnit);
		shaderProgram.setUniformInt("textureUnitID", textureUnit);
	}

	if (instanceCount > 0)
	{
		model->drawInstanced(instanceCount);
	}
	else
	{
		model->draw();
	}

	if (restoreDepthTest)
	{
		glEnable(GL_DEPTH_TEST);
	}
}

glm::mat4 DrawableObject::getModelMatrix(double time) const
{
	return transformation.getMatrix(time);
}

void DrawableObject::drawOutline(ShaderProgram& program, double time)
{

	glm::mat4x4 outlineMatrix = (glm::scale(getModelMatrix(time), glm::vec3(1.06f)));

	outlineMatrix[3].y -= 0.06f;

	program.setUniform("modelMatrix", outlineMatrix);


	program.setUniform("objectColor", 1.0f, 0.72f, 0.05f); //orange
	model->draw();
}

void DrawableObject::setTexture(const Texture& newTexture, int unit)
{
	textureObject = &newTexture;
	textureUnit = unit;
}

int DrawableObject::getId()
{

	return this->id;
}

void DrawableObject::setId(int newId)
{
	this->id = newId;
}

void DrawableObject::setInstanceMatrices(const std::vector<glm::mat4>& matrices)
{
	model->setInstanceMatrices(matrices);
	instanceCount = static_cast<int>(matrices.size());
}




