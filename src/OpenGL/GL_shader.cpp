#include "GL_shader.h"

Shader::Shader(const std::string &vPath, const std::string &fPath) {
    std::string vertexCode = getFileContent(vPath);
    std::string fragmentCode = getFileContent(fPath);
    const char *vertexSource = vertexCode.c_str();
    const char *fragmentSource = fragmentCode.c_str();

    GLuint vertex = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertex, 1, &vertexSource, NULL);
    glCompileShader(vertex);
    CheckCompilationErrors(vertex, "VERTEX");

    GLuint fragment = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragment, 1, &fragmentSource, NULL);
    glCompileShader(fragment);
    CheckCompilationErrors(fragment, "FRAGMENT");

    m_program = glCreateProgram();
    glAttachShader(m_program, vertex);
    glAttachShader(m_program, fragment);
    glLinkProgram(m_program);
    CheckCompilationErrors(m_program, "PROGRAM");

    glDeleteShader(vertex);
    glDeleteShader(fragment);
}

std::string Shader::getFileContent(const std::string &path) {
    std::ifstream file(path);
    if (!file) {
        std::cerr << "Failed to open " << path << "\n";
        return "";
    }

    std::string buffer;
    char c;
    while (file.get(c)) {
        buffer.push_back(c);
    }

    return buffer;
}

void Shader::CheckCompilationErrors(GLuint shader, const char *type) {
    GLint hasCompiled;
    char infoLog[1024];
    if (type != "PROGRAM") {
        glGetShaderiv(shader, GL_COMPILE_STATUS, &hasCompiled);

        if (hasCompiled == GL_FALSE) {
            glGetShaderInfoLog(shader, 1024, NULL, infoLog);
            std::cout << "SHADER_COMPILATION_ERROR for: " << type << "\n"
                    << std::endl;
        }
    } else {
        glGetProgramiv(shader, GL_COMPILE_STATUS, &hasCompiled);

        if (hasCompiled == GL_FALSE) {
            glGetProgramInfoLog(shader, 1024, NULL, infoLog);
            std::cout << "SHADER_LINKING_ERROR for: " << type << "\n" << std::endl;
        }
    }
}

void Shader::SetVec3(const char *name, const glm::vec3 &val) {
    Activate();
    GLuint uniformLoc = glGetUniformLocation(m_program, name);
    glUniform3f(uniformLoc, val.x, val.y, val.z);
}

void Shader::SetFloat(const char *name, const float &val) {
    Activate();
    GLuint uniformLoc = glGetUniformLocation(m_program, name);
    glUniform1f(uniformLoc, val);
}

Shader::~Shader() {
    glDeleteProgram(m_program);
}
