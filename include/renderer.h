#ifndef RENDERER_H
#define RENDERER_H

#include "math_types.h"
#include "shader.h"
#include <memory>
#include <vector>

class Mesh;
class Camera;

class Renderer {
public:
    Renderer();
    ~Renderer();
    
    bool Initialize();
    void Shutdown();
    
    void BeginFrame(const Vec3& clearColor = Vec3(0.1f, 0.1f, 0.1f));
    void EndFrame();
    
    void DrawMesh(Mesh* mesh, const Mat4& transform, Shader* shader = nullptr);
    void SetViewProjectionMatrix(const Mat4& view, const Mat4& projection);
    
    Shader* GetDefaultShader() { return m_defaultShader.get(); }
    
private:
    std::unique_ptr<Shader> m_defaultShader;
    Mat4 m_viewMatrix;
    Mat4 m_projectionMatrix;
    unsigned int m_screenVAO;
    
    void SetupDefaultShader();
};

#endif // RENDERER_H
