#pragma once
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <string>

class Window {
public:
    Window(unsigned int width = 1920, unsigned int height = 1080, const std::string& title = "GL App");
    ~Window();

    void makeContextCurrent();
    bool shouldClose() const;
    void swapBuffers();
    void pollEvents();
    GLFWwindow* getGLFWwindow() const { return window; }
    void setViewport(unsigned int w, unsigned int h);

private:
    GLFWwindow* window = nullptr;
    unsigned int width, height;
    std::string title;
    void initGLFW_GLAD();
};
