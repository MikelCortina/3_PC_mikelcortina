#include "App.h"
#include <vector>

App::App()
    : window(1920, 1080, "Triángulo con cambio de shader")
{
    // load shaders
    shaderRight.loadFromFiles("../shaders/right.vs", "../shaders/basic.fs");
    shaderLeft.loadFromFiles("../shaders/left.vs", "../shaders/basic.fs");
    shaderColor.loadFromFiles("../shaders/color.vs", "../shaders/color.fs");

    // cargar textura
    texture.loadFromFile("../resources/Minecraft.png");

    initScene();
}

App::~App() {
    // destructores RAII de las clases limpian
}

void App::initScene() {
    // --- TRIÁNGULO (position + color)
    {
        // 6 floats por vértice (pos.x,y,z + color.r,g,b)
        std::vector<float> verts = {
             0.0f,  0.1f, 0.0f,   1.0f,0.0f,0.0f,
            -0.1f, -0.1f, 0.0f,   0.0f,1.0f,0.0f,
             0.1f, -0.1f, 0.0f,   0.0f,0.0f,1.0f
        };
        std::vector<unsigned int> idx = { 0,1,2 };
        triangleMesh.setData(verts, 6 * sizeof(float), idx);

        triangleMesh.bind();
        // position location 0
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
        // color location 1
        glEnableVertexAttribArray(1);
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
        triangleMesh.unbind();
    }

    // --- SQUARE (pos + uv) como antes
    {
        std::vector<float> verts = {
            -0.1f, -0.1f, 0.0f,  0.0f,0.0f,
             0.1f, -0.1f, 0.0f,  1.0f,0.0f,
             0.1f,  0.1f, 0.0f,  1.0f,1.0f,

            -0.1f, -0.1f, 0.0f,  0.0f,0.0f,
             0.1f,  0.1f, 0.0f,  1.0f,1.0f,
            -0.1f,  0.1f, 0.0f,  0.0f,1.0f
        };
        squareMesh.setData(verts, 5 * sizeof(float));
        squareMesh.bind();
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(1);
        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
        squareMesh.unbind();
    }

    // --- CIRCLE
    circleMesh.create(0.1f, 128);
}

void App::run() {
    mainLoop();
}

void App::mainLoop() {
    while (!window.shouldClose()) {
        glClear(GL_COLOR_BUFFER_BIT);

        // square (textura)
        shaderRight.use();
        texture.bind(GL_TEXTURE0);
        GLuint locSampler = shaderRight.getUniformLocation("ourTexture");
        if (locSampler != GLuint(-1)) glUniform1i(locSampler, 0);

        GLuint locPos = shaderRight.getUniformLocation("locationShader");
        if (locPos != GLuint(-1)) glUniform3f(locPos, -0.5f, -0.5f, 0.0f);

        squareMesh.bind();
        glDrawArrays(GL_TRIANGLES, 0, 6);
        squareMesh.unbind();

        // triangle (color shader)
        shaderColor.use();
        GLuint locTri = shaderColor.getUniformLocation("locationShader");
        if (locTri != GLuint(-1)) glUniform3f(locTri, 0.5f, 0.5f, 0.0f);
        triangleMesh.bind();
        triangleMesh.drawElements(GL_TRIANGLES);
        triangleMesh.unbind();

        // circle
        shaderRight.use(); // o el shader que quieras
        GLuint locC = shaderRight.getUniformLocation("locationShader");
        if (locC != GLuint(-1)) glUniform3f(locC, 0.0f, 0.0f, 0.0f);
        circleMesh.bind();
        circleMesh.drawElements(GL_TRIANGLES);
        circleMesh.unbind();

        window.swapBuffers();
        window.pollEvents();
    }
}
