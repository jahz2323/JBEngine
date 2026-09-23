#pragma once
#include <glad/glad.h>
#include <string>

class Texture 
{ 
    public:
    GLuint texture; 
    std::string name;
    Texture() {}
    ~Texture() = default;
    virtual void bind(unsigned int unit) = 0;
    inline GLuint getTextureObject(){return this->texture; }
};

class Texture2D : public Texture 
{
    public:
    Texture2D(const std::string name, const char *path, int width, int height, int nChannels);
    void bind(unsigned int unit) override;
    void setWrapping(GLenum method);
};


class Texture3D 
{
    Texture3D(const std::string name, const char *path, int width, int height, int nChannels);
    void bind(unsigned int unit);
    void setWrapping(GLenum method);
};