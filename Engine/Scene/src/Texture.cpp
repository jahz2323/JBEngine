#define STB_IMAGE_IMPLEMENTATION
#include  "Texture.hpp"
#include <stb/stb_image.h>
#include <iostream> 


Texture2D::Texture2D(const std::string name, const char *path, int width, int height, int nChannels)
{   
    std::cout << "Attempting to load texture at : " << path << std::endl;
    //check if width and height match the image dimensions 
    glGenTextures(1, &this->texture); 
    glBindTexture(GL_TEXTURE_2D, this->texture);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    unsigned char *data = stbi_load(path, &width, &height, &nChannels, 0); 
    if (data){
        std::cout << "Successfully loaded texture: " << name << std::endl;
        this->name = name;
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else{
        std::cout << "Failed to load texture " << name << std::endl; 
    }
    stbi_image_free(data);
}

void Texture2D::setWrapping(GLenum method)
{
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, method); 
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, method); 
}

void Texture2D::bind(unsigned int unit)
{
    glActiveTexture(GL_TEXTURE0 + unit); 
    glBindTexture(GL_TEXTURE_2D, this->texture);
}