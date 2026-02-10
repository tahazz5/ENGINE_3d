#include "mesh.h"
#include <GL/glew.h>
#include <GL/gl.h>
#include <iostream>
#include <cmath>

Mesh::Mesh() : m_VAO(0), m_VBO(0), m_EBO(0) {
}

Mesh::~Mesh() {
    if (m_VAO) glDeleteVertexArrays(1, &m_VAO);
    if (m_VBO) glDeleteBuffers(1, &m_VBO);
    if (m_EBO) glDeleteBuffers(1, &m_EBO);
}

void Mesh::SetVertices(const std::vector<Vertex>& vertices) {
    m_vertices = vertices;
    SetupMesh();
}

void Mesh::SetIndices(const std::vector<unsigned int>& indices) {
    m_indices = indices;
    SetupMesh();
}

void Mesh::ComputeNormals() {
    for (auto& vertex : m_vertices) {
        vertex.normal = Vec3(0, 0, 0);
    }
    
    for (size_t i = 0; i < m_indices.size(); i += 3) {
        unsigned int idx0 = m_indices[i];
        unsigned int idx1 = m_indices[i + 1];
        unsigned int idx2 = m_indices[i + 2];
        
        Vec3 v0 = m_vertices[idx0].position;
        Vec3 v1 = m_vertices[idx1].position;
        Vec3 v2 = m_vertices[idx2].position;
        
        Vec3 normal = glm::normalize(glm::cross(v1 - v0, v2 - v0));
        
        m_vertices[idx0].normal += normal;
        m_vertices[idx1].normal += normal;
        m_vertices[idx2].normal += normal;
    }
    
    for (auto& vertex : m_vertices) {
        vertex.normal = glm::normalize(vertex.normal);
    }
}

void Mesh::Draw() const {
    if (m_VAO) {
        glBindVertexArray(m_VAO);
        if (!m_indices.empty()) {
            glDrawElements(GL_TRIANGLES, m_indices.size(), GL_UNSIGNED_INT, nullptr);
        } else {
            glDrawArrays(GL_TRIANGLES, 0, m_vertices.size());
        }
    }
}

void Mesh::SetupMesh() {
    if (!m_VAO) {
        glGenVertexArrays(1, &m_VAO);
        glGenBuffers(1, &m_VBO);
        glGenBuffers(1, &m_EBO);
    }
    
    glBindVertexArray(m_VAO);
    
    glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
    glBufferData(GL_ARRAY_BUFFER, m_vertices.size() * sizeof(Vertex), m_vertices.data(), GL_DYNAMIC_DRAW);
    
    if (!m_indices.empty()) {
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_EBO);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, m_indices.size() * sizeof(unsigned int), m_indices.data(), GL_DYNAMIC_DRAW);
    }
    
    // Position
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, position));
    glEnableVertexAttribArray(0);
    
    // Normal
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, normal));
    glEnableVertexAttribArray(1);
    
    // Color
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, color));
    glEnableVertexAttribArray(2);
}

std::unique_ptr<Mesh> Mesh::CreateCube(float size) {
    auto mesh = std::make_unique<Mesh>();
    
    float s = size / 2.0f;
    std::vector<Vertex> vertices = {
        // Front face
        {{-s, -s, s}, {0, 0, 1}, {1, 0, 0}},
        {{s, -s, s}, {0, 0, 1}, {1, 0, 0}},
        {{s, s, s}, {0, 0, 1}, {1, 0, 0}},
        {{-s, s, s}, {0, 0, 1}, {1, 0, 0}},
        // Back face
        {{s, -s, -s}, {0, 0, -1}, {0, 1, 0}},
        {{-s, -s, -s}, {0, 0, -1}, {0, 1, 0}},
        {{-s, s, -s}, {0, 0, -1}, {0, 1, 0}},
        {{s, s, -s}, {0, 0, -1}, {0, 1, 0}},
        // Top face
        {{-s, s, s}, {0, 1, 0}, {0, 0, 1}},
        {{s, s, s}, {0, 1, 0}, {0, 0, 1}},
        {{s, s, -s}, {0, 1, 0}, {0, 0, 1}},
        {{-s, s, -s}, {0, 1, 0}, {0, 0, 1}},
        // Bottom face
        {{-s, -s, -s}, {0, -1, 0}, {1, 1, 0}},
        {{s, -s, -s}, {0, -1, 0}, {1, 1, 0}},
        {{s, -s, s}, {0, -1, 0}, {1, 1, 0}},
        {{-s, -s, s}, {0, -1, 0}, {1, 1, 0}},
        // Right face
        {{s, -s, s}, {1, 0, 0}, {1, 0, 1}},
        {{s, -s, -s}, {1, 0, 0}, {1, 0, 1}},
        {{s, s, -s}, {1, 0, 0}, {1, 0, 1}},
        {{s, s, s}, {1, 0, 0}, {1, 0, 1}},
        // Left face
        {{-s, -s, -s}, {-1, 0, 0}, {0, 1, 1}},
        {{-s, -s, s}, {-1, 0, 0}, {0, 1, 1}},
        {{-s, s, s}, {-1, 0, 0}, {0, 1, 1}},
        {{-s, s, -s}, {-1, 0, 0}, {0, 1, 1}},
    };
    
    std::vector<unsigned int> indices = {
        0, 1, 2, 0, 2, 3,       // Front
        4, 5, 6, 4, 6, 7,       // Back
        8, 9, 10, 8, 10, 11,    // Top
        12, 13, 14, 12, 14, 15, // Bottom
        16, 17, 18, 16, 18, 19, // Right
        20, 21, 22, 20, 22, 23  // Left
    };
    
    mesh->SetVertices(vertices);
    mesh->SetIndices(indices);
    return mesh;
}

std::unique_ptr<Mesh> Mesh::CreateSphere(float radius, int segments, int rings) {
    auto mesh = std::make_unique<Mesh>();
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;
    
    const float PI = 3.14159265359f;
    
    for (int i = 0; i <= rings; ++i) {
        float theta = i * PI / rings;
        float sinTheta = std::sin(theta);
        float cosTheta = std::cos(theta);
        
        for (int j = 0; j <= segments; ++j) {
            float phi = j * 2.0f * PI / segments;
            float sinPhi = std::sin(phi);
            float cosPhi = std::cos(phi);
            
            Vec3 position = Vec3(
                radius * sinTheta * cosPhi,
                radius * cosTheta,
                radius * sinTheta * sinPhi
            );
            
            Vertex vertex;
            vertex.position = position;
            vertex.normal = glm::normalize(position);
            vertex.color = Vec3(0.5f + 0.5f * vertex.normal);
            
            vertices.push_back(vertex);
        }
    }
    
    for (int i = 0; i < rings; ++i) {
        for (int j = 0; j < segments; ++j) {
            int first = i * (segments + 1) + j;
            int second = first + segments + 1;
            
            indices.push_back(first);
            indices.push_back(second);
            indices.push_back(first + 1);
            
            indices.push_back(second);
            indices.push_back(second + 1);
            indices.push_back(first + 1);
        }
    }
    
    mesh->SetVertices(vertices);
    mesh->SetIndices(indices);
    return mesh;
}

std::unique_ptr<Mesh> Mesh::CreatePlane(float width, float height) {
    auto mesh = std::make_unique<Mesh>();
    
    float w = width / 2.0f;
    float h = height / 2.0f;
    
    std::vector<Vertex> vertices = {
        {{-w, 0, -h}, {0, 1, 0}, {1, 1, 1}},
        {{w, 0, -h}, {0, 1, 0}, {1, 1, 1}},
        {{w, 0, h}, {0, 1, 0}, {1, 1, 1}},
        {{-w, 0, h}, {0, 1, 0}, {1, 1, 1}},
    };
    
    std::vector<unsigned int> indices = {0, 1, 2, 0, 2, 3};
    
    mesh->SetVertices(vertices);
    mesh->SetIndices(indices);
    return mesh;
}
