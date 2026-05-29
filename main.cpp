#include "Configs.hpp"

// Global Constants
static constexpr float PixelSize = 100.0f;
static constexpr double Restitution = 0.75;
static constexpr unsigned int Width = 800;
static constexpr unsigned int Height = 800;

std::vector<Vector3d> PyramidVertices = {
    // Position (X,Y,Z)      // UV (U,V)   // Lighting Normal (X,Y,Z)
    // -----------------------------------------------------------------
    // Square Base (Facing down)
    {-0.5f,  0.0f,  0.5f,   0.0f, 0.0f,    0.0f, -1.0f,  0.0f},
    {-0.5f,  0.0f, -0.5f,   0.0f, 1.0f,    0.0f, -1.0f,  0.0f},
    { 0.5f,  0.0f, -0.5f,   1.0f, 1.0f,    0.0f, -1.0f,  0.0f},
    { 0.5f,  0.0f,  0.5f,   1.0f, 0.0f,    0.0f, -1.0f,  0.0f},

    // Left Wall
    {-0.5f,  0.0f,  0.5f,   0.0f, 0.0f,   -0.848f, 0.53f,  0.0f},
    {-0.5f,  0.0f, -0.5f,   1.0f, 0.0f,   -0.848f, 0.53f,  0.0f},
    { 0.0f,  0.8f,  0.0f,   0.5f, 1.0f,   -0.848f, 0.53f,  0.0f},

    // Back Wall
    {-0.5f,  0.0f, -0.5f,   0.0f, 0.0f,    0.0f, 0.53f, -0.848f},
    { 0.5f,  0.0f, -0.5f,   1.0f, 0.0f,    0.0f, 0.53f, -0.848f},
    { 0.0f,  0.8f,  0.0f,   0.5f, 1.0f,    0.0f, 0.53f, -0.848f},

    // Right Wall
    { 0.5f,  0.0f, -0.5f,   0.0f, 0.0f,    0.848f, 0.53f,  0.0f},
    { 0.5f,  0.0f,  0.5f,   1.0f, 0.0f,    0.848f, 0.53f,  0.0f},
    { 0.0f,  0.8f,  0.0f,   0.5f, 1.0f,    0.848f, 0.53f,  0.0f},

    // Front Wall
    { 0.5f,  0.0f,  0.5f,   0.0f, 0.0f,    0.0f, 0.53f,  0.848f},
    {-0.5f,  0.0f,  0.5f,   1.0f, 0.0f,    0.0f, 0.53f,  0.848f},
    { 0.0f,  0.8f,  0.0f,   0.5f, 1.0f,    0.0f, 0.53f,  0.848f} 
};

std::vector<GLuint> PyramidIndices = {
    0, 1, 2, // Bottom side
    0, 2, 3, // Bottom side
    4, 6, 5, // Left side
    7, 9, 8, // Non-facing side
    10, 12, 11, // Right side
    13, 15, 14 // Facing side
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

void GeneratePyramid(Object3d& Object);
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
    
    Mesh PyramidMesh{&PyramidVertices, &PyramidIndices};
    Object3d Pyramid{&PyramidMesh};
    GeneratePyramid(Pyramid);
    
    Mesh CubeMesh{&CubeVertices, &CubeIndices};
    Object3d Cube{&CubeMesh};
    GenerateCube(Cube);
    
    glm::vec4 LightColor = glm::vec4(1.0f, 1.0f, 1.0f, 1.0f);
    float LightStrength = 0.25f;
    
    Camera Cam(Width, Height, glm::vec3(0.0f, 0.0f, 2.0f));
    
    Pyramid.SetUniform("LightColor", [&LightColor, &LightStrength](GLint Location){ glUniform4f(Location, LightColor.r * LightStrength, LightColor.g * LightStrength, LightColor.b * LightStrength, LightColor.a * LightStrength); });
    Pyramid.SetUniform("LightPosition", [&Cube](GLint Location){ glUniform3f(Location, Cube.Position.x, Cube.Position.y, Cube.Position.z);} );
    Pyramid.SetUniform("CameraPosition", [&Cam](GLint Location){ glUniform3f(Location, Cam.Position.x, Cam.Position.y, Cam.Position.z);} );
    Pyramid.SetUniform("Ambient", [](GLint Location){ glUniform1f(Location, 0.5f);} );
    Pyramid.SetUniform("AmbientLightColor", [&LightColor](GLint Location){ glUniform4f(Location, LightColor.r / 2, LightColor.g / 2, LightColor.b / 2, LightColor.a / 2);} );
    Pyramid.SetUniform("Aspect", [&Window](GLint Location){ glUniform1f(Location, Window.Aspect); });
    
    Pyramid.Position.y = -0.5;
    
    Cube.SetUniform("Color", [&LightColor](GLint Location){ glUniform4f(Location, LightColor.r, LightColor.g, LightColor.b, LightColor.a); });
    Cube.SetUniform("Aspect", [&Window](GLint Location){ glUniform1f(Location, Window.Aspect); });
    
    // Render Loop
    glEnable(GL_CULL_FACE);
    while (!glfwWindowShouldClose(Window.Window)) {
        Cube.Position.x = cos(glfwGetTime());
        Cube.Position.y = sin(glfwGetTime());
        
        // Set the color of the window
        Window.SetColor(0.0f, 0.1f, 0.25f, 1.0f);
        
        Cam.UpdateMatrix(45.0f, 0.1f, 100.0f);
        Cam.HandleInputs(Window.Window);
        
        Pyramid.Update(Cam);
        Pyramid.Render(GL_TRIANGLES);
        
        Cube.Update(Cam);
        Cube.Render(GL_TRIANGLES);
        
        // Swap window buffers so you can see the changes
        Window.SwapBuffers();
        
        // Poll the glfw events
        glfwPollEvents();
    }
    
    // Destroy objects
    Pyramid.DestroyObject();
    Cube.DestroyObject();
    Window.DestroyWindow();
    
    // Terminate OpenGL
    glfwTerminate();
    
    return 0;
}

void GeneratePyramid(Object3d& Object) {
    Object.CreateShader("src/Shaders/Lighting/TextureLighting3dVertexShader.vert", "src/Shaders/Lighting/TextureLighting3dFragmentShader.frag");
    
    // Link Attributes
    Object.LinkAttrib(0, 3, GL_FLOAT, 8 * sizeof(float), (void*)0);
    Object.LinkAttrib(1, 2, GL_FLOAT, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    Object.LinkAttrib(2, 3, GL_FLOAT, 8 * sizeof(float), (void*)(5 * sizeof(float)));
    
    // Unbind the object
    Object.Unbind();
    
    Object.CreateTexture("Resources/Textures/File.png", GL_TEXTURE0);
    
    Object.SetUniform("Tex0", [](GLint Location){ glUniform1i(Location, 0); });
    Object.SetUniform("Scale", [](GLint Location){ glUniform1f(Location, 0.75f); });
}

void GenerateCube(Object3d& Object) {
    Object.CreateShader();
    
    // Link Attributes
    Object.LinkAttrib(0, 3, GL_FLOAT, 3 * sizeof(float), (void*)0);
    
    // Unbind the object
    Object.Unbind();
    
    Object.SetUniform("Scale", [](GLint Location){ glUniform1f(Location, 0.25f); });
    
    Object.Position = Vector3d(0.0f, 1.5f, 0.0f);
}
