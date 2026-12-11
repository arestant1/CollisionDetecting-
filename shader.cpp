#include "shader.h"

Shader::Shader(const char* vertexPath, const char* fragmentPath)
{
	std::string vertexCode;
	std::string fragmentCode;
	std::ifstream vShaderFile;
	std::ifstream fShaderFile;

	vShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
	fShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);

	try {
		vShaderFile.open(vertexPath);
		fShaderFile.open(fragmentPath);

		std::stringstream vShaderStream, fShaderStream;

		vShaderStream << vShaderFile.rdbuf();
		fShaderStream << fShaderFile.rdbuf();

		vShaderFile.close();
		fShaderFile.close();

		vertexCode = vShaderStream.str();
		fragmentCode = fShaderStream.str();
	}
	catch (std::ifstream::failure e) {
		std::cout << "failed to read shader from file" << std::endl;
	}

	const char* vertexShaderSource = vertexCode.c_str();
	const char* fragmentShaderSource = fragmentCode.c_str();


	// -------------------  vertex shader
	unsigned int vertexShader;
	vertexShader = glCreateShader(GL_VERTEX_SHADER);

	// прикрепляем шейдерный исходный код к объекту шейдера и компилируем шейдер
	glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
	glCompileShader(vertexShader);

	// проверка на увспешное создание вертексного шейдера 
	int sucessCreateVertexSheder;
	char infologVertexSheder[512];
	glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &sucessCreateVertexSheder);
	if (!sucessCreateVertexSheder) {
		glGetShaderInfoLog(vertexShader, 512, NULL, infologVertexSheder);
		std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infologVertexSheder << std::endl;
	}


	// ------------- fragmen shader
	unsigned int fragmenShader;
	fragmenShader = glCreateShader(GL_FRAGMENT_SHADER);

	// прикрепляем шейдерный исходный код к объекту шейдера и компилируем шейдер
	glShaderSource(fragmenShader, 1, &fragmentShaderSource, NULL);
	glCompileShader(fragmenShader);

	// проверка на увспешное создание фрагментарного шейдера 
	int sucessCreateFragmentSheder;
	char infologFragmentSheder[512];
	glGetShaderiv(fragmenShader, GL_COMPILE_STATUS, &sucessCreateFragmentSheder);
	if (!sucessCreateFragmentSheder) {
		glGetShaderInfoLog(fragmenShader, 512, NULL, infologFragmentSheder);
		std::cout << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n" << infologFragmentSheder << std::endl;
	}



	// ---------------- linking shaders 

	programID = glCreateProgram();
	glAttachShader(programID, vertexShader);
	glAttachShader(programID, fragmenShader);

	glLinkProgram(programID);

	// проверка на успшное выполнение линковки 
	int success;
	char infolog[512];
	glGetProgramiv(programID, GL_LINK_STATUS, &success);
	if (!success) {
		glGetProgramInfoLog(programID, 512, NULL, infolog);
		std::cout << "failed to link shaders" << infolog << std::endl;
	}


	// удаляем созданные шейдеры 
	glDeleteShader(vertexShader);
	glDeleteShader(fragmenShader);
}

void Shader::use()
{
	glUseProgram(programID);
}

void Shader::setFloat(const std::string& name, float value)
{
	glUniform1f(glGetUniformLocation(programID, name.c_str()), value);
}

void Shader::setInt(const std::string& name, int value)
{
	glUniform1i(glGetUniformLocation(programID, name.c_str()), value);
}

void Shader::setBool(const std::string& name, bool value)
{
	glUniform1i(glGetUniformLocation(programID, name.c_str()), (int)value);
}

void Shader::setVec3(const std::string& name, float x, float y, float z)
{
	glUniform3f(glGetUniformLocation(programID, name.c_str()), x, y, z);
}

void Shader::setVec4(const std::string& name, float x, float y, float z, float w)
{
	glUniform4f(glGetUniformLocation(programID, name.c_str()), x, y, z, w);
}


unsigned int Shader::getProgram()
{
	return programID;
}
