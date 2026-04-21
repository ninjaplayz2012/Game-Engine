#include "Headers/TextureClass.hpp"

Texture::Texture(GLenum TextureType, GLenum TexturePosition, char *Path, const int DesiredChannels, bool FlipVertically) {
    stbi_set_flip_vertically_on_load(FlipVertically);
    Bytes = stbi_load(Path, &ImgWidth, &ImgHeight, &NumberColorChannels, DesiredChannels);
    
    glGenTextures(1, &ID);
    glActiveTexture(TexturePosition);
    
    Created = true;
}

void Texture::Create(GLenum TextureType, GLenum TexturePosition, char *Path, const int DesiredChannels, bool FlipVertically) {
    stbi_set_flip_vertically_on_load(FlipVertically);
    Bytes = stbi_load(Path, &ImgWidth, &ImgHeight, &NumberColorChannels, DesiredChannels);
    
    glGenTextures(1, &ID);
    glActiveTexture(TexturePosition);
    
    Created = true;
}

void Texture::SetParameteri(GLenum TextureType, GLenum Parameter, GLint Value) {
    glTexParameteri(TextureType, Parameter, Value);
}

void Texture::SetParameterfv(GLenum TextureType, GLenum Parameter, GLfloat *Value) {
    glTexParameterfv(TextureType, Parameter, Value);
}


void Texture::GenImage2d(GLenum TextureType, GLint Level, GLint InternalColorType, GLint Border, GLenum ColorType) {
    glTexImage2D(TextureType, Level, InternalColorType, ImgWidth, ImgHeight, Border, ColorType, GL_UNSIGNED_BYTE, Bytes);
    glGenerateMipmap(GL_TEXTURE_2D);
}


void Texture::Bind(GLenum TextureType) {
    glBindTexture(TextureType, ID);
}

void Texture::UnBind() {
    stbi_image_free(Bytes);
    glBindTexture(GL_TEXTURE_2D, 0);
}

void Texture::Delete() {
    glDeleteTextures(1, &ID);
}