#ifndef SHADER_CLASS_H
#define SHADER_CLASS_H

#include <iostream>
#include <glad/glad.h>
#include <string>
#include <fstream>
#include <sstream>
#include <cerrno>
#include <format>

std::string GetFileContents(const char *FileName);

class Shader {
    public:
        GLuint ID;
        
        Shader(const char *VertexFile, const char *FragmentFile);
        Shader() = default;
        
        void Create(const char *VertexFile, const char *FragmentFile);
        void LogErrors();
        void Activate();
        void Delete();
};

#endif