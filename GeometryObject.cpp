#include "GeometryObject.h"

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
