#pragma once
#include <vector>
#include <glad/glad.h>

class Mesh {
public:
    Mesh();
    ~Mesh();

    // vertices: tightly packed floats (layout definido por quien lo use)
    // indices opcional
    void setData(const std::vector<float>& vertices, GLsizei vertexStride, const std::vector<unsigned int>& indices = {});
    void drawElements(GLenum mode = GL_TRIANGLES, GLsizei count = 0) const;
    void bind() const;
    void unbind() const;

    GLuint getVAO() const { return VAO; }
    GLsizei getIndexCount() const { return indexCount; }

private:
    GLuint VAO = 0, VBO = 0, EBO = 0;
    GLsizei indexCount = 0;
    GLsizei stride = 0;
};
