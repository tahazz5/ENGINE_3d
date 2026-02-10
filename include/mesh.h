#ifndef MESH_H
#define MESH_H

#include "math_types.h"
#include <vector>
#include <memory>

struct Vertex {
    Vec3 position;
    Vec3 normal;
    Vec3 color;
};

class Mesh {
public:
    Mesh();
    ~Mesh();
    
    void SetVertices(const std::vector<Vertex>& vertices);
    void SetIndices(const std::vector<unsigned int>& indices);
    void ComputeNormals();
    
    void Draw() const;
    
    size_t GetVertexCount() const { return m_vertices.size(); }
    size_t GetIndexCount() const { return m_indices.size(); }
    
    static std::unique_ptr<Mesh> CreateCube(float size = 1.0f);
    static std::unique_ptr<Mesh> CreateSphere(float radius = 1.0f, int segments = 32, int rings = 16);
    static std::unique_ptr<Mesh> CreatePlane(float width = 1.0f, float height = 1.0f);
    
private:
    std::vector<Vertex> m_vertices;
    std::vector<unsigned int> m_indices;
    
    unsigned int m_VAO; // Vertex Array Object
    unsigned int m_VBO; // Vertex Buffer Object
    unsigned int m_EBO; // Element Buffer Object
    
    void SetupMesh();
};

#endif // MESH_H
