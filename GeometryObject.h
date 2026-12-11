#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>


#include <string>
#include <iostream>
#include <vector>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

struct CubeObj {

	static std::vector <glm::vec3> vertices{
		glm::vec3(-0.5f, -0.5f, -0.5f),
		glm::vec3(-0.5f,  0.5f,	-0.5f),
		glm::vec3(0.5f,  0.5f,	-0.5f),
		glm::vec3(0.5f, -0.5f,	-0.5f),

		glm::vec3(-0.5f, -0.5f, 0.5f),
		glm::vec3(-0.5f,  0.5f,	0.5f),
		glm::vec3(0.5f,  0.5f,	0.5f),
		glm::vec3(0.5f, -0.5f,	0.5f)
	};

	static std::vector <glm::vec3>  indices{

		glm::vec3(0, 1, 2),   
		glm::vec3(0, 2, 3),

		glm::vec3(4, 7, 6),   
		glm::vec3(4, 6, 5),

		glm::vec3(0, 4, 5),   
		glm::vec3(0, 5, 1),

		glm::vec3(3, 2, 6),   
		glm::vec3(3, 6, 7),

		glm::vec3(0, 3, 7),   
		glm::vec3(0, 7, 4),

		glm::vec3(1, 5, 6),   
		glm::vec3(1, 6, 2)
	};

	static std::vector<glm::vec3> getVertices() {
		return vertices;
	}

	static std::vector<glm::vec3> getIndices() {
		return indices;
	}
};

enum GeometryType {
	Cube, 
	Sphere,
	ObjectFile,  // upload from .obj file 
	SelfCreation // create own geometry 
};

class GeometryObject {
private:
	unsigned int VAO, VBO, EBO;
	glm::mat4 model = glm::mat4(1.0f);
	glm::vec3 size;

	GeometryType _typeGeometry;

public:
	GeometryObject(GeometryType type, glm::vec3 size);


	unsigned int getData();  // return buffers with uploaded data	
};