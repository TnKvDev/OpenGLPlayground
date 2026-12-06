#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "GL_mesh.h"

class LightSource : public Mesh {
public:
    LightSource(const std::string &objPath, tinyobj::ObjReaderConfig conf, Shader *shader, const glm::vec3 &color);

    void SetLightSourceColor(const glm::vec3 &val) { lightSourceColor = val; }
    glm::vec3 GetLightSourceColor() { return lightSourceColor; }

    void Input(GLFWwindow *window);

private:
    glm::vec3 lightSourceColor = glm::vec3(1.f, 1.f, 1.f);
};
