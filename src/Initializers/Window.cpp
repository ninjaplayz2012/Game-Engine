#include "Headers/Window.hpp"

void OpenGLWindow::CreateWindow(int Width, int Height, const char *Title, GLFWmonitor *Monitor, GLFWwindow *Share) {
    Window = glfwCreateWindow(Width, Height, Title, Monitor, Share);
    ScreenSize = {0, 0, Width, Height};
    Aspect = Width / (double)Height;
    
    glfwMakeContextCurrent(Window);
}

void OpenGLWindow::SetColor(GLfloat Red, GLfloat Green, GLfloat Blue, GLfloat Alpha) {
    glClearColor(Red, Green, Blue, Alpha);
    glClear(GL_COLOR_BUFFER_BIT);
}

void OpenGLWindow::ClearDepthBuffer() {
    glClear(GL_DEPTH_BUFFER_BIT);
}

void OpenGLWindow::SwapBuffers() {
    int FrameWidth, FrameHeight;
    glfwGetFramebufferSize(Window, &FrameWidth, &FrameHeight);
    
    ScreenSize[2] = FrameWidth;
    ScreenSize[3] = FrameHeight;
    
    if (FrameHeight > 0) Aspect = (float)FrameWidth / (float)FrameHeight;
    
    glViewport(0, 0, FrameWidth, FrameHeight);
    glfwSwapBuffers(Window);
}


void OpenGLWindow::DestroyWindow() {
    glfwDestroyWindow(Window);
}

void OpenGLWindow::LoadGlad() {
    auto [x, y, Width, Height] = ScreenSize;
    
    gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glViewport(x, y, Width, Height);
}

void OpenGLWindow::WindowHint(int Hint, int Value) {
    glfwWindowHint(Hint, Value);
}

void OpenGLWindow::WindowHint() {
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
}