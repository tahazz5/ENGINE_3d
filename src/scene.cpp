#include "scene.h"
#include "renderer.h"
#include "camera.h"
#include "mesh.h"
#include <algorithm>

Scene::Scene() : m_clearColor(0.1f, 0.1f, 0.1f) {
}

Scene::~Scene() {
}

void Scene::Initialize() {
    m_camera = std::make_unique<Camera>(CameraType::PERSPECTIVE);
    m_camera->SetPosition(Vec3(0, 5, 10));
    m_camera->LookAt(Vec3(0, 0, 0));
    m_camera->SetPerspective(45.0f, 16.0f / 9.0f, 0.1f, 1000.0f);
    
    // Create a test scene
    auto cubeMesh = std::shared_ptr<Mesh>(Mesh::CreateCube(2.0f));
    auto cubeObject = AddObject(cubeMesh);
    cubeObject->position = Vec3(0, 0, 0);
    
    auto sphereMesh = std::shared_ptr<Mesh>(Mesh::CreateSphere(1.5f));
    auto sphereObject = AddObject(sphereMesh);
    sphereObject->position = Vec3(5, 0, 0);
    
    auto planeMesh = std::shared_ptr<Mesh>(Mesh::CreatePlane(20.0f, 20.0f));
    auto planeObject = AddObject(planeMesh);
    planeObject->position = Vec3(0, -3, 0);
}

void Scene::Update(float deltaTime) {
    // Update scene objects
    for (auto& object : m_objects) {
        object->rotation.y += 1.0f * deltaTime;
        object->UpdateTransform();
    }
    
    // Rotate camera around the scene
    float angle = deltaTime * 0.5f;
    m_camera->Rotate(Vec3(0, 1, 0), angle);
}

void Scene::Render(Renderer* renderer) {
    renderer->BeginFrame(m_clearColor);
    
    for (auto& object : m_objects) {
        if (object->mesh) {
            renderer->DrawMesh(object->mesh.get(), object->transform);
        }
    }
    
    renderer->EndFrame();
}

SceneObject* Scene::AddObject(std::shared_ptr<Mesh> mesh) {
    auto object = std::make_unique<SceneObject>();
    object->mesh = mesh;
    object->UpdateTransform();
    
    SceneObject* ptr = object.get();
    m_objects.push_back(std::move(object));
    return ptr;
}

void Scene::RemoveObject(SceneObject* object) {
    auto it = std::find_if(m_objects.begin(), m_objects.end(),
        [object](const std::unique_ptr<SceneObject>& obj) {
            return obj.get() == object;
        }
    );
    
    if (it != m_objects.end()) {
        m_objects.erase(it);
    }
}

void Scene::SetClearColor(const Vec3& color) {
    m_clearColor = color;
}
