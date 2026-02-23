#include "Headers/Object.h"

void Object2d::DrawObject(GLuint *Indices, int IndexSize, const char* VertexShader, const char* FragmentShader) {
    this->Indices = Indices;

    Position = Vector2d(0.0, 0.0);
    int Size = Vertices->size();
    
    VertexArray.resize(Size * 3);
    
    int i = 0;
    for (Vector2d &Vector : *Vertices) {
        Position += Vector;
        VertexArray[i] = Vector.x;
        VertexArray[i + 1] = Vector.y;
        VertexArray[i + 2] = 0.0f;
        
        i += 3;
    }

    Position /= Size;
    ShaderProgram.Create(VertexShader, FragmentShader);

    VAO.Bind();

    VBO.Create(VertexArray.data(), VertexArray.size() * sizeof(GLfloat));

    EBO.Create(Indices, IndexSize * sizeof(GLuint));
    
    VAO.LinkAttrib(VBO, 0, 3, GL_FLOAT, 0, (void*)0);

    VAO.Unbind();
    VBO.Unbind();
    EBO.Unbind();
}

void Object2d::DrawObject() {
    DrawObject(nullptr, 0, "src/Shaders/DefaultVertexShader.vert", "src/Shaders/DefaultFragmentShader.frag");
}

void Object2d::Update(GLenum DrawType, int IndexSize) {
    ShaderProgram.Activate();
    VAO.Bind();

    if (EBO.ID) {
        glDrawElements(DrawType, IndexSize, GL_UNSIGNED_INT, 0);
    } else {
        glDrawArrays(DrawType, 0, Vertices->size());
    }

    VAO.Unbind();
}

void Object2d::DestroyObject() {
    VAO.Delete();
    VBO.Delete();
    EBO.Delete();
}