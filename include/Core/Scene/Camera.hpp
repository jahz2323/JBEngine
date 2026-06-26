#pragma once 

#include <glad/glad.h>
#include <glm/glm/vec3.hpp> // glm::vec3

struct Transform{ 
    glm::vec3 translation, scale, rotation;

    Transform(); 
}; 