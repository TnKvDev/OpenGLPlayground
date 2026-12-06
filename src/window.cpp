#include "window.h"
#include "glfw3.h"

Window::Window(int width, int height, const char *title) {
	m_width = width;
	m_height = height;

	if (!glfwInit()) {
		std::cerr << "Failed to init GLFW!\n";
		return;
	}

	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	window = glfwCreateWindow(width, height, title, nullptr, nullptr);
	if (!window) {
		std::cerr << "Failed to create Window!\n";
		return;
	}

	glfwMakeContextCurrent(window);
	glfwSetFramebufferSizeCallback(window, framebuffer_callback);

	gladLoadGL();
}

Window::~Window() {
	glfwDestroyWindow(window);
	glfwTerminate();
}
