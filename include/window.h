#ifndef WINDOW_H
#define WINDOW_H

#include <string>

class GLFWwindow;

class Window {
public:
    Window();
    ~Window();
    
    bool Create(int width, int height, const std::string& title);
    void Destroy();
    void Update();
    bool IsOpen() const;
    
    void SwapBuffers();
    
    int GetWidth() const { return m_width; }
    int GetHeight() const { return m_height; }
    float GetAspectRatio() const;
    
    GLFWwindow* GetGLFWWindow() { return m_glfwWindow; }
    
private:
    int m_width;
    int m_height;
    std::string m_title;
    bool m_isOpen;
    
    GLFWwindow* m_glfwWindow;
};

#endif // WINDOW_H
