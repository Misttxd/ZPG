#pragma once
#include <glm/vec3.hpp>

class Material
{
public:
    void setColor(const glm::vec3& newColor)
    {
        color = newColor;
    }

    void setAmbient(const glm::vec3& newAmbient)
    {
        ambient = newAmbient;
    }

    void setSpecularStrength(float newSpecularStrength)
    {
        specularStrength = newSpecularStrength;
    }

    glm::vec3 color = glm::vec3(1.0f);
    glm::vec3 ambient = glm::vec3(0.03f);
    float specularStrength = 0.5f;
    float shininess = 32.0f;
};
