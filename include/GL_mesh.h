#pragma once

#include <glad/glad.h>
#include <tiny_object_loader/tiny_obj_loader.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>
#include <string>
#include <vector>
#include <memory>

#include "GL_shader.h"
#include "GL_vertex.h"
#include "GL_buffers.h"
#include "GL_texture.h"

class Mesh {
public:
    // via Obj File
    Mesh(const std::string &objPath, tinyobj::ObjReaderConfig conf,
         Shader *shader, const glm::vec3 &color, const std::string &texPath);

    // vertices -> x,y,z | r,g,b | t,s
    // via static pre defined vertices in the code
    Mesh(const std::vector<GLfloat> vertices, const std::vector<GLuint> indices,
         Shader *shader, const std::string &texPath);

    ~Mesh();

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
    bool GetCollision() { return collideable; }

    void Draw();

private:
    void GetObjFileInformation(const tinyobj::ObjReader &reader);

    void InitReadObj();

    // loading fbx files is a pain... please someone do this for me
    // void GetFbxFileInformation(const std::string& path);
    // void InitReadFbx();

    void GetNormals(); // If the mesh doesn't have any normal vector data. (spoiler: doesnt work)
    void BindBuffers();

    void UpdateModelMatrix();

    void ConstructVertexVector(const std::vector<GLfloat> &vert);

    void CreateTexture(const std::string &texturePath);

    std::vector<tinyobj::material_t> materials = {};
    std::vector<tinyobj::shape_t> shapes = {};
    tinyobj::attrib_t attrib = {};

    std::vector<Vertex> vertices = {};
    size_t countOfVertices = 0;
    std::vector<GLuint> indices = {};
    glm::vec3 objectColor; // RGB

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
};
