#include "Configs.h"

int main() {
    if (!glfwInit()) return -1;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);

    OpenGLWindow Window;
    Window.CreateWindow(800, 600, "Test", nullptr, nullptr);
    
    auto [x, y, Width, Height] = Window.ScreenSize;
    double Aspect = Width / (double)Height;

    gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);
    glViewport(x, y, Width, Height);

    std::vector<Vector2d> Vertices = {
        Vector2d(-0.5, -0.5),
        Vector2d( 0.5, -0.5),
        Vector2d( 0.5,  0.5),
        Vector2d(-0.5,  0.5)
    };
    
    GLuint Indices[] = {
        0, 1, 2,
        0, 2, 3 
    };
    
    Object2d Square(&Vertices);
    Square.DrawObject(Indices, 6, "src/Shaders/DefaultVertexShader.vert", "src/Shaders/DefaultFragmentShader.frag");

    while (!glfwWindowShouldClose(Window.Window)) {
        Window.SetColor(0.25f, 0.25f, 0.25f, 1.0f);
        
        Square.Update(GL_TRIANGLES, 6);

        Shader Program = Square.ShaderProgram;
        GLint loc = glGetUniformLocation(Program.ID, "uAspect");
        glUseProgram(Square.ShaderProgram.ID);
        glUniform1f(loc, (float)Aspect);
        
        Window.SwapBuffers();
        glfwPollEvents();
    }

    Square.DestroyObject();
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

    g++ -std=c++20 main.cpp $Initializers glad.c -Iinclude -lglfw3 -lopengl32 -lgdi32 -luser32 -o Main.exe
    
    .\Main.exe
}
*/