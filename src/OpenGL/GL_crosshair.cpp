#include "GL_crosshair.hpp"

Crosshair::Crosshair(int width, int height, glm::vec3 color) {
    glm::vec2 vec_screen = glm::vec2(width, height);

    // Calculate the middle point of the window.
    // Using this formula -> (vec_w + vec_h) / 2
    this->position.x = vec_screen.x / 2;
    this->position.y = vec_screen.y / 2;
    std::cout << "INFO::CROSSHAIR << Position of crosshair: (x: "
            << this->position.x << ")"
            << "(y: " << this->position.y << ")\n";

    this->cx = position.x;
    this->cy = position.y;

    // 	vao = std::make_unique<VAO>();
}

// TODO implement
void Crosshair::Draw() {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, position.x, position.y, 0, -1, 1); // top-left origin

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    glBegin(GL_TRIANGLE_FAN);

    glVertex2f(cx, cy);
    for (int i = 0; i <= num_segments; i++) {
        float theta = 2.0f * 3.1415926f * float(i) / float(num_segments);
        float x = r * cosf(theta) + cx;
        float y = r * sinf(theta) + cy;
        glVertex2f(x, y);
    }

    glEnd();
}
