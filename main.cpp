#include "Configs.hpp"

// Global Constants
static constexpr float PixelSize = 100.0f;
static constexpr double Restitution = 0.75;
static constexpr unsigned int Width = 800;
static constexpr unsigned int Height = 800;

std::vector<Vector3d> PyramidVertices = {
    {-0.5f,  0.0f,  0.5f,   0.0f, 0.0f,   -0.0f, -1.0f,  0.0f},
    {-0.5f,  0.0f, -0.5f,   0.0f, 1.0f,   -0.0f, -1.0f,  0.0f},
    { 0.5f,  0.0f, -0.5f,   1.0f, 1.0f,   -0.0f, -1.0f,  0.0f},
    { 0.5f,  0.0f,  0.5f,   1.0f, 0.0f,   -0.0f, -1.0f,  0.0f},

    {-0.5f,  0.0f,  0.5f,   0.0f, 0.0f,   -0.8f,  0.5f,  0.0f},
    {-0.5f,  0.0f, -0.5f,   1.0f, 0.0f,   -0.8f,  0.5f,  0.0f},
    { 0.0f,  0.8f,  0.0f,   0.5f, 1.0f,   -0.8f,  0.5f,  0.0f},

    {-0.5f,  0.0f, -0.5f,   0.0f, 0.0f,    0.0f,  0.5f, -0.8f},
    { 0.5f,  0.0f, -0.5f,   1.0f, 0.0f,    0.0f,  0.5f, -0.8f},
    { 0.0f,  0.8f,  0.0f,   0.5f, 1.0f,    0.0f,  0.5f, -0.8f},

    { 0.5f,  0.0f, -0.5f,   0.0f, 0.0f,    0.8f,  0.5f,  0.0f},
    { 0.5f,  0.0f,  0.5f,   1.0f, 0.0f,    0.8f,  0.5f,  0.0f},
    { 0.0f,  0.8f,  0.0f,   0.5f, 1.0f,    0.8f,  0.5f,  0.0f},

    { 0.5f,  0.0f,  0.5f,   0.0f, 0.0f,    0.0f,  0.5f,  0.8f},
    {-0.5f,  0.0f,  0.5f,   1.0f, 0.0f,    0.0f,  0.5f,  0.8f},
    { 0.0f,  0.8f,  0.0f,   0.5f, 1.0f,    0.0f,  0.5f,  0.8f}
};

std::vector<GLuint> PyramidIndices = {
    0, 1, 2, // Bottom side
    0, 2, 3, // Bottom side
    4, 6, 5, // Left side
    7, 9, 8, // Non-facing side
    10, 12, 11, // Right side
    13, 15, 14 // Facing side
};

void GeneratePyramid(Object3d& Object);

int main() {
    // Initialize OpenGL
    if (!glfwInit()) return -1;
    
    // Create a window and window hint
    OpenGLWindow Window;
    Window.WindowHint();
    Window.CreateWindow(Width, Height, "Test", nullptr, nullptr);
   
    Window.LoadGlad();
    glfwSwapInterval(1); // Window updates every 2 frames so a computer at 60 fps would run at 30 fps
    
    Mesh PyramidMesh{&PyramidVertices, &PyramidIndices};
    Object3d Pyramid{&PyramidMesh};
    GeneratePyramid(Pyramid);
    
    Camera Cam(Width, Height, glm::vec3(0.0f, 0.0f, 2.0f));
    
    // Render Loop
    while (!glfwWindowShouldClose(Window.Window)) {
        // Set the color of the window
        Window.SetColor(0.0f, 0.05f, 0.15f, 1.0f);
        Window.ClearDepthBuffer();
        
        Cam.UpdateMatrix(45.0f, 0.1f, 100.0f);
        Cam.HandleInputs(Window.Window);
        
        Pyramid.Update(Cam);
        Pyramid.Render(GL_TRIANGLES);
        
        // Swap window buffers so you can see the changes
        Window.SwapBuffers();
        
        // Poll the glfw events
        glfwPollEvents();
    }
    
    // Destroy objects
    
    // Terminate OpenGL
    glfwTerminate();
    
    return 0;
}

void GeneratePyramid(Object3d& Object) {
    Object.CreateShader();
    
    // Link Attributes
    Object.LinkAttrib(0, 3, GL_FLOAT, 5 * sizeof(float), (void*)0);
    Object.LinkAttrib(2, 2, GL_FLOAT, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    
    // Unbind the object
    Object.Unbind();
    
    Object.CreateTexture("Resources/Textures/File.png", GL_TEXTURE0);
    
    Object.SetUniform("HasConstantColor", [](GLint Location){ glUniform1i(Location, GL_FALSE); });
    Object.SetUniform("ConstantColor", [](GLint Location){ glUniform4f(Location, 0.0f, 0.95f, 0.75f, 1.0f); });
    Object.SetUniform("HasTexture", [](GLint Location){ glUniform1i(Location, GL_TRUE); });
    Object.SetUniform("Tex0", [](GLint Location){ glUniform1i(Location, 0); });
    Object.SetUniform("Scale", [](GLint Location){ glUniform1f(Location, 0.25f); });
    Object.SetUniform("Tween", [](GLint Location){ glUniform3f(Location, 0.0f, 0.0f, 0.0f); });
}