#include "Headers/ShaderClass.hpp"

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
    
    GLint Compiled; 
    glGetShaderiv(VertexShader, GL_COMPILE_STATUS, &Compiled); // Checks if the shader failed to compile
    if (!Compiled) {
        char log[512]; 
        glGetShaderInfoLog(VertexShader, 512, nullptr, log); // Retrieves error information (max 512 char, and writing to log string, with a ptr that will point to the size of the log)
        std::cerr << std::format("Shader compile error in '{}':\n{}\n", VertexFile, log);
    }
    
    glGetShaderiv(FragmentShader, GL_COMPILE_STATUS, &Compiled);
    if (!Compiled) {
        char log[512]; glGetShaderInfoLog(FragmentShader, 512, nullptr, log);
        std::cerr << std::format("Shader compile error in '{}':\n{}\n", FragmentFile, log);
    }
    
    ID = glCreateProgram();
    
    glAttachShader(ID, VertexShader);
    glAttachShader(ID, FragmentShader);
    
    glLinkProgram(ID);
    
    glDeleteShader(VertexShader);
    glDeleteShader(FragmentShader);
    
    GLint Linked;
    glGetProgramiv(ID, GL_LINK_STATUS, &Linked);
    if (!Linked) {
        char log[512];
        glGetProgramInfoLog(ID, 512, nullptr, log);
        std::cerr << std::format("Shader link error:\n{}\n", log);
    }
}

void Shader::LogErrors() {
    GLint Success;
    glGetProgramiv(ID, GL_LINK_STATUS, &Success);
    if (!Success) {
        char Log[512]; glGetProgramInfoLog(ID, 512, nullptr, Log);
        std::cerr << "Shader link error: " << Log << std::endl;
    }
    
    glGetProgramiv(ID, GL_COMPILE_STATUS, &Success);
    if (!Success) {
        char Log[512]; glGetProgramInfoLog(ID, 512, nullptr, Log);
        std::cerr << "Shader link error: " << Log << std::endl;
    }
}

void Shader::Activate() {
    glUseProgram(ID);
}

void Shader::Delete() {
    glDeleteProgram(ID);
}