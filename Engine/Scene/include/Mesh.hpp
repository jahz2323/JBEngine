#pragma once
#include <glad/glad.h>
#include <glm/glm/vec2.hpp>
#include <glm/glm/vec3.hpp> // glm::vec3
#include <glm/glm/vec4.hpp>
#include <vector>
#include "Texture.hpp"
#include "Shader.hpp"
#include <memory>

/**
 * TODO: 
 * Dynamic packing 
 * 
 * struct VertexAttribute {
 *  Name, 
 *  Type, 
 *  count,
 *  size
 *  offset
 * }
 * 
 * struct VertexLayout {
 * std::vector<VertexAttribute> attributes;
 * size_t stride;
 * addAttribt 
 * } 
 * 
 * struct DynamicMesh {
 *   
 *  uploadToGPU()
 * }
 * 
 */


enum class DrawMode { 
    TRIANGLES,
    TRIANGLE_STRIP,
    TRIANGLE_FAN, 
    LINES, 
    POINTS 
}; 

struct Vertex {
    glm::vec3 position; 
    glm::vec4 color; 
    glm::vec2 texcoord; 
    glm::vec3 normal; 
    Vertex(glm::vec3 p,glm::vec4 c,glm::vec2 uv,glm::vec3 n) :position(p),color(c),texcoord(uv),normal(n)
    {}
}; //48 bytes per vertex 

class Mesh {
    public:
    GLuint VAO, VBO, EBO;
    std::vector<Vertex> vertices; 
    std::vector<uint32_t> indices; 
    DrawMode drawMode = DrawMode::TRIANGLES; // Default draw mode
    Mesh(std::vector<Vertex> vertices, std::vector<uint32_t> indices) : vertices(vertices), indices(indices)
    { 
        setupMesh();
    }
    void Draw();
    void setupMesh(); 
}; 

struct GPUMesh {
    GLuint VAO = 0;
    GLuint VBO = 0;
    GLuint EBO = 0;
    size_t indexCount = 0;
};


