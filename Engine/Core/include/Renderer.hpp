/**
 * 2DRenderer 
 * 
 * Handles OpenGL API draw calls
 * Shaders 
 * BUffers 
 * Rendering state 
 */

#pragma once

#include <vector> 
#include <memory> 
#include "Shader.hpp"
#include "Object.hpp"
#include "Light.hpp"

#include <glad/glad.h>
#include <GLFW/glfw3.h>
// #include "Window.hpp"

//forward declarations 
class MaterialManager;

struct Transforms {
    glm::mat4 viewMatrix = glm::mat4(0.0); 
    glm::mat4 projectionMatrix = glm::mat4(0.0); 
};     

class Renderer {
    private:
    // Window window; 
    protected:
    MaterialManager* materialManager; // Pointer to the material manager
    GLuint m_VBO, m_VAO, m_EBO; 
    
    std::vector<std::unique_ptr<Object>> objects; // store objects to draw 
    std::vector<std::unique_ptr<Light>> lights; // store lights to draw

    std::vector<Vertex> batchVertices;
    std::vector<int> batchIndices;

    public:
    Transforms transforms; 
    public:
    //constructor and destructor 
    Renderer(); 
    virtual ~Renderer(); 

    //class methods 
    virtual void Render() =0;
    void setMaterialManager(MaterialManager* manager) { this->materialManager = manager; }
    void addObject(std::unique_ptr<Object> obj){this->objects.push_back(std::move(obj)); }; 
    void addLight(std::unique_ptr<Light> light){this->lights.push_back(std::move(light)); };
}; 

class _2DRenderer : public Renderer{ 
    public: 
    _2DRenderer(){}
    ~_2DRenderer() = default;
    void Render(); 
};  

class _3DRenderer : public Renderer{
    public: 
    _3DRenderer(){}
    ~_3DRenderer() = default;
    void Render(); 
};