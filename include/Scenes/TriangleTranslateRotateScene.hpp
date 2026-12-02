#pragma once

#include "Scene.h"
#include "DrawableObjectFactory.h"
#include "SceneSignature.hpp"

class TriangleTranslateRotateScene : public Scene
{
public:
    TriangleTranslateRotateScene() : Scene("Triangle: T * R")
    {
        createCamera();
        ShaderProgram& program = addShaderProgram("shaders/lighting.vert", "shaders/ambient.frag");
        program.setUniformInt("useVertexColor", 1);
        DrawableObject& triangle = addObject(DrawableObjectFactory::create(ObjectType::Triangle, program));
        triangle.transformation.translate(0.8f, 0.0f, 0.0f);
        triangle.transformation.rotate(60.0f, 0.0f, 0.0f, 1.0f);
        triangle.transformation.scale(1.2f);
        addSignature(*this);
    }
};
