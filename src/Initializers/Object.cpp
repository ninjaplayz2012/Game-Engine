#include "Headers/Object.hpp"

void BaseObject::CreateTexture(const char* FilePath, GLuint TexturePosition, int DesiredChannels) {
    ObjectTexture.Create(GL_TEXTURE_2D, TexturePosition, (char*)FilePath, DesiredChannels, true);
    ObjectTexture.Bind(GL_TEXTURE_2D);
    
    ObjectTexture.SetParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    ObjectTexture.SetParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    ObjectTexture.SetParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    ObjectTexture.SetParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    
    ObjectTexture.GenImage2d(GL_TEXTURE_2D, 0, GL_RGBA, 0, GL_RGBA);
    
    ObjectTexture.Unbind();
}

void BaseObject::SetUniform(const char *Name, std::function<void(GLint)> setter) {
    GLint UniformId = glGetUniformLocation(ShaderProgram.ID, Name);
    UniformIds.emplace_back(UniformId, setter);
}

Shader *Object2d::CreateShader(const char* VertexShader, const char* FragmentShader) {
    std::vector<Vector2d> *Vertices = ObjectMesh->Vertices;
    std::vector<GLfloat> &VertexArray = ObjectMesh->VertexArray;
    
    Position = Vector2d(0.0f, 0.0f);
    int Size = Vertices->size();
    
    int TotalFloats = 0;
    for (Vector2d& v : *Vertices) {
        TotalFloats += 3;
        if (v.HasColor) TotalFloats += 4;
        if (v.HasTex)   TotalFloats += 2;
    }
    VertexArray.resize(TotalFloats);
    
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
    
    ObjectMesh->VBO.Create(VertexArray.data(), VertexArray.size() * sizeof(GLfloat));
    if (ObjectMesh->Indices != nullptr) ObjectMesh->EBO.Create(ObjectMesh->Indices->data(), ObjectMesh->Indices->size() * sizeof(GLuint));
    
    GLint uOffsetId = glGetUniformLocation(ShaderProgram.ID, "uOffset");
    UniformIds.emplace_back(uOffsetId, [this](GLint Location) {glUniform3f(Location, Position.x, Position.y, 0.0f);});
    
    return &ShaderProgram;
}

void Object2d::Bind() {
    ObjectMesh->VAO.Bind();
    ObjectMesh->VBO.Bind();
    if (ObjectMesh->EBO.ID) ObjectMesh->EBO.Bind();
}

void Object2d::Unbind() {
    ObjectMesh->VAO.Unbind();
    ObjectMesh->VBO.Unbind();
    if (ObjectMesh->EBO.ID) ObjectMesh->EBO.Unbind();
}

void Object2d::LinkAttrib(GLuint Layout, GLuint NumberComponents, GLenum Type, GLsizeiptr Stride, void *Offset) {
    ObjectMesh->VAO.LinkAttrib(ObjectMesh->VBO, Layout, NumberComponents, Type, Stride, Offset);
}

Shader *Object2d::CreateShader() {
    return CreateShader("src/Shaders/DefaultVertexShader.vert", "src/Shaders/DefaultFragmentShader.frag");
}

void Object2d::Update() {
    ShaderProgram.Activate();
    Bind();
    
    for (Uniform &Uni: UniformIds) {
        Uni.Set();
    }
    
    if (ObjectTexture.Created) {
        ObjectTexture.Bind(GL_TEXTURE_2D);
    }
}

void Object2d::Render(GLenum DrawType) {
    if (ObjectMesh->EBO.ID) {
        glDrawElements(DrawType, ObjectMesh->Indices->size(), GL_UNSIGNED_INT, 0);
    } else {
        glDrawArrays(DrawType, 0, ObjectMesh->Vertices->size());
    }
    
    Unbind();
}

void Object2d::DestroyObject() {
    ObjectMesh->VAO.Delete();
    ObjectMesh->VBO.Delete();
    if (ObjectMesh->EBO.ID) ObjectMesh->EBO.Delete();
}

Shader *Object3d::CreateShader(const char* VertexShader, const char* FragmentShader) {
    ObjectMesh->VAO.Bind();
    
    std::vector<Vector3d> *Vertices = ObjectMesh->Vertices;
    std::vector<GLfloat> &VertexArray = ObjectMesh->VertexArray;
    
    // REMOVED: Position = Vector3d(0.0f, 0.0f, 0.0f); <-- Do not overwrite local object positions!
    int Size = Vertices->size();
    
    int TotalFloats = 0;
    for (Vector3d& v : *Vertices) {
        TotalFloats += 3; // Positions
        if (v.HasColor)  TotalFloats += 4;
        if (v.HasTex)    TotalFloats += 2;
        if (v.HasNormal) TotalFloats += 3; // ADD THIS: Account for normal floats
    }
    VertexArray.resize(TotalFloats);
    
    int i = 0;
    for (Vector3d &v : *Vertices) {
        VertexArray[i++] = v.x;
        VertexArray[i++] = v.y;
        VertexArray[i++] = v.z;
        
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
        
        if (v.HasNormal) {
            VertexArray[i++] = v.NormalX;
            VertexArray[i++] = v.NormalY;
            VertexArray[i++] = v.NormalZ;
        }
    }
    
    ShaderProgram.Create(VertexShader, FragmentShader);
    
    ObjectMesh->VBO.Create(VertexArray.data(), VertexArray.size() * sizeof(GLfloat));
    if (ObjectMesh->Indices != nullptr) ObjectMesh->EBO.Create(ObjectMesh->Indices->data(), ObjectMesh->Indices->size() * sizeof(GLuint));
    
    GLint uOffsetId = glGetUniformLocation(ShaderProgram.ID, "Offset");
    UniformIds.emplace_back(uOffsetId, [this](GLint Location) {glUniform3f(Location, Position.x, Position.y, Position.z);});
    
    ObjectMesh->VAO.Unbind();
    
    return &ShaderProgram;
}

Shader *Object3d::CreateShader() {
    return CreateShader("src/Shaders/Default3dVertexShader.vert", "src/Shaders/Default3dFragmentShader.frag");
}

void Object3d::Bind() {
    ObjectMesh->VAO.Bind();
    ObjectMesh->VBO.Bind();
    if (ObjectMesh->EBO.ID) ObjectMesh->EBO.Bind();
}

void Object3d::Unbind() {
    ObjectMesh->VAO.Unbind();
    ObjectMesh->VBO.Unbind();
    if (ObjectMesh->EBO.ID) ObjectMesh->EBO.Unbind();
}

void Object3d::LinkAttrib(GLuint Layout, GLuint NumberComponents, GLenum Type, GLsizeiptr Stride, void *Offset) {
    ObjectMesh->VAO.Bind();
    ObjectMesh->VAO.LinkAttrib(ObjectMesh->VBO, Layout, NumberComponents, Type, Stride, Offset);
    ObjectMesh->VAO.Unbind();
}

void Object3d::Update(Camera &Cam) {
    ShaderProgram.Activate();
    Bind();
    
    for (Uniform &Uni: UniformIds) {
        Uni.Set();
    }
    
    if (ObjectTexture.Created) {
        glActiveTexture(GL_TEXTURE0);
        ObjectTexture.Bind(GL_TEXTURE_2D);
    }
    
    Cam.HandleMatrix(ShaderProgram, "CameraMatrix");
    
    glm::mat4 ModelMatrix = glm::mat4(1.0f);
    glUniformMatrix4fv(glGetUniformLocation(ShaderProgram.ID, "ModelMatrix"), 1, GL_FALSE, glm::value_ptr(ModelMatrix));
}

void Object3d::Render(GLenum DrawType) {
    if (ObjectMesh->EBO.ID) {
        glDrawElements(DrawType, ObjectMesh->Indices->size(), GL_UNSIGNED_INT, 0);
    } else {
        glDrawArrays(DrawType, 0, ObjectMesh->Vertices->size());
    }
    
    Unbind();
}

void Object3d::DestroyObject() {
    ObjectMesh->VAO.Delete();
    ObjectMesh->VBO.Delete();
    if (ObjectMesh->EBO.ID) ObjectMesh->EBO.Delete();
}