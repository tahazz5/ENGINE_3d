#ifndef ENGINE_H
#define ENGINE_H

#include <memory>

class Window;
class Renderer;
class Scene;

class Engine {
public:
    Engine();
    ~Engine();
    
    bool Initialize(int width, int height, const char* title);
    void Run();
    void Shutdown();
    
    bool IsRunning() const;
    void SetRunning(bool running);
    
private:
    std::unique_ptr<Window> m_window;
    std::unique_ptr<Renderer> m_renderer;
    std::unique_ptr<Scene> m_scene;
    bool m_isRunning;
    
    void Update(float deltaTime);
    void Render();
};

#endif // ENGINE_H
