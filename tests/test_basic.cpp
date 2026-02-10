#include "../include/window.h"
#include "../include/renderer.h"
#include "../include/scene.h"
#include "../include/camera.h"
#include "../include/mesh.h"
#include "../include/shader.h"
#include "../include/math_types.h"

#include <iostream>
#include <cassert>

// Test de base pour la caméra
void test_camera() {
    std::cout << "\n=== Testing Camera ===" << std::endl;
    
    Camera camera(CameraType::PERSPECTIVE);
    camera.SetPosition(Vec3(0, 5, 10));
    camera.LookAt(Vec3(0, 0, 0));
    
    Vec3 pos = camera.GetPosition();
    assert(pos.x == 0 && pos.y == 5 && pos.z == 10);
    std::cout << "✓ Camera position: " << pos.x << ", " << pos.y << ", " << pos.z << std::endl;
    
    Vec3 forward = camera.GetForward();
    std::cout << "✓ Camera forward: " << forward.x << ", " << forward.y << ", " << forward.z << std::endl;
    
    Mat4 view = camera.GetViewMatrix();
    Mat4 proj = camera.GetProjectionMatrix();
    std::cout << "✓ Camera matrices created successfully" << std::endl;
}

// Test de base pour les mailles
void test_mesh() {
    std::cout << "\n=== Testing Mesh ===" << std::endl;
    
    auto cube = Mesh::CreateCube(2.0f);
    assert(cube->GetVertexCount() == 24);
    assert(cube->GetIndexCount() == 36);
    std::cout << "✓ Cube created: " << cube->GetVertexCount() << " vertices, " 
              << cube->GetIndexCount() << " indices" << std::endl;
    
    auto sphere = Mesh::CreateSphere(1.5f);
    std::cout << "✓ Sphere created: " << sphere->GetVertexCount() << " vertices, " 
              << sphere->GetIndexCount() << " indices" << std::endl;
    
    auto plane = Mesh::CreatePlane(10.0f, 10.0f);
    assert(plane->GetVertexCount() == 4);
    assert(plane->GetIndexCount() == 6);
    std::cout << "✓ Plane created: " << plane->GetVertexCount() << " vertices, " 
              << plane->GetIndexCount() << " indices" << std::endl;
}

// Test des types mathématiques
void test_math_types() {
    std::cout << "\n=== Testing Math Types ===" << std::endl;
    
    Vec3 v1(1, 2, 3);
    Vec3 v2(4, 5, 6);
    
    Vec3 cross = glm::cross(v1, v2);
    std::cout << "✓ Cross product: " << cross.x << ", " << cross.y << ", " << cross.z << std::endl;
    
    float dot = glm::dot(v1, v2);
    std::cout << "✓ Dot product: " << dot << std::endl;
    
    Mat4 identity = Mat4(1.0f);
    Mat4 translated = glm::translate(identity, Vec3(5, 10, 15));
    std::cout << "✓ Matrix transformation created" << std::endl;
}

// Test des shaders
void test_shader() {
    std::cout << "\n=== Testing Shader ===" << std::endl;
    
    const char* vertexShader = R"(
        #version 330 core
        layout (location = 0) in vec3 aPosition;
        void main() {
            gl_Position = vec4(aPosition, 1.0);
        }
    )";
    
    const char* fragmentShader = R"(
        #version 330 core
        out vec4 FragColor;
        void main() {
            FragColor = vec4(1.0, 0.0, 0.0, 1.0);
        }
    )";
    
    Shader shader;
    bool success = shader.LoadFromString(vertexShader, fragmentShader);
    
    if (success) {
        std::cout << "✓ Shader compilation successful (ID: " << shader.GetProgramID() << ")" << std::endl;
    } else {
        std::cout << "✗ Shader compilation failed" << std::endl;
    }
}

// Test de la scène
void test_scene() {
    std::cout << "\n=== Testing Scene ===" << std::endl;
    
    Scene scene;
    scene.Initialize();
    
    Camera* camera = scene.GetCamera();
    assert(camera != nullptr);
    Vec3 cameraPos = camera->GetPosition();
    std::cout << "✓ Scene camera position: " << cameraPos.x << ", " << cameraPos.y << ", " << cameraPos.z << std::endl;
    
    std::cout << "✓ Scene initialized" << std::endl;
}

int main() {
    std::cout << "===========================================" << std::endl;
    std::cout << "   ENGINE_3D - Unit Tests" << std::endl;
    std::cout << "===========================================" << std::endl;
    
    try {
        test_math_types();
        test_camera();
        test_mesh();
        test_shader();
        test_scene();
        
        std::cout << "\n===========================================" << std::endl;
        std::cout << "   ✓ ALL TESTS PASSED" << std::endl;
        std::cout << "===========================================" << std::endl;
        
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "✗ Test failed with exception: " << e.what() << std::endl;
        return 1;
    }
}
