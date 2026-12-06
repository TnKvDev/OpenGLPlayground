#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <memory>

#include "GL_shader.h"
#include "GL_vertex.h"
#include "GL_texture.h"
#include "GL_buffers.h"

class Sphere {
public:
    // Sphere(const glm::vec3& c = glm::vec3(1.0f, 0.0f, 0.0f));
    Sphere(Shader *shader, const std::string &texPath = {}, GLfloat radius = 1, GLint sectorCount = 1,
           GLint stackCount = 1, const glm::vec3 &c = glm::vec3(1.0f, 0.0f, 0.0f));

    void SetTranslationMatrix(const glm::mat4 val) { translationMatrix = val; }
    void SetTranslation(const glm::vec3 val) { translationMatrix = glm::translate(glm::mat4(1.f), val); }
    glm::mat4 GetTranslation() { return translationMatrix; }
    void SetRotation(const glm::mat4 &val) { rotationMatrix = val; };
    glm::mat4 GetRotation() { return rotationMatrix; }
    void SetScale(const glm::vec3 &val) { scaleMatrix = glm::scale(glm::mat4(1.f), val); }
    glm::mat4 GetScale() { return scaleMatrix; }
    void SetModel(const glm::mat4 &val) { modelMatrix = val; }
    glm::mat4 GetModel() { return modelMatrix; }
    void SetObjectColor(const glm::vec3 &val) { objectColor = val; }
    glm::vec3 GetObjectColor() { return objectColor; }
    void SetShader(Shader *val) { shader = val; }
    Shader GetShader() { return *shader; }
    void SetPosition(const glm::vec3 &val) { position = val; }
    glm::vec3 GetPosition() { return position; }
    void SetCollision(bool val) { collideable = val; }
    bool isCollideable() { return collideable; }

    void Draw();

private:
    void BindBuffers();

    void CreateTexture(const std::string &texPath);

    void GenerateRendererInfo();

    void UpdateMatrix();

    GLint radius = 0;
    GLint sectorCount = 0;
    GLint stackCount = 0;

    std::vector<Vertex> vertices = {};
    size_t countOfVertices = 0;
    std::vector<GLuint> indices = {};
    std::vector<GLint> lineIndices = {};
    glm::vec3 objectColor = glm::vec3(0.f); // RGB

    std::unique_ptr<VAO> vao;
    std::unique_ptr<VBO> vbo;
    std::unique_ptr<EBO> ebo;
    std::unique_ptr<Texture> texture;
    Shader *shader = nullptr;

    glm::vec3 position = glm::vec3(1.f);
    glm::mat4 modelMatrix = glm::mat4(1.f);
    glm::mat4 translationMatrix = glm::mat4(1.f);
    glm::mat4 rotationMatrix = glm::mat4(1.f);
    float rotationAngle = 0.0f;
    glm::mat4 scaleMatrix = glm::mat4(1.f);

    bool collideable = true;
    int flags = 0;
};
