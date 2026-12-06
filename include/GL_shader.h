#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <string>
#include <vector>
#include <fstream>
#include <iostream>

class Shader {
public:
    Shader(const std::string &vPath, const std::string &fPath);

    GLuint GetProgram() { return m_program; }

    void Activate() {
        glUseProgram(m_program);
    }

    void SetVec3(const char *name, const glm::vec3 &val);

    void SetFloat(const char *name, const float &val);

    ~Shader();

private:
    std::string getFileContent(const std::string &path);

    void CheckCompilationErrors(GLuint shader, const char *type);

    GLuint m_program;
};
