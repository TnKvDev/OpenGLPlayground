#pragma once

#include <iostream>
#include <memory>
#include <glm/glm.hpp>
#include <glad/glad.h>

// TODO draw a point on the screen on the given position.

class Crosshair {
public:
    Crosshair(int width, int height, glm::vec3 color);

    void Draw();

private:
    // Crosshair circle information
    float cx, cy, r = 3.f;
    int num_segments = 100.f;

    //std::unique_ptr<VAO> vao;
    //std::unique_ptr<VBO> vbo;
    // Shader* shader;

    glm::vec2 position = glm::vec3(0.f);
};
