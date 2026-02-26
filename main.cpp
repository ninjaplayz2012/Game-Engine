#include "Configs.h"


const float BottomPos = -0.9;
const float TopPos = 0.9;
const float LeftPos = -0.9;
const float RightPos = 0.9;


int main() {
    if (!glfwInit()) return -1;


    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);


    OpenGLWindow Window;
    Window.CreateWindow(1920 / 2, 1080 / 2, "Test", nullptr, nullptr);
   
    auto [x, y, Width, Height] = Window.ScreenSize;
    double Aspect = Width / (double)Height;


    gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glViewport(x, y, Width, Height);
    glfwSwapInterval(2);


    std::vector<Vector2d> Vertices = {};
   
    Vertices.emplace_back(0.0f, 0.0f);
   
    for (int i = 0; i <= 50; i++) {
        double X = cosf((i / (double)50) * 2 * M_PI);
        double Y = sinf((i / (double)50) * 2 * M_PI);
        Vertices.emplace_back(X / 4, Y / 4);
    }
   
    double Time = glfwGetTime();
    double Value = abs(sinf(Time));


    // Create Circle
    Object2d Square(&Vertices);
    Square.DrawObject(nullptr, 0, "src/Shaders/DefaultVertexShader.vert", "src/Shaders/Colors/CustomColorFragmentShader.frag");
   
    // Link attribs
    Square.LinkAttrib(0, 3, GL_FLOAT, 3 * sizeof(float), (void*)0);
   
    // Set uniforms
    Square.SetUniform("uAspect", [Aspect](GLint loc) {glUniform1f(loc, Aspect);});
    Square.SetUniform("uScale", [&Value](GLint loc){glUniform1f(loc, 0.5);});
    Square.SetUniform("uConstantColor", [&Value](GLint loc){glUniform4f(loc, Value, Value, Value, 1.0f);});
   
    Square.Unbind();
   
    Vector2d Velocity(-0.25, -0.5);


    double PreviousTime = glfwGetTime();
    double DeltaTime;
    while (!glfwWindowShouldClose(Window.Window)) {
        Window.SetColor(0.25f, 0.25f, 0.25f, 1.0f);
       
        Time = glfwGetTime();
        DeltaTime = Time - PreviousTime;
        PreviousTime = Time;
        Value = abs(sinf(Time));


        Square.Update(GL_TRIANGLE_FAN, 0);
        Square.Position += Velocity * DeltaTime;


        if (Square.Position.y  < BottomPos) {
            Square.Position.y -= Square.Position.y - BottomPos;
            Velocity.y = -Velocity.y;
        } else if (Square.Position.y > TopPos) {
            Square.Position.y -= Square.Position.y - TopPos;
            Velocity.y = -Velocity.y;
        } else if (Square.Position.x < LeftPos) {
            Square.Position.x -= Square.Position.x - LeftPos;
            Velocity.x = -Velocity.x;
        } else if (Square.Position.x > RightPos) {
            Square.Position.x -= Square.Position.x - RightPos;
            Velocity.x = -Velocity.x;
        }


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