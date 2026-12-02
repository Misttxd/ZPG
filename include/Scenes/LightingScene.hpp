#pragma once

#include "../Scene.h"
#include "DrawableObjectFactory.h"


class LightingScene : public Scene
{
public:
	LightingScene() : Scene("Lighting")
	{
		createCamera();
		ShaderProgram& ambientProgram = addShaderProgram("shaders/lighting.vert", "shaders/ambient.frag");
		ShaderProgram& lambertProgram = addShaderProgram("shaders/lighting.vert", "shaders/lambert.frag");
		ShaderProgram& phongProgram = addShaderProgram("shaders/lighting.vert", "shaders/phong.frag");
		ShaderProgram& blinnProgram = addShaderProgram("shaders/lighting.vert", "shaders/blinnPhong.frag");

		DrawableObject& ball1 = addObject(DrawableObjectFactory::create(ObjectType::Sphere, ambientProgram));
		DrawableObject& ball2 = addObject(DrawableObjectFactory::create(ObjectType::Sphere, lambertProgram));
		DrawableObject& ball3 = addObject(DrawableObjectFactory::create(ObjectType::Sphere, phongProgram));
		DrawableObject& ball4 = addObject(DrawableObjectFactory::create(ObjectType::Sphere, blinnProgram));
	
        addLight(Light::point(glm::vec3(0.0f), glm::vec3(1.0f), glm::vec3(1.0f, 0.0f, 0.0f)));

        ball1.material.setColor(glm::vec3(0.385f, 0.647f, 0.812f));
        ball2.material = ball1.material;
        ball3.material = ball1.material;
        ball4.material = ball1.material;

		ball1.transformation.translate(-0.9f, 0.0f, 0.0f);
		ball1.transformation.scale(0.4f);

		ball2.transformation.translate(0.9f, 0.0f, 0.0f);
		ball2.transformation.scale(0.4f);

		ball3.transformation.translate(0.0f, 0.9f, 0.0f);

		ball3.transformation.scale(0.4f);

		ball4.transformation.translate(0.0f, -0.9f, 0.0f);
		ball4.transformation.scale(0.4f);

	}

};

