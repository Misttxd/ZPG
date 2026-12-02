#pragma once

#include "Scene.h"
#include "DrawableObjectFactory.h"

class ColorInterpolationScene : public Scene
{
public:
    ColorInterpolationScene() : Scene("CV2 - interpolace barev")
    {
        createCamera();
        ShaderProgram& program = addShaderProgram("shaders/lighting.vert", "shaders/ambient.frag");
        program.setUniformInt("useVertexColor", 1);

        DrawableObject& triangle = addObject(DrawableObjectFactory::create(ObjectType::Triangle, program));
        triangle.transformation.scale(3.0f);
    }
};
