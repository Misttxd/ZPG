#version 330 core

layout(location = 0) in vec3 vertexPosition;
layout(location = 1) in vec3 vertexNormal;
layout(location = 2) in vec3 colorNormal;

layout(location = 3) in mat4 instanceMatrix;

uniform mat4 modelMatrix;
uniform mat4 viewMatrix;
uniform mat4 projectionMatrix;
uniform bool isTree = false;
uniform bool useVertexColor = false;
uniform float textureRepeat = 1.0;

out vec4 worldPosition;
out vec3 worldNormal;
out vec3 vertexColor;
out vec2 uv;

void main(void)
{


    uv = colorNormal.xy * textureRepeat;
    worldPosition = instanceMatrix * vec4(vertexPosition, 1.0); //instanceMatrix
    mat3 normalMatrix = transpose(inverse(mat3(instanceMatrix)));
    worldNormal = normalMatrix * vertexNormal;

    if (useVertexColor) // Model ma na location 1 barvu a na location 2 normalu
    {
        worldNormal = normalMatrix * colorNormal;
    }

    if (isTree) 
    {
        // Procedurální rozdělení koruny a kmene podle indexu vrcholu
        if(gl_VertexID>36443)   
        {
            vertexColor = vec3(0.12, 0.50, 0.08);
        }
        else 
        {
            vertexColor = vec3(0.35, 0.18, 0.06);
        }

    } 
    else if (useVertexColor) // Barva ulozena primo ve vrcholech modelu
    {
        vertexColor = vertexNormal;
    }
    else {
        vertexColor = vec3(1.0);
    }

    gl_Position = projectionMatrix * viewMatrix * worldPosition;
}
