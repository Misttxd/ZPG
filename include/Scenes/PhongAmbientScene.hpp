#pragma once

#include "Scene.h"
#include "DrawableObjectFactory.h"

class PhongAmbientScene : public Scene
{
public:
    PhongAmbientScene() : Scene("Phong - ambient")
    {
        createCamera();
        ShaderProgram& program = addShaderProgram("shaders/lighting.vert", "shaders/phong.frag");

        const glm::vec3 positions[] = {
            glm::vec3(-0.8f, 0.6f, -1.0f), glm::vec3(0.8f, 0.6f, -1.0f),
            glm::vec3(-0.8f, -0.6f, -1.0f), glm::vec3(0.8f, -0.6f, -1.0f)
        };
        const float ambientStrengths[] = { 0.1f, 0.3f, 0.6f, 1.0f };

        for (int i = 0; i < 4; i++)
        {
            DrawableObject& ball = addObject(DrawableObjectFactory::create(ObjectType::Sphere, program));
            ball.material.ambient = glm::vec3(0.385f, 0.647f, 0.812f) * ambientStrengths[i];
            ball.material.specularStrength = 0.0f;
            ball.transformation.translate(positions[i].x, positions[i].y, positions[i].z);
            ball.transformation.scale(0.35f);
        }
    }
};
