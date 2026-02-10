#include "camera.h"
#include <glm/gtc/quaternion.hpp>

Camera::Camera(CameraType type)
    : m_position(0, 0, 5),
      m_rotation(0, 0, 0),
      m_forward(0, 0, -1),
      m_right(1, 0, 0),
      m_up(0, 1, 0),
      m_type(type),
      m_fov(45.0f),
      m_aspect(16.0f / 9.0f),
      m_near(0.1f),
      m_far(1000.0f),
      m_orthoLeft(-10),
      m_orthoRight(10),
      m_orthoBottom(-10),
      m_orthoTop(10),
      m_orthoNear(0.1f),
      m_orthoFar(1000.0f) {
}

Camera::~Camera() {
}

void Camera::SetPosition(const Vec3& position) {
    m_position = position;
}

void Camera::SetRotation(const Vec3& rotation) {
    m_rotation = rotation;
    UpdateVectors();
}

void Camera::LookAt(const Vec3& target, const Vec3& up) {
    m_forward = glm::normalize(target - m_position);
    m_right = glm::normalize(glm::cross(m_forward, up));
    m_up = glm::normalize(glm::cross(m_right, m_forward));
}

void Camera::SetPerspective(float fov, float aspect, float near, float far) {
    m_fov = fov;
    m_aspect = aspect;
    m_near = near;
    m_far = far;
}

void Camera::SetOrthographic(float left, float right, float bottom, float top, float near, float far) {
    m_orthoLeft = left;
    m_orthoRight = right;
    m_orthoBottom = bottom;
    m_orthoTop = top;
    m_orthoNear = near;
    m_orthoFar = far;
}

Mat4 Camera::GetViewMatrix() const {
    return glm::lookAt(m_position, m_position + m_forward, m_up);
}

Mat4 Camera::GetProjectionMatrix() const {
    if (m_type == CameraType::PERSPECTIVE) {
        return glm::perspective(glm::radians(m_fov), m_aspect, m_near, m_far);
    } else {
        return glm::ortho(m_orthoLeft, m_orthoRight, m_orthoBottom, m_orthoTop, m_orthoNear, m_orthoFar);
    }
}

void Camera::Move(const Vec3& direction, float speed) {
    m_position += m_right * direction.x * speed;
    m_position += m_up * direction.y * speed;
    m_position += m_forward * direction.z * speed;
}

void Camera::Rotate(const Vec3& axis, float angle) {
    Quat rotation = glm::angleAxis(angle, axis);
    m_forward = rotation * m_forward;
    m_right = rotation * m_right;
    m_up = rotation * m_up;
}

void Camera::UpdateVectors() {
    Quat qX = glm::angleAxis(m_rotation.x, Vec3(1, 0, 0));
    Quat qY = glm::angleAxis(m_rotation.y, Vec3(0, 1, 0));
    Quat qZ = glm::angleAxis(m_rotation.z, Vec3(0, 0, 1));
    Quat q = qZ * qY * qX;
    
    // Transform vectors using quaternion multiplication
    m_forward = q * Vec3(0, 0, -1);
    m_right = q * Vec3(1, 0, 0);
    m_up = q * Vec3(0, 1, 0);
}
