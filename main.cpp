#include <iostream>

#include <string>
#include <fstream>
#include <sstream>


// for make window, key event
#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>


#include "shader.h"


const int WIDTH_WINDOW = 1920;
const int HEIGHT_WINDOW = 1200;

glm::vec3 cameraPos = glm::vec3(0.0f, 1.0f, 3.0f);
glm::vec3 cameraFront = glm::vec3(0.0f, 0.0f, -1.0f);
glm::vec3 cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);


double lastPosX;
double lastPosY;
bool isFirstOpenWindow = true;

double pitch = 0;
double yaw = 0;

float FOV = 45.0f;

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow* window);
void mouse_callback(GLFWwindow* window, double mouse_pos_x, double mouse_pos_y);
void scroll_callback(GLFWwindow* window, double scrollx, double scrolly);

glm::vec3 calculateNormal(glm::vec3 pointA, glm::vec3 pointB, glm::vec3 pointC);

// get world vertices coordinate
glm::vec3 getWorldVerticesCoor(glm::mat4 model, glm::vec3 vert);

glm::vec3 vertices[] = {
	glm::vec3(-0.5f, -0.5f, 0.0f),
	glm::vec3(-0.5f, 0.5f, 0.0f),
	glm::vec3(0.5f, -0.5f, 0.0f)
};


/// ----------- 

/// -----------



int main(void)
{
	// выбираем версию openGL 
	glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	// создаем окно 
	GLFWwindow* window = glfwCreateWindow(WIDTH_WINDOW, HEIGHT_WINDOW, "Project1", NULL, NULL);
	if (window == NULL) {
		std::cout << "Failed to create GLFW window" << std::endl;
		glfwTerminate();
		return -1;
	}

	glfwMakeContextCurrent(window);
	glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

	// если не зугрузился glad
	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
		std::cout << "Failed to initialize GLAD" << std::endl;
		return -1;
	}


	// скрываем мышку 
	glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
	glEnable(GL_DEPTH_TEST);


	unsigned int VBO, VAO;

	glGenBuffers(1, &VBO);
	glGenVertexArrays(1, &VAO);

	glBindVertexArray(VAO);

	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);


	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 3, (void*)0);
	glEnableVertexAttribArray(0);


	Shader shaderRectAngle("Resources/Objects/Shaders/v_rectangle.glsl", "Resources/Objects/Shaders/f_rectangle.glsl");



	/******************* ОСНОВНОЙ ЦИКЛ *******************/
	while (!glfwWindowShouldClose(window)) {
		glfwSwapInterval(1);
		processInput(window);


		glClearColor(42.f / 255, 42.f / 255, 42.f / 255, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		glfwSetCursorPosCallback(window, mouse_callback);
		glfwSetScrollCallback(window, scroll_callback);

		// draw only stroke of objects if press keyB
		if (glfwGetKey(window, GLFW_KEY_B) == GLFW_PRESS) {
			glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
			
		}
		else {
			glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
		}


		// VIEW
		glm::mat4 view = glm::lookAt(cameraPos, cameraPos + cameraFront, cameraUp);

		// PROJECTION	
		glm::mat4 projection = glm::mat4(1.0f);
		projection = glm::perspective(glm::radians(FOV), (float)WIDTH_WINDOW / HEIGHT_WINDOW, 0.1f, 100.0f);

		// MODEL
		glm::mat4 model = glm::mat4(1.0f);
		model = glm::rotate(model, glm::radians(float(50.f * glfwGetTime())), glm::vec3(0, 0, 0));


		shaderRectAngle.use();

		
		glUniformMatrix4fv(glGetUniformLocation(shaderRectAngle.getProgram(), "Model"), 1, GL_FALSE, glm::value_ptr(model));
		glUniformMatrix4fv(glGetUniformLocation(shaderRectAngle.getProgram(), "View"), 1, GL_FALSE, glm::value_ptr(view));
		glUniformMatrix4fv(glGetUniformLocation(shaderRectAngle.getProgram(), "Projection"), 1, GL_FALSE, glm::value_ptr(projection));

		glBindVertexArray(VAO);
		glDrawArrays(GL_TRIANGLES, 0, 3);

		glfwSwapBuffers(window);
		glfwPollEvents();
	}

	glfwTerminate();
	return 0;
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
	glViewport(0, 0, width, height);
}

void processInput(GLFWwindow* window)
{
	if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
		glfwSetWindowShouldClose(window, true);
	}
	float cameraSpeed = 0.05f;
	if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
		cameraPos -= glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed;
	}
	if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
		cameraPos += glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed;
	}
	if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
		cameraPos += cameraSpeed * cameraFront;
	}
	if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
		cameraPos -= cameraSpeed * cameraFront;
	}
}

void mouse_callback(GLFWwindow* window, double mouse_pos_x, double mouse_pos_y) {

	double sens = 0.03f;
	if (isFirstOpenWindow) {
		lastPosX = mouse_pos_x;
		lastPosY = mouse_pos_y;
		isFirstOpenWindow = false;
		return;
	}
	else {
		yaw += (mouse_pos_x - lastPosX) * sens;
		pitch += (lastPosY - mouse_pos_y) * sens;
		lastPosX = mouse_pos_x;
		lastPosY = mouse_pos_y;

		if (pitch > 89.0f) {
			pitch = 89.0f;
		}
		if (pitch < -89.0f) {
			pitch = -89.0f;
		}
	}

	float yawRad = glm::radians(yaw);
	float pitchRad = glm::radians(pitch);

	glm::vec3 direction = glm::vec3(glm::cos(yawRad) * glm::cos(pitchRad), glm::sin(pitchRad), glm::sin(yawRad) * glm::cos(pitchRad));
	cameraFront = glm::normalize(direction);

}

void scroll_callback(GLFWwindow* window, double scrollx, double scrolly) {
	FOV += -scrolly;

	if (FOV < 15.0f) {
		FOV = 15.0f;
	}
	if (FOV > 80.0f) {
		FOV = 80.0f;
	}
}

glm::vec3 calculateNormal(glm::vec3 pointA, glm::vec3 pointB, glm::vec3 pointC)
{
	glm::vec3 vectorA = pointA - pointB;
	glm::vec3 vectorB = pointC - pointB;

	return glm::normalize(glm::cross(vectorA, vectorB));

}

glm::vec3 getWorldVerticesCoor(glm::mat4 model, glm::vec3 vert)
{
	vert = glm::vec4(vert, 1.0f) * model;

	return vert;
}





