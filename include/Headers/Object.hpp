#ifndef OBJECT_CLASS_H
#define OBJECT_CLASS_H

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <vector>
#include <functional>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "Headers/Vectors.hpp"
#include "Headers/VertexArrayObject.hpp"
#include "Headers/VertexBufferObject.hpp"
#include "Headers/ElementArrayBufferObject.hpp"
#include "Headers/TextureClass.hpp"
#include "Headers/ShaderClass.hpp"
#include "Headers/CameraClass.hpp"

struct Uniform {
    GLint Location;
    std::function<void(GLint)> Setter;
    
    Uniform(GLint Location, std::function<void(GLint)> Setter) : Location(Location), Setter(Setter) {}
    Uniform() = default;
    
    void Set() const { Setter(Location); }
};

template <typename Vector>
struct Mesh {
    VertexArrayObject VAO;
    VertexBufferObject VBO;
    ElementArrayBufferObject EBO;
    
    std::vector<GLfloat> VertexArray;
    std::vector<Vector> *Vertices{nullptr};
    std::vector<GLuint> *Indices{nullptr};
    
    Mesh(std::vector<Vector> *Vertices, std::vector<GLuint> *Indices) : Vertices(Vertices), Indices(Indices) {}
    Mesh(std::vector<Vector> *Vertices) : Vertices(Vertices) {}
    Mesh() = default;
};

// Base class handles structural tasks without shadowing variables
class BaseObject {
    public:
        Shader ShaderProgram;
        Texture ObjectTexture;
        
        virtual ~BaseObject() = default; // Critical for safe inheritance cleanup
        
        void CreateTexture(const char* FilePath, GLuint TexturePosition, int DesiredChannels = STBI_rgb_alpha);
        void SetUniform(const char *Name, std::function<void(GLint)> setter);
    protected:
        std::vector<Uniform> UniformIds = {}; // Shared nicely by children
};

class Object2d : public BaseObject {
    public:
        Vector2d Position;
        Mesh<Vector2d> *ObjectMesh;
        
        Object2d(Mesh<Vector2d> *ObjectMesh) : ObjectMesh(ObjectMesh) {}
        Object2d() = default;
        
        Shader *CreateShader(const char* VertexShader, const char* FragmentShader);
        Shader *CreateShader();
        
        void LinkAttrib(GLuint Layout, GLuint NumberComponents, GLenum Type, GLsizeiptr Stride, void *Offset);
        void Bind();
        void Unbind();
        void Update();
        virtual void Render(GLenum DrawType);
        void DestroyObject();
};

class Object3d : public BaseObject {
    public:
        Vector3d Position;
        Mesh<Vector3d> *ObjectMesh;
        
        Object3d(Mesh<Vector3d> *ObjectMesh) : ObjectMesh(ObjectMesh) { glEnable(GL_DEPTH_TEST); }
        Object3d() : BaseObject() { glEnable(GL_DEPTH_TEST); }
        
        Shader *CreateShader(const char* VertexShader, const char* FragmentShader);
        Shader *CreateShader();
        
        void LinkAttrib(GLuint Layout, GLuint NumberComponents, GLenum Type, GLsizeiptr Stride, void *Offset);
        void Bind();
        void Unbind();
        
        void Update(Camera &Cam);
        void Render(GLenum DrawType);
        void DestroyObject();
    private:
        glm::mat4 ModelMatrix = glm::mat4(1.0f);
};

#endif