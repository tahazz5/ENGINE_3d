#include "renderer.h"
#include "shader.h"
#include "mesh.h"
#include <GL/glew.h>
#include <GL/gl.h>
#include <iostream>

Renderer::Renderer() : m_viewMatrix(1.0f), m_projectionMatrix(1.0f), m_screenVAO(0) {
}

Renderer::~Renderer() {
    Shutdown();
}

bool Renderer::Initialize() {
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glFrontFace(GL_CCW);
    
    // Enable multisampling if available
    glEnable(GL_MULTISAMPLE);
    
    SetupDefaultShader();
    
    std::cout << "Renderer initialized successfully" << std::endl;
    return true;
}

void Renderer::Shutdown() {
    if (m_screenVAO) {
        glDeleteVertexArrays(1, &m_screenVAO);
    }
}

void Renderer::BeginFrame(const Vec3& clearColor) {
    glClearColor(clearColor.x, clearColor.y, clearColor.z, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Renderer::EndFrame() {
    // Swap buffers would happen here in a real implementation
}

void Renderer::DrawMesh(Mesh* mesh, const Mat4& transform, Shader* shader) {
    if (!mesh) return;
    
    if (!shader) {
        shader = m_defaultShader.get();
    }
    
    shader->Use();
    shader->SetUniformMat4("uModel", transform);
    shader->SetUniformMat4("uView", m_viewMatrix);
    shader->SetUniformMat4("uProjection", m_projectionMatrix);
    
    mesh->Draw();
}

void Renderer::SetViewProjectionMatrix(const Mat4& view, const Mat4& projection) {
    m_viewMatrix = view;
    m_projectionMatrix = projection;
}

void Renderer::SetupDefaultShader() {
    const char* vertexShader = R"(
        #version 330 core
        layout (location = 0) in vec3 aPosition;
        layout (location = 1) in vec3 aNormal;
        layout (location = 2) in vec3 aColor;
        
        uniform mat4 uModel;
        uniform mat4 uView;
        uniform mat4 uProjection;
        
        out vec3 vertexColor;
        out vec3 normal;
        out vec3 fragPos;
        
        void main() {
            fragPos = vec3(uModel * vec4(aPosition, 1.0));
            normal = mat3(transpose(inverse(uModel))) * aNormal;
            vertexColor = aColor;
            gl_Position = uProjection * uView * vec4(fragPos, 1.0);
        }
    )";
    
    const char* fragmentShader = R"(
        #version 330 core
        in vec3 vertexColor;
        in vec3 normal;
        in vec3 fragPos;
        
        out vec4 FragColor;
        
        void main() {
            vec3 norm = normalize(normal);
            vec3 lightDir = normalize(vec3(1.0, 1.0, 1.0));
            float diff = max(dot(norm, lightDir), 0.0);
            vec3 diffuse = diff * vertexColor;
            
            vec3 ambient = 0.3 * vertexColor;
            vec3 result = ambient + diffuse;
            
            FragColor = vec4(result, 1.0);
        }
    )";
    
    m_defaultShader = std::make_unique<Shader>();
    m_defaultShader->LoadFromString(vertexShader, fragmentShader);
}
