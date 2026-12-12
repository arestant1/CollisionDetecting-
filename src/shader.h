#pragma once

#include <glad/glad.h> // include glad to get all the required OpenGL headers

#include <string>
#include <fstream>
#include <sstream>
#include <iostream>



class Shader {
public:
	unsigned int programID;
	Shader(const char* vertexPath, const char* fragmentPath);

	void use();
	void setFloat(const std::string& name, float value);
	void setInt(const std::string& name, int value);
	void setBool(const std::string& name, bool value);

	void setVec3(const std::string& name, float x, float y, float z);
	void setVec4(const std::string& name, float x, float y, float z, float w);


	unsigned int getProgram();
};