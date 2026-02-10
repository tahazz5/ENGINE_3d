#include "shader.h"
#include <GL/glew.h>
#include <GL/gl.h>
#include <fstream>
#include <sstream>
#include <iostream>

Shader::Shader() 
    : m_programID(0), m_vertexShaderID(0), m_fragmentShaderID(0) {
}

Shader::~Shader() {
    if (m_programID) {
        glDeleteProgram(m_programID);
    }
}

bool Shader::LoadFromFile(const std::string& vertexPath, const std::string& fragmentPath) {
    std::string vertexSource = ReadFile(vertexPath);
    std::string fragmentSource = ReadFile(fragmentPath);
    
    return LoadFromString(vertexSource, fragmentSource);
}

bool Shader::LoadFromString(const std::string& vertexSource, const std::string& fragmentSource) {
    m_vertexShaderID = CompileShader(vertexSource, GL_VERTEX_SHADER);
    if (!m_vertexShaderID) {
        return false;
    }
    
    m_fragmentShaderID = CompileShader(fragmentSource, GL_FRAGMENT_SHADER);
    if (!m_fragmentShaderID) {
        glDeleteShader(m_vertexShaderID);
        return false;
    }
    
    return LinkProgram();
}

unsigned int Shader::CompileShader(const std::string& source, unsigned int type) {
    unsigned int id = glCreateShader(type);
    const char* src = source.c_str();
    glShaderSource(id, 1, &src, nullptr);
    glCompileShader(id);
    
    int result;
    glGetShaderiv(id, GL_COMPILE_STATUS, &result);
    
    if (!result) {
        int length;
        glGetShaderiv(id, GL_INFO_LOG_LENGTH, &length);
        char* message = new char[length];
        glGetShaderInfoLog(id, length, &length, message);
        
        std::string shaderType = (type == GL_VERTEX_SHADER) ? "Vertex" : "Fragment";
        std::cerr << shaderType << " shader compilation failed: " << message << std::endl;
        
        delete[] message;
        glDeleteShader(id);
        return 0;
    }
    
    return id;
}

bool Shader::LinkProgram() {
    m_programID = glCreateProgram();
    glAttachShader(m_programID, m_vertexShaderID);
    glAttachShader(m_programID, m_fragmentShaderID);
    glLinkProgram(m_programID);
    
    int result;
    glGetProgramiv(m_programID, GL_LINK_STATUS, &result);
    
    if (!result) {
        int length;
        glGetProgramiv(m_programID, GL_INFO_LOG_LENGTH, &length);
        char* message = new char[length];
        glGetProgramInfoLog(m_programID, length, &length, message);
        
        std::cerr << "Shader program linking failed: " << message << std::endl;
        
        delete[] message;
        glDeleteProgram(m_programID);
        m_programID = 0;
        return false;
    }
    
    glDeleteShader(m_vertexShaderID);
    glDeleteShader(m_fragmentShaderID);
    
    return true;
}

void Shader::Use() const {
    glUseProgram(m_programID);
}

void Shader::SetUniformMat4(const std::string& name, const Mat4& mat) const {
    int location = glGetUniformLocation(m_programID, name.c_str());
    glUniformMatrix4fv(location, 1, GL_FALSE, glm::value_ptr(mat));
}

void Shader::SetUniformVec3(const std::string& name, const Vec3& vec) const {
    int location = glGetUniformLocation(m_programID, name.c_str());
    glUniform3f(location, vec.x, vec.y, vec.z);
}

void Shader::SetUniformFloat(const std::string& name, float value) const {
    int location = glGetUniformLocation(m_programID, name.c_str());
    glUniform1f(location, value);
}

void Shader::SetUniformInt(const std::string& name, int value) const {
    int location = glGetUniformLocation(m_programID, name.c_str());
    glUniform1i(location, value);
}

std::string Shader::ReadFile(const std::string& filePath) {
    std::ifstream file(filePath);
    
    if (!file.is_open()) {
        std::cerr << "Failed to open shader file: " << filePath << std::endl;
        return "";
    }
    
    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}
