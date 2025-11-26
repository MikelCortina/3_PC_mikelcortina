#include "Window.h"
#include <iostream>

Window::Window(unsigned int width, unsigned int height, const std::string& title)
    : width(width), height(height), title(title)
{
    if (!glfwInit()) {
        std::cerr << "Error iniciando GLFW\n";
        exit(-1);
    }
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    window = glfwCreateWindow((int)width, (int)height, title.c_str(), nullptr, nullptr);
    if (!window) {
        std::cerr << "Error creando ventana\n";
        glfwTerminate();
        exit(-1);
    }

    makeContextCurrent();

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Error iniciando GLAD\n";
        exit(-1);
    }

    glViewport(0, 0, width, height);
}

Window::~Window() {
    if (window) glfwDestroyWindow(window);
    glfwTerminate();
}

void Window::makeContextCurrent() {
    if (window) glfwMakeContextCurrent(window);
}

bool Window::shouldClose() const {
    return window ? glfwWindowShouldClose(window) : true;
}

void Window::swapBuffers() {
    if (window) glfwSwapBuffers(window);
}

void Window::pollEvents() {
    glfwPollEvents();
}

void Window::setViewport(unsigned int w, unsigned int h) {
    glViewport(0, 0, (GLsizei)w, (GLsizei)h);
}
