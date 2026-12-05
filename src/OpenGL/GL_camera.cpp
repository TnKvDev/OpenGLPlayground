#define GLM_ENABLE_EXPERIMENTAL
#include "GL_camera.h"

Camera::Camera(int w, int h, GLuint program) {
    width = w;
    height = h;

    projMatrix =
            glm::perspective(FOV, ((float) w / (float) h), nearPlane, farPlane);

    glUseProgram(program);
    UpdateUniformMatrix4fv(program, "proj", projMatrix, false);

    viewMatrix = glm::lookAt(position, position + orientation, Up);
    UpdateUniformMatrix4fv(program, "view", viewMatrix, false);
}

void Camera::Input(GLFWwindow *window) {
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
        position += speed * orientation;
    }
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
        position += speed * -glm::normalize(glm::cross(orientation, Up));
    }
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
        position += speed * -orientation;
    }
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
        position += speed * glm::normalize(glm::cross(orientation, Up));
    }
    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS) {
        position += speed * Up;
    }
    if (glfwGetKey(window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS) {
        position += speed * -Up;
    }
    if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) {
        speed = 0.4f;
    } else if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_RELEASE) {
        speed = 0.1f;
    }

    // mouse inputs
    if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS) {
        // Hides mouse cursor
        glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

        // Prevents camera from jumping on the first click
        if (firstClick) {
            glfwSetCursorPos(window, (width / 2), (height / 2));
            firstClick = false;
            return;
        }

        // Stores the coordinates of the cursor
        double mouseX;
        double mouseY;
        // Fetches the coordinates of the cursor
        glfwGetCursorPos(window, &mouseX, &mouseY);

        // Normalizes and shifts the coordinates of the cursor such that they begin
        // in the middle of the screen and then "transforms" them into degrees
        float rotX = sensitivity * (float) (mouseY - (height / 2)) / height;
        float rotY = sensitivity * (float) (mouseX - (width / 2)) / width;

        // Calculates upcoming vertical change in the Orientation
        glm::vec3 newOrientation =
                glm::rotate(orientation, glm::radians(-rotX),
                            glm::normalize(glm::cross(orientation, Up)));

        // Decides whether or not the next vertical Orientation is legal or not
        if (abs(glm::angle(newOrientation, Up) - glm::radians(90.0f)) <=
            glm::radians(85.0f)) {
            orientation = newOrientation;
        }

        // Rotates the Orientation left and right
        orientation = glm::rotate(orientation, glm::radians(-rotY), Up);

        // Sets mouse cursor to the middle of the screen so that it doesn't end up
        // roaming around
        glfwSetCursorPos(window, (width / 2), (height / 2));
    } else if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) ==
               GLFW_RELEASE) {
        // Unhides cursor since camera is not looking around anymore
        glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
        // Makes sure the next time the camera looks around it doesn't jump
        firstClick = true;
    }
}

void Camera::UpdateUniformMatrix4fv(GLuint program, const char *name,
                                    glm::mat4 &uniform, bool reset) {
    glUseProgram(program);

    GLuint uniformLoc = glGetUniformLocation(program, name);
    glUniformMatrix4fv(uniformLoc, 1, GL_FALSE, glm::value_ptr(uniform));

    // reset value
    if (reset)
        uniform = glm::mat4(1.f);
}

void Camera::Update(GLuint program, int w, int h) {
    glUseProgram(program);

    projMatrix = glm::perspective(FOV, ((float) w / (float) h), nearPlane, farPlane);
    UpdateUniformMatrix4fv(program, "proj", projMatrix, false);

    viewMatrix = glm::lookAt(position, position + orientation, Up);
    UpdateUniformMatrix4fv(program, "view", viewMatrix, false);
}
