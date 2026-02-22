#ifndef WINDOW_CLASS_H
#define WINDOW_CLASS_H

#include <GLFW/glfw3.h>
#include <array>

class OpenGLWindow {
    public:
        GLFWwindow *Window;
        std::array<GLuint, 4> ScreenSize;

        void CreateWindow(unsigned int Width, unsigned int Height, const char *Title, GLFWmonitor *Monitor, GLFWwindow *Share);
        void SetColor(GLfloat Red, GLfloat Green, GLfloat Blue, GLfloat Alpha);
        void SwapBuffers();
        void DestroyWindow();
};

#endif