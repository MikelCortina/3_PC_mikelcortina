#pragma once
#include <string>
#include <glad/glad.h>

class Shader {
public:
    Shader() = default;
    ~Shader();

    bool loadFromFiles(const std::string& vertPath, const std::string& fragPath);
    void use() const;
    GLuint id() const { return programID; }
    GLuint getUniformLocation(const std::string& name) const;

private:
    GLuint programID = 0;
    std::string loadTextFile(const std::string& path);
    void cleanup();
};
