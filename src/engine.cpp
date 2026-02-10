#include "engine.h"
#include "window.h"
#include "renderer.h"
#include "scene.h"
#include "camera.h"
#include <chrono>
#include <thread>
#include <iostream>
#include <GL/glew.h>

Engine::Engine() : m_isRunning(false) {
}

Engine::~Engine() {
    Shutdown();
}

bool Engine::Initialize(int width, int height, const char* title) {
    m_window = std::make_unique<Window>();
    if (!m_window->Create(width, height, title)) {
        std::cerr << "Failed to create window" << std::endl;
        return false;
    }
    
    // Initialize GLEW after OpenGL context is created
    glewExperimental = GL_TRUE;
    GLenum glewErr = glewInit();
    if (glewErr != GLEW_OK) {
        std::cerr << "GLEW initialization failed: " << glewGetErrorString(glewErr) << std::endl;
        return false;
    }
    
    std::cout << "OpenGL Version: " << glGetString(GL_VERSION) << std::endl;
    std::cout << "GLSL Version: " << glGetString(GL_SHADING_LANGUAGE_VERSION) << std::endl;
    
    m_renderer = std::make_unique<Renderer>();
    if (!m_renderer->Initialize()) {
        std::cerr << "Failed to initialize renderer" << std::endl;
        return false;
    }
    
    m_scene = std::make_unique<Scene>();
    m_scene->Initialize();
    
    m_isRunning = true;
    return true;
}

void Engine::Run() {
    auto lastTime = std::chrono::high_resolution_clock::now();
    
    while (m_isRunning && m_window->IsOpen()) {
        auto currentTime = std::chrono::high_resolution_clock::now();
        float deltaTime = std::chrono::duration<float>(currentTime - lastTime).count();
        lastTime = currentTime;
        
        m_window->Update();
        Update(deltaTime);
        Render();
        
        // Cap frame rate at 60 FPS
        if (deltaTime < 1.0f / 60.0f) {
            auto sleepTime = std::chrono::microseconds(
                (int)(1000000.0f / 60.0f - deltaTime * 1000000.0f)
            );
            std::this_thread::sleep_for(sleepTime);
        }
    }
    
    Shutdown();
}

void Engine::Update(float deltaTime) {
    if (m_scene) {
        m_scene->Update(deltaTime);
    }
}

void Engine::Render() {
    if (m_renderer && m_scene) {
        m_renderer->BeginFrame();
        
        // Set camera matrices
        auto camera = m_scene->GetCamera();
        m_renderer->SetViewProjectionMatrix(
            camera->GetViewMatrix(),
            camera->GetProjectionMatrix()
        );
        
        m_scene->Render(m_renderer.get());
        m_renderer->EndFrame();
        
        // Swap buffers for display
        m_window->SwapBuffers();
    }
}

void Engine::Shutdown() {
    if (m_renderer) {
        m_renderer->Shutdown();
    }
    if (m_window) {
        m_window->Destroy();
    }
    m_isRunning = false;
}

bool Engine::IsRunning() const {
    return m_isRunning;
}

void Engine::SetRunning(bool running) {
    m_isRunning = running;
}
