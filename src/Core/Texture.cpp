#define STB_IMAGE_IMPLEMENTATION
#include <Core/Scene/Texture.hpp> 
#include <stb/stb_image.h>
#include <iostream> 

void Texture::loadTexture(const char *path, int width, int height, int nChannels){
    unsigned char *data = stbi_load(path, &width, &height, &nChannels, 0); 
    if (data){
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else{
        std::cout << "Failed to load texture " << std::endl; 
    }
    stbi_image_free(data);
}

void Texture::bind(){
    glBindTexture(GL_TEXTURE_2D, this->texture);
}