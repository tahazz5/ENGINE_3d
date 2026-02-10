#ifndef SCENE_H
#define SCENE_H

#include "math_types.h"
#include <memory>
#include <vector>

class Mesh;
class Camera;
class Shader;

struct SceneObject {
    std::shared_ptr<Mesh> mesh;
    Mat4 transform;
    Vec3 position;
    Vec3 rotation;
    Vec3 scale;
    
    SceneObject() : transform(1.0f), position(0), rotation(0), scale(1) {}
    
    void UpdateTransform() {
        transform = glm::mat4(1.0f);
        transform = glm::translate(transform, position);
        transform = glm::rotate(transform, rotation.x, Vec3(1, 0, 0));
        transform = glm::rotate(transform, rotation.y, Vec3(0, 1, 0));
        transform = glm::rotate(transform, rotation.z, Vec3(0, 0, 1));
        transform = glm::scale(transform, scale);
    }
};

class Scene {
public:
    Scene();
    ~Scene();
    
    void Initialize();
    void Update(float deltaTime);
    void Render(class Renderer* renderer);
    
    SceneObject* AddObject(std::shared_ptr<Mesh> mesh);
    void RemoveObject(SceneObject* object);
    Camera* GetCamera() { return m_camera.get(); }
    
    void SetClearColor(const Vec3& color);
    
private:
    std::vector<std::unique_ptr<SceneObject>> m_objects;
    std::unique_ptr<Camera> m_camera;
    Vec3 m_clearColor;
};

#endif // SCENE_H
