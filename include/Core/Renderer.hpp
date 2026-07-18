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
#include <Core/Shader.hpp>
#include <Core/Scene/Object.hpp>
// #include <Core/Window.hpp>

struct Transforms {
    glm::mat4 viewMatrix = glm::mat4(0.0); 
    glm::mat4 projectionMatrix = glm::mat4(0.0); 
};     

class Renderer {
    private:
    // Window window; 
    protected:
    GLuint m_VBO, m_VAO, m_EBO; 
    std::vector<std::unique_ptr<Object>> objects; // store objects to draw 
    std::vector<Vertex> batchVertices;
    std::vector<int> batchIndices;
    std::unique_ptr<Shader> shader;

    public:
    Transforms transforms; 
    public:
    //constructor and destructor 
    Renderer(); 
    virtual ~Renderer(); 

    //class methods 
    virtual void setShader(const char *vs, const char *fs)=0; 
    virtual void Render() =0;
    void addObject(std::unique_ptr<Object> obj){this->objects.push_back(std::move(obj)); }; 
  
    // shader related methods     
    void setUniform1i(GLuint shaderID, const char * label, int value); 
    void setUniform1f(GLuint shaderID, const char * label, float value); 
    void setUniformMat4(GLuint shaderID, const char * label, const glm::mat4 &value); 
    void useShader(); 
}; 

class _2DRenderer : public Renderer{ 
    public: 
    _2DRenderer(){}
    ~_2DRenderer() = default;

    void setShader(const char *vs, const char *fs); 
    void Render(); 
};  

class _3DRenderer : public Renderer{
    public: 
    _3DRenderer(){}
    ~_3DRenderer() = default;

    void setShader(const char *vs, const char *fs); 
    void Render(); 
};