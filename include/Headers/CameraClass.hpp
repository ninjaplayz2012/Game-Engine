#ifndef CAMERA_CLASS_HPP
#define CAMERA_CLASS_HPP

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/rotate_vector.hpp>
#include <glm/gtx/vector_angle.hpp>

#include "Headers/ShaderClass.hpp"

class Camera {
    public:
        glm::vec3 Position;
        glm::vec3 Orientation = glm::vec3(0.0f, 0.0f, -1.0f);
        glm::vec3 Up = glm::vec3(0.0f, 1.0f, 0.0f);
        glm::mat4 CameraMatrix = glm::mat4(1.0f);
        
        int Width;
        int Height;
        float Speed = 0.1f;
        float Sensitivity = 100.0f;
        
        Camera(int Width, int Height, glm::vec3 Position) : Width(Width), Height(Height), Position(Position) {}
        
        void UpdateMatrix(float FOVDeg, float NearPlane, float FarPlane);
        void HandleMatrix(Shader& Shader, const char* Uniform);
        void HandleInputs(GLFWwindow* Window);
        
    private:
        bool FirstClick = true;
        bool ScrollSetup = false;
        static void ScrollCallback(GLFWwindow* Window, double XOffset, double YOffset) {
            Camera* Cam = static_cast<Camera*>(glfwGetWindowUserPointer(Window));
            
            if (Cam) {
                Cam->Speed += static_cast<float>(YOffset) * 0.05f;
                
                if (Cam->Speed < 0.01) Cam->Speed = 0.01f;
            }
        }
};

#endif