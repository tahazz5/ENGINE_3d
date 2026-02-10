#ifndef CAMERA_H
#define CAMERA_H

#include "math_types.h"

enum class CameraType {
    PERSPECTIVE,
    ORTHOGRAPHIC
};

class Camera {
public:
    Camera(CameraType type = CameraType::PERSPECTIVE);
    ~Camera();
    
    void SetPosition(const Vec3& position);
    void SetRotation(const Vec3& rotation);
    void LookAt(const Vec3& target, const Vec3& up = Vec3(0, 1, 0));
    
    void SetPerspective(float fov, float aspect, float near, float far);
    void SetOrthographic(float left, float right, float bottom, float top, float near, float far);
    
    Mat4 GetViewMatrix() const;
    Mat4 GetProjectionMatrix() const;
    
    Vec3 GetPosition() const { return m_position; }
    Vec3 GetRotation() const { return m_rotation; }
    Vec3 GetForward() const { return m_forward; }
    Vec3 GetRight() const { return m_right; }
    Vec3 GetUp() const { return m_up; }
    
    void Move(const Vec3& direction, float speed);
    void Rotate(const Vec3& axis, float angle);
    
private:
    Vec3 m_position;
    Vec3 m_rotation;
    Vec3 m_forward;
    Vec3 m_right;
    Vec3 m_up;
    
    CameraType m_type;
    
    // Perspective parameters
    float m_fov;
    float m_aspect;
    float m_near;
    float m_far;
    
    // Orthographic parameters
    float m_orthoLeft, m_orthoRight;
    float m_orthoBottom, m_orthoTop;
    float m_orthoNear, m_orthoFar;
    
    void UpdateVectors();
};

#endif // CAMERA_H
