#include "GeometryObject.h"


std::vector <glm::vec3> CubeObj::vertices = {
	glm::vec3(-0.5f, -0.5f, -0.5f),
		glm::vec3(-0.5f,  0.5f,	-0.5f),
		glm::vec3(0.5f,  0.5f,	-0.5f),
		glm::vec3(0.5f, -0.5f,	-0.5f),

		glm::vec3(-0.5f, -0.5f, 0.5f),
		glm::vec3(-0.5f,  0.5f,	0.5f),
		glm::vec3(0.5f,  0.5f,	0.5f),
		glm::vec3(0.5f, -0.5f,	0.5f)
};

std::vector <glm::vec3> CubeObj::indices = {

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

GeometryObject::GeometryObject(GeometryType type, glm::vec3 size)
{
	std::vector <glm::vec3> vertices, indices;

	if (type == GeometryType::Cube) {
		vertices = CubeObj::getVertices();

		std::cout << "First vertex cube object - " << vertices[1].x << " " << vertices[1].y << " " << vertices[1].z << "\n";
		indices = CubeObj::getIndices();
	}

	glGenBuffers(1, &VBO);
	glGenBuffers(1, &EBO);

	glGenVertexArrays(1, &VAO);
	glBindVertexArray(VAO);

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), &indices.front(), GL_DYNAMIC_DRAW);

	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), &vertices.front(), GL_DYNAMIC_DRAW);


	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec3), (void*)0);
	glEnableVertexAttribArray(0);

	std::cout << "OBJECTS::CUBE_OBJECT_DATA::LOADED_INTO_BUFFER \n";
}
