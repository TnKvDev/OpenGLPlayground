#include "GL_buffers.h"

VBO::VBO(std::vector<Vertex> verts) {
    glGenBuffers(1, &handle);
    glBindBuffer(GL_ARRAY_BUFFER, handle);
    glBufferData(GL_ARRAY_BUFFER, verts.size() * sizeof(Vertex), verts.data(),
                 GL_STATIC_DRAW);
}

void VBO::Bind() {
    glBindBuffer(GL_ARRAY_BUFFER, handle);
}

void VBO::UnBind() {
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void VBO::Delete() {
    glDeleteBuffers(1, &handle);
}

VAO::VAO() {
    glGenVertexArrays(1, &handle);
}

void VAO::Bind() {
    glBindVertexArray(handle);
}

void VAO::UnBind() {
    glBindVertexArray(0);
}

void VAO::LinkAttrib(VBO *vbo, GLuint index, GLsizei size, GLenum type,
                     GLsizei stride, const void *offset) {
    vbo->Bind();
    glVertexAttribPointer(index, size, type, GL_FALSE, stride, offset);
    glEnableVertexAttribArray(index);
    vbo->UnBind();
}

void VAO::Delete() {
    glDeleteVertexArrays(1, &handle);
}

EBO::EBO(std::vector<GLuint> indices) {
    glGenBuffers(1, &handle);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, handle);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(GLuint),
                 indices.data(), GL_STATIC_DRAW);
}

void EBO::Bind() {
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, handle);
}

void EBO::UnBind() {
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
}

void EBO::Delete() {
    glDeleteBuffers(1, &handle);
}
