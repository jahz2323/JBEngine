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
    glm::mat4 viewMatrix = glm::mat4(1.0); 
    glm::mat4 projectionMatrix = glm::mat4(1.0); 
};     

class Renderer {
    private:
    // Window window; 
    protected:
    GLuint m_VBO, m_VAO, m_EBO; 

    Transforms transforms; 
    std::vector<std::unique_ptr<Object>> objects; // store objects to draw 
    std::vector<Vertex> batchVertices;
    std::vector<int> batchIndices;
    
    std::unique_ptr<Shader> shader;

    public:
    //constructor and destructor 
    Renderer(); 
    virtual ~Renderer(); 

    //class methods 
    virtual void setup() = 0; 
    virtual void combineMeshes()= 0;
    virtual void setShader(const char *vs, const char *fs)=0; 
    virtual void draw() =0;
    void drawMesh(Mesh &mesh);
    void addObject(std::unique_ptr<Object> obj){this->objects.push_back(std::move(obj)); }; 
    void deleteObject(int ObjId){this->objects.erase(objects.begin()+ObjId); }
  
    // shader related methods     
    void setUniform1i(GLuint shaderID, const char * label, int value); 
    void setUniform1f(GLuint shaderID, const char * label, float value); 
    void setUniformMat4(GLuint shaderID, const char * label, const glm::mat4 &value); 
    void useShader(); 
}; 

class _2DRenderer : public Renderer{ 
    public: 
    _2DRenderer(); 
    ~_2DRenderer(); 

    void combineMeshes();
    void setup(); 
    void setShader(const char *vs, const char *fs); 
    void draw(); 
};  

class _3DRenderer : public Renderer{
    public: 
    _3DRenderer(); 
    ~_3DRenderer(); 

    void combineMeshes(); 
    void setup(); 
    void setShader(const char *vs, const char *fs); 
    void draw(); 
};