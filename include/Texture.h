#pragma once
#include <string>
#include <glad/glad.h>

class Texture {
public:
    Texture() = default;
    ~Texture();

    bool loadFromFile(const std::string& path, bool flipVertically = true);
    void bind(unsigned int unit = 0) const;
    void unbind() const;
    GLuint id() const { return textureID; }

private:
    GLuint textureID = 0;
};
