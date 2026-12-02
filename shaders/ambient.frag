#version 330 core

in vec3 vertexColor;

uniform vec3 objectColor;
uniform bool isTree = false;
uniform bool useVertexColor = false;

out vec4 out_Color;

void main(void)
{
    out_Color = vec4(objectColor, 1.0);

    if (isTree || useVertexColor) 
    {
        out_Color = vec4(vertexColor * objectColor, 1.0);
    }
}
