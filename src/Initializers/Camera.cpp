#include "Headers/CameraClass.hpp"

void Camera::UpdateMatrix(float FOVDeg, float NearPlane, float FarPlane) {
    glm::mat4 ViewMatrix = glm::mat4(1.0f);
    glm::mat4 ProjectionMatrix = glm::mat4(1.0f);
    
    ViewMatrix = glm::lookAt(Position, Position + Orientation, Up);
    ProjectionMatrix = glm::perspective(glm::radians(FOVDeg), (float)(Width/(float)Height), NearPlane, FarPlane);
    
    CameraMatrix = ProjectionMatrix * ViewMatrix;
}

void Camera::HandleMatrix(Shader& Shader, const char* Uniform) {
    glUniformMatrix4fv(glGetUniformLocation(Shader.ID, Uniform), 1, GL_FALSE, glm::value_ptr(CameraMatrix));
}

void Camera::HandleInputs(GLFWwindow* Window) {
    float CurrentSpeed = Speed;
    if (glfwGetKey(Window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) {
        CurrentSpeed = Speed * 2.0f;
    }
    
    if (glfwGetKey(Window, GLFW_KEY_W) == GLFW_PRESS) {
        Position += CurrentSpeed * Orientation;
    }
    
    if (glfwGetKey(Window, GLFW_KEY_A) == GLFW_PRESS) {
        Position += CurrentSpeed * -glm::normalize(glm::cross(Orientation, Up));
    }
    
    if (glfwGetKey(Window, GLFW_KEY_S) == GLFW_PRESS) {
        Position += CurrentSpeed * -Orientation;
    }
    
    if (glfwGetKey(Window, GLFW_KEY_D) == GLFW_PRESS) {
        Position += CurrentSpeed * glm::normalize(glm::cross(Orientation, Up));
    }
    
    if (glfwGetKey(Window, GLFW_KEY_E) == GLFW_PRESS) {
        Position += CurrentSpeed * -Up;
    }
    
    if (glfwGetKey(Window, GLFW_KEY_Q) == GLFW_PRESS) {
        Position += CurrentSpeed * Up;
    }
    
    if (glfwGetMouseButton(Window, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_PRESS) {
        glfwSetInputMode(Window, GLFW_CURSOR, GLFW_CURSOR_HIDDEN);
        
        if (FirstClick) {
            glfwSetCursorPos(Window, Width / 2.0f, Height / 2.0f);
            FirstClick = false;
        }
        
        double MouseX;
        double MouseY;
        glfwGetCursorPos(Window, &MouseX, &MouseY);
        
        float RotationX = Sensitivity * (float)(MouseY - (Height / 2)) / Height;
        float RotationY = Sensitivity * (float)(MouseX - (Height / 2)) / Height;
        
        glm::vec3 NewOrientation = glm::rotate(Orientation, glm::radians(-RotationX), glm::normalize(glm::cross(Orientation, Up)));
        Orientation = glm::rotate(NewOrientation, glm::radians(-RotationY), Up);
        
        glfwSetCursorPos(Window, Width / 2.0f, Height / 2.0f);
    }
    
    if (glfwGetMouseButton(Window, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_RELEASE) {
        glfwSetInputMode(Window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
        FirstClick = true;
    }
    
    if (!ScrollSetup) {
        ScrollSetup = true;
        glfwSetWindowUserPointer(Window, this);
        glfwSetScrollCallback(Window, ScrollCallback);
    }
}