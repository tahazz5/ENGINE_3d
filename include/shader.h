#ifndef SHADER_H
#define SHADER_H

#include "math_types.h"
#include <string>
#include <memory>

class Shader {
public:
    Shader();
    ~Shader();
    
    bool LoadFromFile(const std::string& vertexPath, const std::string& fragmentPath);
    bool LoadFromString(const std::string& vertexSource, const std::string& fragmentSource);
    
    void Use() const;
    void SetUniformMat4(const std::string& name, const Mat4& mat) const;
    void SetUniformVec3(const std::string& name, const Vec3& vec) const;
    void SetUniformFloat(const std::string& name, float value) const;
    void SetUniformInt(const std::string& name, int value) const;
    
    unsigned int GetProgramID() const { return m_programID; }
    
private:
    unsigned int m_programID;
    unsigned int m_vertexShaderID;
    unsigned int m_fragmentShaderID;
    
    unsigned int CompileShader(const std::string& source, unsigned int type);
    bool LinkProgram();
    std::string ReadFile(const std::string& filePath);
};

#endif // SHADER_H
