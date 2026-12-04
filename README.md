# ZPG – Computer Graphics Fundamentals

Project demonstrating 3D graphics in C++ and OpenGL. The application includes interactive scenes such as a solar system and a forest, alongside examples of transformations, lighting, and texturing.

## Project Contents

| Component | Description | Folder |
| --- | --- | --- |
| **Source code** | Application logic, rendering, camera, input handling, and transformations | [src](./src) |
| **Headers and scenes** | Class definitions and individual scene implementations | [include](./include) |
| **Shaders** | GLSL vertex and fragment shaders for lighting, textures, and animation | [shaders](./shaders) |
| **Models** | 3D model geometry | [Models](./Models) |
| **Textures** | Surface textures and skybox images | [Textures](./Textures) |
| **Libraries** | Bundled GLFW, GLAD, GLM, and stb_image dependencies | [Libraries](./Libraries) |

## Main Features

- Multiple interactive 3D scenes with keyboard and mouse camera control.
- Object transformations, hierarchical animation, and movement along Bézier curves.
- Ambient, point, directional, and spot lighting with Lambert, Phong, and Blinn–Phong shading.
- Textured models, skyboxes, and a skydome.
- Instanced rendering of trees and bushes in the forest scene.
- Mouse picking for interaction with scene objects and placement of path control points.
