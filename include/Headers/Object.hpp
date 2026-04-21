#ifndef OBJECT_CLASS_H
#define OBJECT_CLASS_H

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <vector>
#include <array>
#include <unordered_map>
#include <functional>
#include <variant>
#include <optional>

#include "Vectors.hpp"
#include "Headers/VertexArrayObject.hpp"
#include "Headers/VertexBufferObject.hpp"
#include "Headers/ElementArrayBufferObject.hpp"
#include "Headers/TextureClass.hpp"
#include "Headers/ShaderClass.hpp"

struct Uniform {
    GLint location;
    std::function<void(GLint)> setter;
    
    Uniform(GLint location, std::function<void(GLint)> setter) : location(location), setter(setter) {}
    Uniform() = default;

    void Set() const {
        setter(location);
    }
};
class Object2d {
    public:
        Vector2d Position;
        std::vector<Vector2d> *Vertices;
        VertexArrayObject VAO;
        VertexBufferObject VBO;
        ElementArrayBufferObject EBO;
        std::vector<GLfloat> VertexArray;
        GLuint *Indices;
        Shader ShaderProgram;
        Texture Texture0;

        Object2d(std::vector<Vector2d> *Vertices) : Vertices(Vertices) {}

        void DrawObject(GLuint *Indices, int IndexSize, const char* VertexShader, const char* FragmentShader);
        void DrawObject();
        void CreateTexture(char* FilePath);
        void LinkAttrib(GLuint Layout, GLuint NumberComponents, GLenum Type, GLsizeiptr Stride, void *Offset);
        void Unbind();
        void Update(GLuint DrawType, int IndexSize);
        void SetUniform(const char *Name, std::function<void(GLint)> setter);
        void Render();
        void DestroyObject();
    private:
        std::vector<Uniform> UniformIds = {};
        
};

class Object3d {
    public:
        Vector3d Position;
        std::vector<Vector3d> Verticies;
        
        void DrawObject(std::vector<Vector3d> Verticies);
};

#endif