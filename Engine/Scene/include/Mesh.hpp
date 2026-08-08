#pragma once
#include <glad/glad.h>
#include <glm/glm/vec2.hpp>
#include <glm/glm/vec3.hpp> // glm::vec3
#include <glm/glm/vec4.hpp>
#include <vector>
#include "Texture.hpp"
#include "Shader.hpp"
#include <memory>

enum class DrawMode { 
    TRIANGLES,
    TRIANGLE_STRIP,
    TRIANGLE_FAN, 
    LINES, 
    POINTS 
}; 

struct Vertex {
    glm::vec3 position; // 3floats 96bits 12 bytes
    glm::vec4 color; // 4 floats - 16bytes
    glm::vec2 texcoord; // 8 bytes 
    glm::vec3 normal; // 3 floats - 12 bytes
    Vertex(glm::vec3 p,glm::vec4 c,glm::vec2 uv,glm::vec3 n) :position(p),color(c),texcoord(uv),normal(n)
    {}
}; //40 bytes per vertex 

class Mesh {
    public:
    GLuint VAO, VBO, EBO;
    std::vector<Vertex> vertices; 
    std::vector<uint32_t> indices; 
    std::vector<std::shared_ptr<Texture>> textures;
    DrawMode drawMode = DrawMode::TRIANGLES; // Default draw mode
    Mesh(std::vector<Vertex> vertices, std::vector<uint32_t> indices, std::vector<std::shared_ptr<Texture>> textures) : vertices(vertices), indices(indices), textures(textures) 
    { 
        setupMesh();
    }
    void Draw(Shader &shader);
    void setupMesh(); 
}; 

struct GPUMesh {
    GLuint VAO = 0;
    GLuint VBO = 0;
    GLuint EBO = 0;

    size_t indexCount = 0;
};


