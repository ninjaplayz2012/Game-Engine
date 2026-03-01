#include "Configs.h"

static constexpr float Size = 0.25f;
static constexpr float BottomPos = -1.0f;
static constexpr float TopPos = 1.0f;
static constexpr float LeftPos = -1.0f;
static constexpr float RightPos = 1.0f;
static constexpr double Restitution = 0.75;

Vector2d GetMouseInWorld(GLFWwindow* Win, int WinWidth, int WinHeight) {
    double mx, my;
    glfwGetCursorPos(Win, &mx, &my);
    // Convert from pixel space to -1..1 NDC
    double x =  (mx / WinWidth)  * 2.0 - 1.0;
    double y = -((my / WinHeight) * 2.0 - 1.0); // flip Y
    return Vector2d(x, y);
}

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
   
    Vertices.emplace_back(0.0f, 0.0f, 0.5f, 0.5f);
    
    for (int i = 0; i <= 50; i++) {
        double X = cosf((i / (double)50) * 2 * M_PI);
        double Y = sinf((i / (double)50) * 2 * M_PI);
        Vertices.emplace_back(X, Y, (X + 1) / 2, (Y + 1) / 2);
    }
   
    double Radius = (Vertices[1] - Vertices[0]).Magnitude() * Size;
    double Time = glfwGetTime();
    double Value = abs(sinf(Time));

    // Create Circle
    Object2d Square(&Vertices);
    Square.CreateTexture((char *)"Resources/Textures/File.png");
    Square.DrawObject(nullptr, 0, "src/Shaders/Textures/TextureVertexShader.vert", "src/Shaders/Textures/TextureFragmentShader.frag");
   
    // Link attribs
    Square.LinkAttrib(0, 3, GL_FLOAT, 5 * sizeof(float), (void*)0);
    Square.LinkAttrib(1, 2, GL_FLOAT, 5 * sizeof(float), (void*)(3 * sizeof(float)));
   
    // Set uniforms
    Square.SetUniform("uAspect", [Aspect](GLint loc) {glUniform1f(loc, Aspect);});
    Square.SetUniform("uScale", [&Value](GLint loc){glUniform1f(loc, Size);});
    Square.SetUniform("tex0", [](GLint loc){glUniform1i(loc, 0);});
   
    Square.Unbind();
   
    Vector2d Velocity(0, 0);
    Vector2d Acceleration(0, -1);
    
    double Start = glfwGetTime();
    double PreviousTime = Start;
    double DeltaTime;
    double FPS;
    
    bool MouseHeldDown;
    Vector2d MouseVelocity;
    Vector2d PreviousMousePos = GetMouseInWorld(Window.Window, Width, Height);
    Vector2d MousePos;
    
    while (!glfwWindowShouldClose(Window.Window)) {
        Window.SetColor(0.25f, 0.25f, 0.25f, 1.0f);
       
        Time = glfwGetTime();
        DeltaTime = Time - PreviousTime;
        FPS = 1 / DeltaTime;
        
        Velocity += Acceleration * DeltaTime;
        
        PreviousTime = Time;
        Value = abs(sinf(Time));
        
        MousePos = GetMouseInWorld(Window.Window, Width, Height);
        
        if (glfwGetMouseButton(Window.Window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS) {
            Square.Position = MousePos;
            MouseHeldDown = true;
        }
        else {
            if (MouseHeldDown) {
                MouseVelocity = MousePos - PreviousMousePos;
                Velocity = MouseVelocity * FPS;
                
                MouseHeldDown = false;
            }
            
            Square.Position += Velocity * DeltaTime;
        }
        
        PreviousMousePos = MousePos;
        
        if (Square.Position.y - Radius < BottomPos) {
            Square.Position.y = BottomPos + Radius;
            Velocity.y = -Velocity.y * Restitution;
        } else if (Square.Position.y + Radius > TopPos) {
            Square.Position.y = TopPos - Radius;
            Velocity.y = -Velocity.y * Restitution;
        } else if (Square.Position.x - Radius < LeftPos) {
            Square.Position.x = LeftPos + Radius;
            Velocity.x = -Velocity.x * Restitution;
        } else if (Square.Position.x + Radius > RightPos) {
            Square.Position.x = RightPos - Radius;
            Velocity.x = -Velocity.x * Restitution;
        }
        
        Square.Update(GL_TRIANGLE_FAN, 0);
        Square.Render();
        
        std::cout << "Velocity: " << Velocity.x << ", " << Velocity.y << ", " << Time - Start << "\n";
        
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