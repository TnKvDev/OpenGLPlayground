#define GLM_ENABLE_EXPERIMENTAL
#include <iostream>
#include <vector>

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/gtc/type_ptr.hpp>

#include "GL_camera.h"
#include "GL_light_source.h"
#include "GL_mesh.h"
#include "GL_shader.h"
#include "window.h"
#include "GL_sphere.h"

#define WIDTH 1920
#define HEIGHT 1080
#define TITLE "OpenGL"

// TODO Add collision detection system.
// TODO Implement Crosshair.

std::vector<GLfloat> vert = {
    -0.5f, -0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 0.5f, 0.0f,
    -0.5f, -0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 0.5f, 0.0f,
    -0.5f, -0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 0.5f, 0.0f
};

int main() {
    Window wnd(WIDTH, HEIGHT, TITLE);

    Shader shader("../src/OpenGL/Shaders/default.vert",
                  "../src/OpenGL/Shaders/default.frag");

    Shader lightShader("../src/OpenGL/Shaders/PBR/pbr.vert",
                       "../src/OpenGL/Shaders/PBR/pbr2.frag");
    Shader lightCubeShader("../src/OpenGL/Shaders/Lighting/GL_light_cube.vert",
                           "../src/OpenGL/Shaders/Lighting/GL_light_cube.frag");
    glm::mat4 model = glm::mat4(1.f);

    Camera cam(WIDTH, HEIGHT, lightShader.GetProgram());

    // SCENE OBJECTS
    tinyobj::ObjReaderConfig conf;
    conf.triangulate = true;

    Mesh HuTao("../res/HuTao/HuTao.obj", conf, &lightShader, glm::vec3(1.0f),
    "../res/HuTao/bake.png"); HuTao.SetScale(glm::vec3(1.0f));

    Sphere sphere(&lightShader, "../res/Textures/brick.jpg", 1.0f, 36, 18);

    Mesh Logo("../res/HTL-Logo.obj", conf, &lightShader, glm::vec3(1.0f), {});
    Logo.SetScale(glm::vec3(1.0f));
    {
        glm::mat4 rotation = glm::mat4(1.0f);
        rotation = glm::rotate(rotation, glm::radians(-90.f), glm::vec3(1.f, 0.f, 0.f));
        Logo.SetRotation(rotation);
    }

    // rotate 90 degrees on the X axis, cuz made a smoll mistake
    glm::mat4 rotation = glm::mat4(1.0f);
    rotation = glm::rotate(rotation, glm::radians(90.f), glm::vec3(1.f, 0.f, 0.f));
    sphere.SetRotation(rotation);

    // LIGHT SOURCE
    glm::vec3 lightPos(1.f, 45.f, 1.f);
    LightSource lightCube("../res/cube.obj", conf, &lightCubeShader,
                          glm::vec3(1.f, 1.f, 1.f));

    lightCube.SetTranslation(lightPos);
    lightCube.SetScale(glm::vec3(0.2f));

    glViewport(0, 0, WIDTH, HEIGHT);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LINE_SMOOTH);

    bool qPressed = false;
    bool qKeyActive = false;
    double previousTime = glfwGetTime();
    float frameCount = 0;
    while (!glfwWindowShouldClose(wnd.window)) {
        glClearColor(0.1f, 0.2f, 0.3f, 1.f); // Marine blue
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // INPUT
        if (glfwGetKey(wnd.window, GLFW_KEY_Q) == GLFW_PRESS) {
            if (!qPressed) {
                qKeyActive = !qKeyActive;
                qPressed = true;
            }
        } else if (glfwGetKey(wnd.window, GLFW_KEY_Q) == GLFW_RELEASE)
            qPressed = false;

        if (qKeyActive)
            glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
        else
            glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

        if (glfwGetKey(wnd.window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
            glfwSetWindowShouldClose(wnd.window, GLFW_TRUE);

        cam.Input(wnd.window);
        lightCube.Input(wnd.window);


        lightShader.SetVec3("objectColor", sphere.GetObjectColor());
        lightShader.SetVec3("lightColor", lightCube.GetLightSourceColor());
        // lightShader.SetVec3("lightColor", glm::vec3(15.f, 15.f, 15.f));
        lightShader.SetVec3("lightPos", glm::vec3(5.0f, 5.0f, 5.0f));
        lightShader.SetVec3("camPos", cam.GetPosition());

        // PBR uniforms
        lightShader.SetVec3("lightPos2", glm::vec3(-5.0f, 3.0f, -4.0f));
        lightShader.SetVec3("lightColor2",
                            glm::vec3(4.0f, 4.0f, 5.5f)); // blue fill

        lightShader.SetVec3("albedo", glm::vec3(1.0f, 0.71f, 0.29f)); // base color
        lightShader.SetVec3("baseReflactance",
                            glm::vec3(0.04f)); // default dielectric F0
        lightShader.SetVec3("emissivity", glm::vec3(0.0f)); // no emission
        lightShader.SetFloat("metallic", 0.5f); // 0 = dielectric, 1 = metal
        lightShader.SetFloat("roughness", 0.15f); // 0 = smooth, 1 = rough

        // RENDER HERE
        cam.Update(lightShader.GetProgram(), WIDTH, HEIGHT);
        cam.Update(lightCubeShader.GetProgram(), WIDTH, HEIGHT);

        // lightCube.Draw();
        // sphere.Draw();
        Logo.Draw();
        // HuTao.Draw();

        // RENDER END

        // FPS
        double currentTime = glfwGetTime();
        double delta = currentTime - previousTime;
        frameCount++;
        if (delta >= 1.0) {
            double fps = frameCount / delta;
            double ms = 1000.0 / fps;

            std::cout << "INFO::FPS -> " << fps << " (" << ms << " ms/frame)\n";

            frameCount = 0;
            previousTime = currentTime;
        }

        glfwSwapBuffers(wnd.window);
        glfwPollEvents();
    }
    return 0;
}
