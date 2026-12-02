#pragma once

#include "../Scene.h"
#include "../SceneSignature.hpp"
#include "DrawableObjectFactory.h"
#include <cstdlib>
#include <cmath>
#include <ctime>
#include "camera.h"
#include <GLFW/glfw3.h>

#include "Texture.h"
#include <algorithm>

class ForestScene : public Scene
{
public:
    ForestScene(const char* name = "Forest") : Scene(name)
    {
        createCamera();


        // Shader programy
        ShaderProgram& skyProgram = addShaderProgram("shaders/skybox.vert", "shaders/skybox.frag");
        ShaderProgram& treeProgram = addShaderProgram("shaders/lightingINSTANCED.vert", "shaders/phong.frag");
        ShaderProgram& groundProgram = addShaderProgram("shaders/lighting.vert", "shaders/phong.frag");
        ShaderProgram& bushProgram = addShaderProgram("shaders/lightingINSTANCED.vert", "shaders/phong.frag");
        ShaderProgram& fireflyProgram = addShaderProgram("shaders/lighting.vert", "shaders/ambient.frag");
        shrekProgram = &addShaderProgram("shaders/lighting.vert", "shaders/phong.frag");
        ShaderProgram& moonProgram = addShaderProgram("shaders/lighting.vert", "shaders/phong.frag");
        clockProgram = &addShaderProgram("shaders/clock.vert", "shaders/ambient.frag");
        clockProgram->setUniformInt("useVertexColor", 1);

        treeProgram.setUniformInt("isTree", 1);
        groundProgram.setUniformInt("useTexture", 1);
        groundProgram.setUniform("textureRepeat", 50.0f); //TODO L
        shrekProgram->setUniformInt("useTexture", 1);
        moonProgram.setUniformInt("useTexture", 1);


        // Materialy
        Material forestMaterial;
        forestMaterial.setAmbient(glm::vec3(0.002f));
        forestMaterial.setSpecularStrength(0.05f);


        // Skybox
        DrawableObject& skybox = addObject(DrawableObjectFactory::create(ObjectType::Skybox, skyProgram));
        glEnable(GL_TEXTURE_CUBE_MAP_SEAMLESS);
        skybox.setTexture(skyboxTexture);
        skybox.alwaysOnTop = true;
        skybox.setId(0);


        // Mesic
        moon.object = &addObject(DrawableObjectFactory::create(ObjectType::Majoras_Mask, moonProgram));
        moon.object->setTexture(moonTexture);
        moon.object->transformation.translate(0.0f, 20.0f, -30.0f);
        moon.object->transformation.scale(0.1f);
        moon.object->transformation.rotate(0.0f, 0.0f, 0.0f, 1.0f); // náklon hlavy do strany (roll)
        moon.object->transformation.rotate(25.0f, 1.0f, 0.0f, 0.0f);  // Sklonění obličeje dolů (pitch)
        moon.object->transformation.rotate(90.0f, 0.0f, 1.0f, 0.0f);  // Otočení obličeje dopředu (+Z)
        moon.object->transformation.rotate(90.0f, 0.0f, 0.0f, 1.0f);  // Narovnání modelu (oči nahoře, pusa dole)
        moon.object->material.setAmbient(glm::vec3(0.5f));
        

        // Zeme
        DrawableObject& ground = addObject(DrawableObjectFactory::create(ObjectType::TexturedGround, groundProgram));
        ground.material = forestMaterial;
        ground.setTexture(grassTexture);
        ground.transformation.translate(0.0f, -1.5f, -13.5f);
        ground.transformation.scale(50.0f);

        // Hodiny na dvou mistech 
        DrawableObject& clock1 = addObject(DrawableObjectFactory::create(ObjectType::Clock, *clockProgram));
        clock1.transformation.translate(-3.0f, 0.0f, -5.0f);
        clock1.transformation.rotate(180.0f, 0.0f, 1.0f, 0.0f);
        clock1.transformation.scale(-0.7f, 0.7f, 0.7f);

        DrawableObject& clock2 = addObject(DrawableObjectFactory::create(ObjectType::Clock, *clockProgram));
        clock2.transformation.translate(4.0f, 0.0f, -12.0f);
        clock2.transformation.rotate(150.0f, 0.0f, 1.0f, 0.0f);
        clock2.transformation.scale(-0.7f, 0.7f, 0.7f);

        // Stromy a trava
        const int bushesCount = 10000;
        const int treeCount = 1000;

        DrawableObject& tree = addObject(DrawableObjectFactory::create(ObjectType::Tree, treeProgram));
        tree.material = forestMaterial;

        std::vector<glm::mat4> treeMatrices;

        for (int i = 0; i < treeCount; i++)
        {
            Transformation treeTransformation;
            treeTransformation.translate(randomFloat(-45.0f, 45.0f), -1.5f, randomFloat(-58.0f, 31.0f));
            treeTransformation.rotate(randomFloat(0.0f, 360.0f), 0.0f, 1.0f, 0.0f);
            treeTransformation.scale(0.4f * randomFloat(0.6f, 1.2f));

            treeMatrices.push_back(treeTransformation.getMatrix());
        }

        tree.setInstanceMatrices(treeMatrices);

        DrawableObject& bush = addObject(DrawableObjectFactory::create(ObjectType::Bush, bushProgram));
        bush.material = forestMaterial;
        bush.material.setColor(glm::vec3(0.27f, 0.70f, 0.12f));

        std::vector<glm::mat4> bushMatrices;

        for (int i = 0; i < bushesCount; i++)
        {
            Transformation bushTransformation;
            bushTransformation.translate(randomFloat(-45.0f, 45.0f), -1.5f, randomFloat(-58.0f, 31.0f));
            bushTransformation.scale(1.0f * randomFloat(0.9f, 1.1f));

            bushMatrices.push_back(bushTransformation.getMatrix());
        }

        bush.setInstanceMatrices(bushMatrices);

        // Svetlusky
        for (int i = 0; i < FireFlyCount; i++)
        {
            Firefly& firefly = fireflies[i];
            firefly.center = glm::vec3(randomFloat(-8.0f, 8.0f), -0.2f, randomFloat(-23.5f, -3.5f));
            firefly.light = &addLight(Light::point(firefly.center, glm::vec3(1.0f, 0.85f, 0.3f), glm::vec3(1.0f, 0.3f, 0.4f)));

            firefly.object = &addObject(DrawableObjectFactory::create(ObjectType::Sphere, fireflyProgram));
            firefly.object->material.setColor(firefly.light->color);

            moveFirefly(i);
        }

        // Svetlo mesice a baterka
        moon.light = &addLight(Light::directional(glm::vec3(0.0f, -20.0f, 30.0f), glm::vec3(0.3f)));


        flashlight = &addLight(Light::spot(
            getCamera()->getPosition(),         // poloha
            glm::vec3(0.0f, 0.0f, 0.0f),        // smer
            glm::vec3(1.0f),                    // barva a intenzita
            glm::vec3(1.0f, 0.09f, 0.032f),     // konstantni, linearni a kvadraticky utlum
            0.90f, 0.95f                        // aplha beta
            ));


        addSignature(*this);
    }

    void update(double deltaTime, float clockTime) override
    {
        Scene::update(deltaTime, clockTime);
        //clock time
        std::time_t now = std::time(nullptr);
        std::tm localTime{};
#ifdef _WIN32
        if (localtime_s(&localTime, &now) == 0)
#else
        if (localtime_r(&now, &localTime) != nullptr)
#endif
        {
            float seconds = static_cast<float>((localTime.tm_hour % 12) * 3600 + localTime.tm_min * 60 + localTime.tm_sec);
            clockProgram->setUniform("time", seconds);
        }
        //clock time

        fireflyTime += static_cast<float>(deltaTime);
        for (int i = 0; i < FireFlyCount; i++)
        {
            moveFirefly(i);
        }

        flashlight->position = getCamera()->getPosition();
        flashlight->direction = getCamera()->getDirection();



        //Shrek jumpscare
        float dt = static_cast<float>(deltaTime);
        const glm::vec3& cameraPosition = getCamera()->getPosition();

        if (shrek == nullptr && !flashlightOn)
        {
            spawnTimer -= dt;

            if (spawnTimer <= 0.0f)
            {
                glm::vec3 forward = getCamera()->getDirection();
                forward.y = 0.0f;
                forward = glm::normalize(forward);

                shrekPosition = cameraPosition + forward * spawnDistance;
                shrekPosition.y = -1.5f; // Výška země v lese.

                shrek = &addObject(DrawableObjectFactory::create(ObjectType::Shrek, *shrekProgram));
                shrek->setTexture(shrekTexture);
                shrek->transformation.translate(shrekPosition.x, shrekPosition.y, shrekPosition.z);
                shrek->transformation.scale(0.83f);

                spawnTimer = randomFloat(1.0f, 5.0f);
            }
        }

        if (shrek != nullptr)
        {
            glm::vec3 toPlayer = cameraPosition - shrekPosition;
            toPlayer.y = 0.0f;

            float distance = std::sqrt(toPlayer.x * toPlayer.x + toPlayer.z * toPlayer.z); // pythagorova veta
            if (distance > 1.0f)
            {
                float step = std::min(shrekSpeed * dt, distance - 1.0f);
                shrekPosition += (toPlayer / distance) * step;
                /*shrek->transformation.setPosition(shrekPosition);*/

                float angle = std::atan2(toPlayer.x, toPlayer.z) * 180.0f / 3.14159265f;

                shrek->transformation.clear();
                shrek->transformation.translate(shrekPosition.x, shrekPosition.y, shrekPosition.z);
                shrek->transformation.rotate(angle, 0.0f, 1.0f, 0.0f);
                shrek->transformation.scale(0.83f);
            }
        }
    }

    void onKeyPressed(int key) override
    {
        if (key == GLFW_KEY_F)
        {
            flashlightOn = !flashlightOn;

            if (flashlightOn == true)
            {
                flashlight->color = glm::vec3(0.9f);

                // Shrek jumpscare
                if (shrek != nullptr)
                {
                    glm::vec3 shrekCenter = shrekPosition + glm::vec3(0.0f, 0.75f, 0.0f);
                    glm::vec3 toShrek = glm::normalize(shrekCenter - getCamera()->getPosition());
                    float aim = glm::dot(getCamera()->getDirection(), toShrek);

                    if (aim > flashlight->alpha)
                    {
                        removeObject(shrek);
                        shrek = nullptr;
                    }
                }
            }
            else if (flashlightOn == false)
            {
                flashlight->color = glm::vec3(0.0f);
                
            }
        }
    }

private:


    struct Firefly
    {
        glm::vec3 center;
        Light* light;
        DrawableObject* object;
    };

    struct Moon
    {
        Light* light;
        DrawableObject* object;
    };
    Moon moon = {};

    static constexpr int FireFlyCount = 5;
    Firefly fireflies[FireFlyCount] = {};

    Light* flashlight = nullptr;

    const char* skyPaths[6] = {
        "Textures/forestSkybox/right.jpg",
        "Textures/forestSkybox/left.jpg",
        "Textures/forestSkybox/top.jpg",
        "Textures/forestSkybox/bottom.jpg",
        "Textures/forestSkybox/front.jpg",
        "Textures/forestSkybox/back.jpg"
    };
    Texture skyboxTexture{ skyPaths };
    Texture grassTexture{ "Textures/grass.png" };
    Texture shrekTexture{ "Textures/shrek.png" };
    Texture moonTexture{ "Textures/moon_00_0.png" };
    ShaderProgram* shrekProgram = nullptr;
    ShaderProgram* clockProgram = nullptr;
    DrawableObject* shrek = nullptr;
    glm::vec3 shrekPosition{ 0.0f };

    float spawnTimer = randomFloat(1.0f, 5.0f);
    static constexpr float spawnDistance = 10.0f;
    static constexpr float shrekSpeed = 15.0f;
    

    float fireflyTime = 0.0f;
    bool flashlightOn = true;

    void moveFirefly(int i)
    {
        Firefly& firefly = fireflies[i];
        float t = fireflyTime * 0.7f + i * 3.14f;
        firefly.light->position = firefly.center + glm::vec3(2.0f * std::sin(t), 0.4f * std::sin(2.0f * t), 1.5f * std::cos(t));

        const glm::vec3& position = firefly.light->position;
        firefly.object->transformation.clear();
        firefly.object->transformation.translate(position.x, position.y, position.z);
        firefly.object->transformation.scale(0.06f);
    }

    static float randomFloat(float min, float max)
    {
        return min + (max - min) * (static_cast<float>(std::rand()) / RAND_MAX);
    }
};
