#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtx/rotate_vector.hpp>
#include <glm/gtx/vector_angle.hpp>



// NOTES: The Cherno Camera Video
/*
	Cameras actually change the whole screen e.g changing the scale of all object in the screen
	or changing the transform. Cameras don't exist in reality.
*/


class Camera {
	public:
		Camera(int w, int h, GLuint program);

		void SetFOV(float val) { FOV = (float)val; }
		void SetNearPlane(float val) { nearPlane = (float)val; }
		void SetFarPlane(float val) { farPlane = (float)val; }
		void SetPosition(const glm::vec3& val) { position = val; }
		glm::vec3 GetPosition() { return position; }

		void Input(GLFWwindow* window);
		void UpdateUniformMatrix4fv(GLuint program, const char* name, glm::mat4& uniform, bool reset);
		void Update(GLuint program, int w, int h);
	
	private:
		// window info
		int width;
		int height;

		// for Proj/Pers Matrix
		glm::mat4 projMatrix = glm::mat4(1.f);
		float FOV = 45.f;
		float nearPlane = 0.1f;
		float farPlane = 1000.f;
		glm::vec3 Up = glm::vec3(0.0f, 1.0f, 0.0f);

		// for View Matrix
		glm::mat4 viewMatrix = glm::mat4(1.f);
		glm::vec3 position = glm::vec3(0.f, 0.f, 3.f);
		glm::vec3 orientation = glm::vec3(0.f, 0.f, -1.f);

		// Input shit
		float speed = 0.00001f;
		float mouseX = 0.f;
		float mouseY = 0.f;
		float sensitivity = 100.f;
		bool firstClick = false;
};
