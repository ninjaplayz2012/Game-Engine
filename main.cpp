#include "Configs.h"

int main() {
    glfwInit();

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    OpenGLWindow Window;
    Window.CreateWindow(800, 600, "Test", NULL, NULL);
    
    while (!glfwWindowShouldClose(Window.Window)) {
        Window.SetColor(0.5f, 0.5f, 0.25f, 1.0f);
        Window.SwapBuffers();

        glfwPollEvents();
    }

    Window.DestroyWindow();
    glfwTerminate();
    
    return 0;
}

/*
To run use this function:

function BuildOpenGL {
    param(
        [string]$MainFile = "src\main.cpp"
    )
    
    $Initializers = Get-ChildItem -Path "src\Initializers" -Filter *.cpp -Recurse |
                    ForEach-Object { $_.FullName }

    g++ main.cpp $Initializers glad.c -Iinclude -lglfw3 -lopengl32 -lgdi32 -luser32 -o Main.exe
    
    .\Main.exe
}
*/