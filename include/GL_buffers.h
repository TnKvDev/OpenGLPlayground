#pragma once

#include "glad/glad.h"
#include "GL_vertex.h"
#include <vector>

struct VBO {
    GLuint handle;

    VBO(std::vector<Vertex> verts);

    void Bind();

    void UnBind();

    void Delete();
};

struct VAO {
    GLuint handle;

    VAO();

    void Bind();

    void UnBind();

    void LinkAttrib(VBO *vbo, GLuint index, GLsizei size, GLenum type, GLsizei stride, const void *offset);

    void Delete();
};

struct EBO {
    GLuint handle;

    EBO(std::vector<GLuint> indices);

    void Bind();

    void UnBind();

    void Delete();
};
