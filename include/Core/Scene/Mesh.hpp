#pragma once
#include <glad/glad.h>
#include <glm/glm/vec2.hpp>
#include <glm/glm/vec3.hpp> // glm::vec3
#include <glm/glm/vec4.hpp>
#include <vector>
struct Vertex {
    glm::vec3 position; // 3floats 96bits 12 bytes
    glm::vec4 color; // 4 floats - 16bytes
    glm::vec2 texcoord; // 8 bytes 
    Vertex(glm::vec3 p,glm::vec4 c,glm::vec2 uv) :position(p),color(c),texcoord(uv)
    {}
}; //40 bytes per vertex 

struct Mesh {
    std::vector<Vertex> vertices; 
    std::vector<uint32_t> indices; 
}; 

struct GPUMesh {
    GLuint VAO = 0;
    GLuint VBO = 0;
    GLuint EBO = 0;

    size_t indexCount = 0;
};


