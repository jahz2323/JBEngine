#pragma once
#include <glad/glad.h>


class Texture { 
    protected:
    GLuint texture; 
    public:
    void loadTexture(const char *path, int width, int height, int nChannels); 
    void bind(); 
};

class Texture2D : public Texture {
};

class Texture3D {

};