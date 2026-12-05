#include "GL_light_source.h"

LightSource::LightSource(const std::string &objPath,
                         tinyobj::ObjReaderConfig conf, Shader *shader,
                         const glm::vec3 &color)
    : Mesh(objPath, conf, shader, color, {}) {
}

void LightSource::Input(GLFWwindow *window) {
    GLfloat speed = 0.5f;
    glm::vec3 pos = GetPosition();

    if (glfwGetKey(window, GLFW_KEY_UP)) {
        // Move up
        pos += speed * glm::vec3(0.f, 1.f, 0.f);
        std::cout << "LAMP::POS >> x: " << pos.x << "; "
                << "y: " << pos.y << "; "
                << "z: " << pos.z << "\n";
    }

    if (glfwGetKey(window, GLFW_KEY_DOWN)) {
        // Move down
        pos -= speed * glm::vec3(0.f, 1.f, 0.f);
        std::cout << "LAMP::POS >> x: " << pos.x << "; "
                << "y: " << pos.y << "; "
                << "z: " << pos.z << "\n";
    }

    if (glfwGetKey(window, GLFW_KEY_RIGHT)) {
        // Move right
        pos += speed * glm::vec3(1.f, 0.f, 0.f);
        std::cout << "LAMP::POS >> x: " << pos.x << "; "
                << "y: " << pos.y << "; "
                << "z: " << pos.z << "\n";
    }

    if (glfwGetKey(window, GLFW_KEY_LEFT)) {
        // Move left
        pos += speed * glm::vec3(-1.f, 0.f, 0.f);
        std::cout << "LAMP::POS >> x: " << pos.x << "; "
                << "y: " << pos.y << "; "
                << "z: " << pos.z << "\n";
    }
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, pos);
    SetTranslationMatrix(model);
    SetPosition(pos);
}
