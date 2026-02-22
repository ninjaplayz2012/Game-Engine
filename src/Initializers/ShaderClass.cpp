#include "Headers/ShaderClass.h"

std::string GetFileContents(const char* FileName) {
    std::ifstream input(FileName, std::ios::binary);

    if (!input.is_open()) {
        throw std::runtime_error(
            std::string("Failed to open file: ") + FileName
        );
    }

    input.seekg(0, std::ios::end);
    std::size_t size = input.tellg();
    input.seekg(0, std::ios::beg);

    std::string contents(size, '\0');
    input.read(contents.data(), size);

    return contents;
}

Shader::Shader(const char *VertexFile, const char *FragmentFile) {
    std::string VertexCode = GetFileContents(VertexFile);
    std::string FragmentCode = GetFileContents(FragmentFile);

    const char *VertexSource = VertexCode.c_str();
    const char *FragmentSource = FragmentCode.c_str();
    
    GLuint VertexShader = glCreateShader(GL_VERTEX_SHADER); 
    glShaderSource(VertexShader, 1, &VertexSource, NULL);
    glCompileShader(VertexShader);

    GLuint FragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(FragmentShader, 1, &FragmentSource, NULL);
    glCompileShader(FragmentShader);

    ID = glCreateProgram();
    
    glAttachShader(ID, VertexShader);
    glAttachShader(ID, FragmentShader);

    glLinkProgram(ID);
    
    glDeleteShader(VertexShader);
    glDeleteShader(FragmentShader);
}

void Shader::Create(const char *VertexFile, const char *FragmentFile) {
    std::string VertexCode = GetFileContents(VertexFile);
    std::string FragmentCode = GetFileContents(FragmentFile);

    const char *VertexSource = VertexCode.c_str();
    const char *FragmentSource = FragmentCode.c_str();
    
    GLuint VertexShader = glCreateShader(GL_VERTEX_SHADER); 
    glShaderSource(VertexShader, 1, &VertexSource, NULL);
    glCompileShader(VertexShader);

    GLuint FragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(FragmentShader, 1, &FragmentSource, NULL);
    glCompileShader(FragmentShader);

    ID = glCreateProgram();
    
    glAttachShader(ID, VertexShader);
    glAttachShader(ID, FragmentShader);

    glLinkProgram(ID);
    
    glDeleteShader(VertexShader);
    glDeleteShader(FragmentShader);
}

void Shader::Activate() {
    glUseProgram(ID);
}

void Shader::Delete() {
    glDeleteProgram(ID);
}