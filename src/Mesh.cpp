#include "Mesh.h"
#include <iostream>

Mesh::Mesh() {
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    // EBO lo generamos si hacen falta índices
}

Mesh::~Mesh() {
    if (EBO) glDeleteBuffers(1, &EBO);
    if (VBO) glDeleteBuffers(1, &VBO);
    if (VAO) glDeleteVertexArrays(1, &VAO);
}

void Mesh::setData(const std::vector<float>& vertices, GLsizei vertexStride, const std::vector<unsigned int>& indices) {
    stride = vertexStride;
    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);

    if (!indices.empty()) {
        if (!EBO) glGenBuffers(1, &EBO);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);
        indexCount = (GLsizei)indices.size();
    }
    else {
        indexCount = 0;
    }

    // NOTA: la configuración de atributos (glVertexAttribPointer) debe hacerla el usuario
    // después de llamar a setData, porque depende del layout (pos, color, uv, ...).
    // Aquí solo dejamos los buffers listos.
    glBindVertexArray(0);
}

void Mesh::bind() const { glBindVertexArray(VAO); }
void Mesh::unbind() const { glBindVertexArray(0); }

void Mesh::drawElements(GLenum mode, GLsizei count) const {
    glBindVertexArray(VAO);
    if (indexCount > 0) {
        glDrawElements(mode, count == 0 ? indexCount : count, GL_UNSIGNED_INT, 0);
    }
    else {
        // Si no hay indices, deberías llamar a glDrawArrays: necesita conocer vertex count
        std::cerr << "Mesh::drawElements: no hay índices. Usa drawArrays (no implementado aquí).\n";
    }
    glBindVertexArray(0);
}
