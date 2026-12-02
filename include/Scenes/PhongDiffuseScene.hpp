#pragma once

#include "Scene.h"
#include "DrawableObjectFactory.h"

class PhongDiffuseScene : public Scene
{
public:
    PhongDiffuseScene() : Scene("Phong - diffuse")
    {
        createCamera();
        ShaderProgram& program = addShaderProgram("shaders/lighting.vert", "shaders/phong.frag");
        addLight(Light::directional(glm::vec3(-1.0f, -1.0f, -1.0f), glm::vec3(1.0f)));

        const glm::vec3 positions[] = {
            glm::vec3(-0.8f, 0.6f, -1.0f), glm::vec3(0.8f, 0.6f, -1.0f),
            glm::vec3(-0.8f, -0.6f, -1.0f), glm::vec3(0.8f, -0.6f, -1.0f)
        };
        const float diffuseStrengths[] = { 0.2f, 0.45f, 0.7f, 1.0f };

        for (int i = 0; i < 4; i++)
        {
            DrawableObject& ball = addObject(DrawableObjectFactory::create(ObjectType::Sphere, program));
            ball.material.color = glm::vec3(0.385f, 0.647f, 0.812f) * diffuseStrengths[i];
            ball.material.ambient = glm::vec3(0.0f);
            ball.material.specularStrength = 0.0f;
            ball.transformation.translate(positions[i].x, positions[i].y, positions[i].z);
            ball.transformation.scale(0.35f);
        }
    }
};
