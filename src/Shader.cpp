#include "Shader.h"
#include <fstream>
#include <sstream>
#include <iostream>

Shader::~Shader() { cleanup(); }

std::string Shader::loadTextFile(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        std::cerr << "No se pudo abrir el shader: " << path << "\n";
        return "";
    }
    std::stringstream ss; ss << file.rdbuf();
    return ss.str();
}

bool Shader::loadFromFiles(const std::string& vertPath, const std::string& fragPath) {
    std::string vcode = loadTextFile(vertPath);
    std::string fcode = loadTextFile(fragPath);
    if (vcode.empty() || fcode.empty()) return false;

    const char* vsrc = vcode.c_str();
    const char* fsrc = fcode.c_str();

    GLuint vshader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vshader, 1, &vsrc, nullptr);
    glCompileShader(vshader);
    GLint success;
    glGetShaderiv(vshader, GL_COMPILE_STATUS, &success);
    if (!success) {
        char info[512]; glGetShaderInfoLog(vshader, 512, nullptr, info);
        std::cerr << "Vertex shader compile error:\n" << info << '\n';
    }

    GLuint fshader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fshader, 1, &fsrc, nullptr);
    glCompileShader(fshader);
    glGetShaderiv(fshader, GL_COMPILE_STATUS, &success);
    if (!success) {
        char info[512]; glGetShaderInfoLog(fshader, 512, nullptr, info);
        std::cerr << "Fragment shader compile error:\n" << info << '\n';
    }

    programID = glCreateProgram();
    glAttachShader(programID, vshader);
    glAttachShader(programID, fshader);
    glLinkProgram(programID);
    glGetProgramiv(programID, GL_LINK_STATUS, &success);
    if (!success) {
        char info[512]; glGetProgramInfoLog(programID, 512, nullptr, info);
        std::cerr << "Program link error:\n" << info << '\n';
    }

    glDeleteShader(vshader);
    glDeleteShader(fshader);
    return programID != 0;
}

void Shader::use() const {
    if (programID) glUseProgram(programID);
}

GLuint Shader::getUniformLocation(const std::string& name) const {
    return programID ? glGetUniformLocation(programID, name.c_str()) : GLuint(-1);
}

void Shader::cleanup() {
    if (programID) { glDeleteProgram(programID); programID = 0; }
}
