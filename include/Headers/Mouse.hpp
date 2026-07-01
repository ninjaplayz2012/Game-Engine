#ifndef MOUSE_CLASS_HPP
#define MOUSE_CLASS_HPP

#include "Headers/Events.hpp"
#include "Headers/Vectors.hpp"
#include "Headers/Window.hpp"

using std::string;

class Mouse {
    public:
        
        // Events
        Event<Vector2d> LeftMouseButton{"MouseButton1"};
        Event<Vector2d> LeftMouseButtonReleased{"MouseButton1R"};
        Event<Vector2d> RightMouseButton{"MouseButton2"};
        Event<Vector2d> RightMouseButtonReleased{"MouseButton2R"};
        Event<Vector2d> MiddleMouseButton{"MouseButton3"};
        Event<Vector2d> MiddleMouseButtonReleased{"MouseButton3R"};
        
        // Vairables
        OpenGLWindow *Window;
        
        // Initializers
        Mouse(OpenGLWindow *Window) : Window(Window) {}
        Mouse() = default;
        
        // Functions
        int GetButtonState(int Button) {
            return glfwGetMouseButton(Window->Window, Button);
        }
        
        void DetectEvents() {
            Vector2d MousePosition = GetMousePosition();
            
            if (GetButtonState(GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS && !LeftMouseButtonDown) {
                LeftMouseButton.Fire(MousePosition);
                LeftMouseButtonDown = true;
            } else if (GetButtonState(GLFW_MOUSE_BUTTON_LEFT) == GLFW_RELEASE && LeftMouseButtonDown) {
                LeftMouseButtonReleased.Fire(MousePosition);
                LeftMouseButtonDown = false;
            }
            
            if (GetButtonState(GLFW_MOUSE_BUTTON_RIGHT) == GLFW_PRESS && !RightMouseButtonDown) {
                RightMouseButton.Fire(MousePosition);
                RightMouseButtonDown = true;
            } else if (GetButtonState(GLFW_MOUSE_BUTTON_RIGHT) == GLFW_RELEASE && RightMouseButtonDown) {
                RightMouseButtonReleased.Fire(MousePosition);
                RightMouseButtonDown = false;
            }
            
            if (GetButtonState(GLFW_MOUSE_BUTTON_MIDDLE) == GLFW_PRESS && !MiddleMouseButtonDown) {
                MiddleMouseButton.Fire(MousePosition);
                MiddleMouseButtonDown = true;
            } else if (GetButtonState(GLFW_MOUSE_BUTTON_MIDDLE) == GLFW_RELEASE && MiddleMouseButtonDown) {
                LeftMouseButtonReleased.Fire(MousePosition);
                MiddleMouseButtonDown = false;
            }
        }
        
        Vector2d GetMousePosition() {
            auto [DUMMY1, DUMMY2, WindowWidth, WindowHeight] = Window->ScreenSize;
            double MouseX, MouseY;
            glfwGetCursorPos(Window->Window, &MouseX, &MouseY);
            
            float x = (static_cast<float>(MouseX) / (float)WindowWidth)  * 2.0f - 1.0f;
            float y = (static_cast<float>(MouseY) / (float)WindowHeight) * 2.0f - 1.0f;
            return Vector2d(x, -y);
        }
    
        private:
            bool LeftMouseButtonDown = false;
            bool RightMouseButtonDown = false;
            bool MiddleMouseButtonDown = false;
            
};

#endif