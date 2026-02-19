#include <Configs.h>

int main() {
    glfwInit();

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4.0);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 4.0);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    OpenGLWindow Window;
    Window.CreateWindow(800, 600, "Test", NULL, NULL);
    
    while (!glfwWindowShouldClose(Window.Window)) {
        Window.SetColor(0.5f, 0.5f, 0.5f, 1.0f);

        glfwPollEvents();
    }

    Window.DestroyWindow();
}

