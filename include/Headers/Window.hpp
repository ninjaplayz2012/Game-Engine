#ifndef WINDOW_CLASS_HPP
#define WINDOW_CLASS_HPP

#include <GLFW/glfw3.h>
#include <glad/glad.h>
#include <array>

class OpenGLWindow {
    public:
        GLFWwindow *Window;
        std::array<GLuint, 4> ScreenSize;
        GLfloat Aspect;
        
        void CreateWindow(unsigned int Width, unsigned int Height, const char *Title, GLFWmonitor *Monitor, GLFWwindow *Share);
        void SetColor(GLfloat Red, GLfloat Green, GLfloat Blue, GLfloat Alpha);
        void SwapBuffers();
        void DestroyWindow();
        void LoadGlad();
        void WindowHint();
        void WindowHint(int Hint, int Value);
};

#endif