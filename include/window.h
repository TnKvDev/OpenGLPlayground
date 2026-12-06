#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <iostream>

class Window {
public:
    GLFWwindow *window;

    Window(int width, int height, const char *title);
    ~Window();

private:
    int m_width, m_height;

    static void framebuffer_callback(GLFWwindow *window, int width, int height) {
        glViewport(0, 0, width, height);
    }
};
