#include "Configs.hpp"

// Global Constants
static constexpr float Size = 0.25f;
static constexpr float BottomPos = -1.0f;
static constexpr float TopPos = 1.0f;
static constexpr float LeftPos = -1.0f;
static constexpr float RightPos = 1.0f;
static constexpr double Restitution = 0.75;

int main() {
    if (!glfwInit()) return -1;
    
    OpenGLWindow Window;
    Window.WindowHint();
    Window.WindowHint(GLFW_RESIZABLE, GLFW_FALSE);
    
    Window.CreateWindow(1920 / 4, 1080 / 4, "Test", nullptr, nullptr);
   
    Window.LoadGlad();
    glfwSwapInterval(2);
    
    // Create Mouse
    Mouse UserMouse{&Window};
    
    // Variables
    double Time = glfwGetTime();
    double Value = abs(sinf(Time));
    GLuint *Width = &Window.ScreenSize[2];
    GLuint *Height = &Window.ScreenSize[3];
    
    std::vector<Vector2d> Vertices = VectorUtils::GenerateCircle(50);
    
    // Constants
    const double Aspect = Window.Aspect;
    const double Radius = (Vertices[1] - Vertices[0]).Magnitude() * Size * Aspect;
    
    // Create Circle with vertices
    Object2d Circle{&Vertices};
    Circle.CreateTexture((char *)"Resources/Textures/File.png");
    Circle.DrawObject(nullptr, 0, "src/Shaders/Textures/TextureVertexShader.vert", "src/Shaders/Textures/TextureFragmentShader.frag");
    
    // Link attribs
    Circle.LinkAttrib(0, 3, GL_FLOAT, 5 * sizeof(float), (void*)0);
    Circle.LinkAttrib(1, 2, GL_FLOAT, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    
    // Set uniforms
    Circle.SetUniform("uAspect", [Aspect](GLint loc) {glUniform1f(loc, Aspect);});
    Circle.SetUniform("uScale", [&Value](GLint loc){glUniform1f(loc, Size);});
    Circle.SetUniform("tex0", [](GLint loc){glUniform1i(loc, 0);});
    
    Circle.Unbind();
    
    Vector2d Velocity{0, 0};
    Vector2d Acceleration{0, -1};
    
    double Start = glfwGetTime();
    double PreviousTime = Start;
    double DeltaTime;
    double FPS;
    
    bool MouseHeldDown = false;
    Vector2d MouseVelocity{};
    Vector2d PreviousMousePosition{};
    
    UserMouse.LeftMouseButton.Connect([&Circle, &MouseHeldDown, &PreviousMousePosition, Radius](Vector2d MousePosition){
        bool InRadius = (MousePosition - Circle.Position).Magnitude() < Radius;
        if (!InRadius) return;
        
        PreviousMousePosition = MousePosition;
        MouseHeldDown = true;
    });
    UserMouse.LeftMouseButtonReleased.Connect([&MouseVelocity, &MouseHeldDown, &PreviousMousePosition, &Velocity, &DeltaTime](Vector2d MousePosition){
        if (!MouseHeldDown) return;
        
        MouseHeldDown = false;
        MouseVelocity = MousePosition - PreviousMousePosition;
        Velocity = MouseVelocity / DeltaTime * 0.75;
    });
    
    while (!glfwWindowShouldClose(Window.Window)) {
        Window.SetColor(0.25f, 0.25f, 0.25f, 1.0f);
        UserMouse.DetectEvents();
       
        Time = glfwGetTime();
        DeltaTime = Time - PreviousTime;
        FPS = 1 / DeltaTime;
        
        Velocity += Acceleration * DeltaTime;
        
        PreviousTime = Time;
        Value = abs(sinf(Time));
        
        if (!MouseHeldDown) Circle.Position += Velocity * DeltaTime;
        else Circle.Position = UserMouse.GetMousePosition();
        
        if (Circle.Position.y - Radius < BottomPos) {
            Circle.Position.y = BottomPos + Radius;
            Velocity.y = -Velocity.y * Restitution;
        } else if (Circle.Position.y + Radius > TopPos) {
            Circle.Position.y = TopPos - Radius;
            Velocity.y = -Velocity.y * Restitution;
        }
        
        if (Circle.Position.x - Radius < LeftPos) {
            Circle.Position.x = LeftPos + Radius;
            Velocity.x = -Velocity.x * Restitution;
        } else if (Circle.Position.x + Radius > RightPos) {
            Circle.Position.x = RightPos - Radius;
            Velocity.x = -Velocity.x * Restitution;
        }
        
        Circle.Update(GL_TRIANGLE_FAN, 0);
        Circle.Render();
        
        std::cout << "Position: " << Circle.Position.x << ", " << Circle.Position.y << ", " << Time - Start << "\n";
        // std::cout << "Cursor Position: " << UserMouse.GetMousePosition().x << ", " << UserMouse.GetMousePosition().y << ", " << Time - Start << "\n";
        
        Window.SwapBuffers();
        glfwPollEvents();
    }
    
    Circle.DestroyObject();
    Window.DestroyWindow();
    glfwTerminate();
    
    return 0;
}