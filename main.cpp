#include "Configs.h"

int main() {
    if (!glfwInit()) return -1;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);

    OpenGLWindow Window;
    Window.CreateWindow(800, 800, "Test", nullptr, nullptr);
    
    auto [x, y, Width, Height] = Window.ScreenSize;
    double Aspect = Width / (double)Height;

    gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glViewport(x, y, Width, Height);

    std::vector<Vector2d> Vertices = {
        // Coordinates                                   | Colors
        Vector2d(-0.50f, -0.5f * float(sqrt(3)) / 3,      0.00f, 0.60f, 0.50f, 1.00f),
        Vector2d( 0.50f, -0.5f * float(sqrt(3)) / 3,      0.00f, 0.60f, 0.50f, 1.00f),
        Vector2d( 0.00f,  0.5f * float(sqrt(3)) * 2 / 3,  0.00f, 0.90f, 0.75f, 1.00f),
        Vector2d(-0.25f,  0.5f * float(sqrt(3)) / 6,      0.30f, 0.70f, 0.50f, 1.00f),
        Vector2d( 0.25f,  0.5f * float(sqrt(3)) / 6,      0.30f, 0.70f, 0.50f, 1.00f),
        Vector2d( 0.00f, -0.5f * float(sqrt(3)) / 3,      0.00f, 0.60f, 0.50f, 1.00f)
    };
    
    GLuint Indices[] = {
        0, 3, 5,
        3, 2, 4,
        5, 4, 1,
    };
    
    double Time = glfwGetTime();
    double Value = abs(sinf(Time));
    
    Object2d Square(&Vertices);
    Square.DrawObject(Indices, 9, "src/Shaders/Colors/VertexColorVertexShader.vert", "src/Shaders/Colors/VertexColorFragmentShader.frag");
    Square.SetUniform("uAspect", [Aspect](GLint loc) {glUniform1f(loc, Aspect);});
    Square.LinkAttrib(0, 3, GL_FLOAT, 7 * sizeof(float), (void*)0);
    Square.LinkAttrib(1, 4, GL_FLOAT, 7 * sizeof(float), (void*)(3 * sizeof(float)));
    Square.SetUniform("uScale", [&Value](GLint loc){glUniform1f(loc, Value);});
    Square.Unbind();
    
    while (!glfwWindowShouldClose(Window.Window)) {
        Window.SetColor(0.25f, 0.25f, 0.25f, 1.0f);
        
        Time = glfwGetTime();
        Value = abs(sinf(Time));
        
        Square.Update(GL_TRIANGLES, 9);
        Square.Render();
        
        Window.SwapBuffers();
        glfwPollEvents();
    }

    Square.DestroyObject();
    Window.DestroyWindow();
    glfwTerminate();
    
    return 0;
}

/*
g++ is required to build it with this
To run use this function:

function BuildOpenGL {
    param(
        [string]$MainFile = "main.cpp"
    )
    
    $Initializers = Get-ChildItem -Path "src\Initializers" -Filter *.cpp -Recurse |
                    ForEach-Object { $_.FullName }

    g++ -std=c++20 main.cpp $Initializers glad.c -Iinclude -lglfw3 -lopengl32 -lgdi32 -luser32 -o Main.exe
    
    .\Main.exe
}
    
function BuildOpenGLAndProfile {
    param(
        [string]$MainFile = "main.cpp"
    )
    
    $Initializers = Get-ChildItem -Path "src\Initializers" -Filter *.cpp -Recurse |
                    ForEach-Object { $_.FullName }

    g++ -std=c++20 -pg main.cpp $Initializers glad.c -Iinclude -lglfw3 -lopengl32 -lgdi32 -luser32 -o Main.exe
    
    .\Main.exe  # runs first, generates gmon.out on exit
    
    gprof Main.exe gmon.out > profile.txt  # then analyze it
}
*/