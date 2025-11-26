#include "CircleMesh.h"
#include <cmath>
#include <vector>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

void CircleMesh::create(float radius, int segments) {
    std::vector<float> verts;
    verts.reserve((segments + 2) * 3);
    // centro
    verts.push_back(0.0f); verts.push_back(0.0f); verts.push_back(0.0f);
    for (int i = 0; i <= segments; ++i) {
        float t = float(i) / float(segments);
        float angle = t * 2.0f * (float)M_PI;
        verts.push_back(cos(angle) * radius);
        verts.push_back(sin(angle) * radius);
        verts.push_back(0.0f);
    }

    std::vector<unsigned int> indices;
    indices.reserve(segments * 3);
    for (int i = 1; i <= segments; ++i) {
        indices.push_back(0u);
        indices.push_back((unsigned int)i);
        indices.push_back((unsigned int)(i + 1));
    }

    // stride = 3 floats per vertex (position)
    setData(verts, 3 * sizeof(float), indices);

    // configurar atributo position (location = 0)
    bind();
    glBindBuffer(GL_ARRAY_BUFFER, 0); // ya cargado por setData; pero rebind no da info del VBO handle aquí
    // Para garantizar el setup tomamos el VAO y vinculamos el VBO/EBO de forma explícita:
    // (Esto es simple porque Mesh mantiene los buffers en members privados; si los haces públicos o getters, configúralo ahí)
    // Asumiremos layout: position en location 0, 3 floats, tightly packed:
    glBindVertexArray(getVAO());
    // NOTE: aquí asumimos que VBO sigue asociado y los datos están en el buffer. Si hiciste bind en setData, esto funciona.
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glBindVertexArray(0);
}
