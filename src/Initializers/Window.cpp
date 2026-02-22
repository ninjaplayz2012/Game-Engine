#include "Headers/Window.h"

void OpenGLWindow::CreateWindow(unsigned int Width, unsigned int Height, const char *Title, GLFWmonitor *Monitor, GLFWwindow *Share) {
    Window = glfwCreateWindow(Width, Height, Title, Monitor, Share);
    ScreenSize = {0, 0, Width, Height};

    glfwMakeContextCurrent(Window);
}

void OpenGLWindow::SetColor(GLfloat Red, GLfloat Green, GLfloat Blue, GLfloat Alpha) {
    glClearColor(Red, Green, Blue, Alpha);
    glClear(GL_COLOR_BUFFER_BIT);
}

void OpenGLWindow::SwapBuffers() {
    glfwSwapBuffers(Window);
}

void OpenGLWindow::DestroyWindow() {
    glfwDestroyWindow(Window);
}