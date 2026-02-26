#include "Headers/Object.h"

void Object2d::DrawObject(GLuint *Indices, int IndexSize, const char* VertexShader, const char* FragmentShader) {
    this->Indices = Indices;

    Position = Vector2d(0.0, 0.0);
    int Size = Vertices->size();
    
    int FloatsPerVertex = 3;
    if (Vertices->size() > 0) {
        if ((*Vertices)[0].HasColor) FloatsPerVertex += 4;
        if ((*Vertices)[0].HasTex)   FloatsPerVertex += 2;
    }

    VertexArray.resize(Size * FloatsPerVertex);
    
    int i = 0;

    for (Vector2d &v : *Vertices) {
        VertexArray[i++] = v.x;
        VertexArray[i++] = v.y;
        VertexArray[i++] = 0.0f;

        if (v.HasColor) {
            VertexArray[i++] = v.r;
            VertexArray[i++] = v.g;
            VertexArray[i++] = v.b;
            VertexArray[i++] = v.a;
        }

        if (v.HasTex) {
            VertexArray[i++] = v.TexX;
            VertexArray[i++] = v.TexY;
        }
    }

    ShaderProgram.Create(VertexShader, FragmentShader);
    
    VAO.Bind();
    VBO.Create(VertexArray.data(), VertexArray.size() * sizeof(GLfloat));
    if (Indices && IndexSize) EBO.Create(Indices, IndexSize * sizeof(GLuint));
    
    GLint uOffsetId = glGetUniformLocation(ShaderProgram.ID, "uOffset");
    UniformIds.emplace_back(uOffsetId, [this](GLint Location) {glUniform3f(Location, Position.x, Position.y, 0.0f);});
}

void Object2d::CreateTexture(char* FilePath) {
    Texture0.Create(GL_TEXTURE_2D, GL_TEXTURE0, FilePath, 0, true);
    Texture0.Bind(GL_TEXTURE_2D);

    Texture0.SetParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    Texture0.SetParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    Texture0.SetParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);

    Texture0.GenImage2d(GL_TEXTURE_2D, 0, GL_RGBA, 0, GL_RGBA);

    Texture0.UnBind();
}

void Object2d::LinkAttrib(GLuint Layout, GLuint NumberComponents, GLenum Type, GLsizeiptr Stride, void *Offset) {
    VAO.LinkAttrib(VBO, Layout, NumberComponents, Type, Stride, Offset);
}

void Object2d::Unbind() {
    VAO.Unbind();
    VBO.Unbind();
    if (EBO.ID) EBO.Unbind();
}

void Object2d::DrawObject() {
    DrawObject(nullptr, 0, "src/Shaders/DefaultVertexShader.vert", "src/Shaders/DefaultFragmentShader.frag");
}

void Object2d::Update(GLenum DrawType, int IndexSize) {
    ShaderProgram.Activate();
    VAO.Bind();
    
    for (Uniform &Uni: UniformIds) {
        Uni.Set();
    }
    
    if (Texture0.Created) {
        Texture0.Bind(GL_TEXTURE_2D);
    }
    
    if (EBO.ID) {
        glDrawElements(DrawType, IndexSize, GL_UNSIGNED_INT, 0);
    } else {
        glDrawArrays(DrawType, 0, Vertices->size());
    }
}

void Object2d::SetUniform(const char *Name, std::function<void(GLint)> setter) {
    GLint UniformId = glGetUniformLocation(ShaderProgram.ID, Name);
    UniformIds.emplace_back(UniformId, setter);
}

void Object2d::Render() {
    glUseProgram(ShaderProgram.ID);
    VAO.Unbind();
}

void Object2d::DestroyObject() {
    VAO.Delete();
    VBO.Delete();
    if (EBO.ID) EBO.Delete();
}