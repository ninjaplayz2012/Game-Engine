#ifndef WINDOW_CLASS_HPP
#define WINDOW_CLASS_HPP

#include <GLFW/glfw3.h>
#include <glad/glad.h>
#include <array>

class OpenGLWindow {
    public:
        GLFWwindow *Window;
        std::array<int, 4> ScreenSize;
        GLfloat Aspect;
        
        void CreateWindow(int Width, int Height, const char *Title, GLFWmonitor *Monitor, GLFWwindow *Share);
        void SetColor(GLfloat Red, GLfloat Green, GLfloat Blue, GLfloat Alpha);
        void ClearDepthBuffer();
        void SwapBuffers();
        void DestroyWindow();
        void LoadGlad();
        void WindowHint();
        void WindowHint(int Hint, int Value);
        void FrameBufferSizeCallback();
};

#endif