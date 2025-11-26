#pragma once
#include "Window.h"
#include "Shader.h"
#include "Mesh.h"
#include "Texture.h"
#include "CircleMesh.h"

class App {
public:
    App();
    ~App();
    void run();

private:
    Window window;
    Shader shaderRight;
    Shader shaderLeft;
    Shader shaderColor;

    Mesh squareMesh;
    Mesh triangleMesh;
    CircleMesh circleMesh;

    Texture texture;

    void initScene();
    void mainLoop();
};
