#pragma once

#include "Scene.h"
#include "DrawableObjectFactory.h"

class PhongSpecularScene : public Scene
{
public:
    PhongSpecularScene() : Scene("Phong - specular")
    {
        createCamera();
        ShaderProgram& program = addShaderProgram("shaders/lighting.vert", "shaders/phong.frag");
        addLight(Light::directional(glm::vec3(-1.0f, -1.0f, -1.0f), glm::vec3(1.0f)));

        const glm::vec3 positions[] = {
            glm::vec3(-0.8f, 0.6f, -1.0f), glm::vec3(0.8f, 0.6f, -1.0f),
            glm::vec3(-0.8f, -0.6f, -1.0f), glm::vec3(0.8f, -0.6f, -1.0f)
        };
        const float shininessValues[] = { 1.0f, 8.0f, 32.0f, 128.0f };

        for (int i = 0; i < 4; i++)
        {
            DrawableObject& ball = addObject(DrawableObjectFactory::create(ObjectType::Sphere, program));
            ball.material.color = glm::vec3(0.0f);
            ball.material.ambient = glm::vec3(0.0f);
            ball.material.specularStrength = 1.0f;
            ball.material.shininess = shininessValues[i];
            ball.transformation.translate(positions[i].x, positions[i].y, positions[i].z);
            ball.transformation.scale(0.35f);
        }
    }
};
