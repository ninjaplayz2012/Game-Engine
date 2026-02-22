#ifndef OBJECT_CLASS_H
#define OBJECT_CLASS_H

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <vector>
#include <array>
#include "Vectors.h"
#include "Headers/VertexArrayObject.h"
#include "Headers/VertexBufferObject.h"
#include "Headers/ElementArrayBufferObject.h"
#include "Headers/TextureClass.h"
#include "Headers/ShaderClass.h"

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

        Object2d(std::vector<Vector2d> *Vertices) : Vertices(Vertices) {}

        void DrawObject(GLuint *Indices, int IndexSize, const char* VertexShader, const char* FragmentShader);
        void DrawObject();
        void Update(GLuint DrawType, int IndexSize);
        void DestroyObject();
};

class Object3d {
    public:
        Vector3d Position;
        std::vector<Vector3d> Verticies;
        
        void DrawObject(std::vector<Vector3d> Verticies);
};

#endif