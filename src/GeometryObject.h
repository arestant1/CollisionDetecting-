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

	static std::vector <glm::vec3> vertices;

	static std::vector <glm::vec3>  indices;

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