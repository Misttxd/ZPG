#pragma once

#include <glad/gl.h>

class Texture
{
public:
    explicit Texture(const char* path);
    explicit Texture(const char* const (&paths)[6]);
    ~Texture();

    Texture(const Texture&) = delete;
    Texture& operator=(const Texture&) = delete;

    void bind(int unit = 0) const;

private:
    static GLuint loadTexture(const char* path);
    static GLuint loadCubemap(const char* const (&paths)[6]);

    GLuint id;
    GLenum target;
};

