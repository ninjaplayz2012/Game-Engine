#include "Configs.hpp"

// Global Constants
static constexpr float PixelSize = 100.0f;
static constexpr double Restitution = 0.75;
static constexpr unsigned int Width = 800;
static constexpr unsigned int Height = 800;

std::vector<Vector3d> PlaneVertices = {
    // Position (X,Y,Z)      // UV (U,V)   // Lighting Normal (X,Y,Z)
    // -----------------------------------------------------------------
    {-0.5f,  0.0f,  0.5f,   0.0f, 0.0f, 0.0f, 1.0f,  0.0f}, // Top Left
    {-0.5f,  0.0f, -0.5f,   0.0f, 1.0f, 0.0f, 1.0f,  0.0f}, // Bottom Left
    { 0.5f,  0.0f, -0.5f,   1.0f, 1.0f, 0.0f, 1.0f,  0.0f}, // Bottom Right
    { 0.5f,  0.0f,  0.5f,   1.0f, 0.0f, 0.0f, 1.0f,  0.0f}, // Top Right
};

std::vector<GLuint> PlaneIndices = {
    1, 0, 3,
    1, 3, 2
};

std::vector<Vector3d> CubeVertices = {
    //  Vertices          
    {-0.5f, -0.5f,  0.5f},
    { 0.5f, -0.5f,  0.5f},
    { 0.5f,  0.5f,  0.5f},
    {-0.5f,  0.5f,  0.5f},
    {-0.5f, -0.5f, -0.5f},
    { 0.5f, -0.5f, -0.5f},
    { 0.5f,  0.5f, -0.5f},
    {-0.5f,  0.5f, -0.5f}
};

std::vector<GLuint> CubeIndices = {
    // Front
    0, 1, 2,
    0, 2, 3,
    // Right
    1, 5, 6,
    1, 6, 2,
    // Back
    5, 4, 7,
    5, 7, 6,
    // Left
    4, 0, 3,
    4, 3, 7,
    // Top
    3, 2, 6,
    3, 6, 7,
    // Bottom
    4, 5, 1,
    4, 1, 0,
};

void GeneratePlane(Object3d& Object);
void GenerateCube(Object3d& Object);

int main() {
    // Initialize OpenGL
    if (!glfwInit()) return -1;
    
    // Create a window and window hint
    OpenGLWindow Window;
    Window.WindowHint();
    
    Window.CreateWindow(Width, Height, "Test", nullptr, nullptr);
   
    Window.LoadGlad();
    glfwSwapInterval(1);
    
    Mesh PlaneMesh{&PlaneVertices, &PlaneIndices};
    Object3d Plane{&PlaneMesh};
    GeneratePlane(Plane);
    
    Mesh CubeMesh{&CubeVertices, &CubeIndices};
    Object3d Cube{&CubeMesh};
    GenerateCube(Cube);
    
    glm::vec4 AmbientLightColor = glm::vec4(1.0f, 1.0f, 1.0f, 1.0f);
    glm::vec4 LightColor = glm::vec4(1.0f, 1.0f, 1.0f, 1.0f);
    float LightStrength = 1.0f;
    
    Camera Cam(Width, Height, glm::vec3(0.0f, 0.0f, 2.0f));
    
    Plane.SetUniform("LightColor", [&LightColor, &LightStrength](GLint Location){ glUniform4f(Location, LightColor.r * LightStrength, LightColor.g * LightStrength, LightColor.b * LightStrength, LightColor.a * LightStrength); });
    Plane.SetUniform("LightPosition", [&Cube](GLint Location){ glUniform3f(Location, Cube.Position.x, Cube.Position.y, Cube.Position.z);} );
    Plane.SetUniform("CameraPosition", [&Cam](GLint Location){ glUniform3f(Location, Cam.Position.x, Cam.Position.y, Cam.Position.z);} );
    Plane.SetUniform("Ambient", [](GLint Location){ glUniform1f(Location, 0.0f);} );
    Plane.SetUniform("Aspect", [&Window](GLint Location){ glUniform1f(Location, Window.Aspect); });
    
    Cube.SetUniform("Color", [&LightColor](GLint Location){ glUniform4f(Location, LightColor.r, LightColor.g, LightColor.b, LightColor.a); });
    Cube.SetUniform("Aspect", [&Window](GLint Location){ glUniform1f(Location, Window.Aspect); });
    
    // Render Loop
    glEnable(GL_CULL_FACE);
    while (!glfwWindowShouldClose(Window.Window)) {
        // Cube.Position.x = cosf(static_cast<GLfloat>(glfwGetTime()));
        // Cube.Position.z = sinf(static_cast<GLfloat>(glfwGetTime()));
        
        // Set the color of the window
        Window.SetColor(0.0f, 0.1f, 0.25f, 1.0f);
        
        Cam.UpdateMatrix(45.0f, 0.1f, 100.0f);
        Cam.HandleInputs(Window.Window);
        
        Plane.Update(Cam);
        Plane.Render(GL_TRIANGLES);
        
        Cube.Update(Cam);
        Cube.Render(GL_TRIANGLES);
        
        // Swap window buffers so you can see the changes
        Window.SwapBuffers();
        
        // Poll the glfw events
        glfwPollEvents();
    }
    
    // Destroy objects
    Plane.DestroyObject();
    Cube.DestroyObject();
    Window.DestroyWindow();
    
    // Terminate OpenGL
    glfwTerminate();
    
    return 0;
}

void GeneratePlane(Object3d& Object) {
    Object.CreateShader("src/Shaders/Lighting/TextureLightingVertexShader.vert", "src/Shaders/Lighting/TextureLightingFragmentShader.frag");
    
    // Link Attributes
    Object.LinkAttrib(0, 3, GL_FLOAT, 8 * sizeof(float), (void*)0);
    Object.LinkAttrib(1, 2, GL_FLOAT, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    Object.LinkAttrib(2, 3, GL_FLOAT, 8 * sizeof(float), (void*)(5 * sizeof(float)));
    
    // Unbind the object
    Object.Unbind();
    
    Object.CreateTexture("Resources/Textures/planks.png", GL_TEXTURE0);
    
    float OuterCosineValue = cosf((float)3.1415926535 / (float)2);
    float InnerCosineValue = cosf((float)3.1415926535 / (float)4);
    
    std::cout << OuterCosineValue << ", " << InnerCosineValue;
    
    Object.SetUniform("OuterCone", [OuterCosineValue](GLint Location){ glUniform1f(Location, OuterCosineValue); });
    Object.SetUniform("InnerCone", [InnerCosineValue](GLint Location){ glUniform1f(Location, InnerCosineValue); });
    Object.SetUniform("Tex0", [](GLint Location){ glUniform1i(Location, 0); });
    Object.SetUniform("Scale", [](GLint Location){ glUniform1f(Location, 1.0f); });
    Object.SetUniform("LightingFunction", [](GLint Location){ glUniform1i(Location, 3); });
}

void GenerateCube(Object3d& Object) {
    Object.CreateShader();
    
    // Link Attributes
    Object.LinkAttrib(0, 3, GL_FLOAT, 3 * sizeof(float), (void*)0);
    
    // Unbind the object
    Object.Unbind();
    
    Object.SetUniform("Scale", [](GLint Location){ glUniform1f(Location, 0.1f); });
    
    Object.Position = Vector3d(0.0f, 0.5f, 0.0f);
}