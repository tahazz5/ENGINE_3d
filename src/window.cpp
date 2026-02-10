#include "window.h"
#include <GLFW/glfw3.h>
#include <iostream>

// Static callback function for GLFW
static void glfw_error_callback(int error, const char* description) {
    std::cerr << "GLFW Error (" << error << "): " << description << std::endl;
}

Window::Window() 
    : m_width(0), m_height(0), m_isOpen(false), m_glfwWindow(nullptr) {
}

Window::~Window() {
    Destroy();
}

bool Window::Create(int width, int height, const std::string& title) {
    m_width = width;
    m_height = height;
    m_title = title;
    
    // Set GLFW error callback
    glfwSetErrorCallback(glfw_error_callback);
    
    // Initialize GLFW
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW" << std::endl;
        return false;
    }
    
    // Configure GLFW
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);
    
    // Create window
    m_glfwWindow = glfwCreateWindow(width, height, title.c_str(), nullptr, nullptr);
    if (!m_glfwWindow) {
        std::cerr << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return false;
    }
    
    // Make OpenGL context current
    glfwMakeContextCurrent(m_glfwWindow);
    
    // Enable vsync
    glfwSwapInterval(1);
    
    m_isOpen = true;
    std::cout << "Window created: " << title << " (" << width << "x" << height << ")" << std::endl;
    
    return true;
}

void Window::Destroy() {
    if (m_glfwWindow) {
        glfwDestroyWindow(m_glfwWindow);
        m_glfwWindow = nullptr;
    }
    glfwTerminate();
    m_isOpen = false;
}

void Window::Update() {
    glfwPollEvents();
    
    if (glfwWindowShouldClose(m_glfwWindow)) {
        m_isOpen = false;
    }
}

void Window::SwapBuffers() {
    if (m_glfwWindow) {
        glfwSwapBuffers(m_glfwWindow);
    }
}

bool Window::IsOpen() const {
    return m_isOpen && m_glfwWindow && !glfwWindowShouldClose(m_glfwWindow);
}

float Window::GetAspectRatio() const {
    return m_width > 0 ? (float)m_width / (float)m_height : 1.0f;
}
