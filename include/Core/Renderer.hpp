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


struct Transforms {
    glm::mat4 viewMatrix = glm::mat4(1.0); 
    glm::mat4 projectionMatrix = glm::mat4(1.0); 
};     

class Renderer {
    private: 
    
    protected:
    GLuint VAO=0;
    GLuint VBO=0;
    GLuint EBO=0;
    Transforms t; 
    std::vector<std::unique_ptr<Object>> objects; // store objects to draw 
    std::unique_ptr<Shader> shader;
    std::vector<Vertex> BatchVertices;
    std::vector<int> BatchIndices;
    
    public: 
    Renderer(); 
    virtual ~Renderer() = default; 

    virtual void combineMeshes()= 0;
    virtual void setupBuffer()=0; 
    virtual void setupShaders(const char *vs, const char *fs)=0; 
    virtual void draw() =0;
    void drawMesh(Mesh &mesh);
    void addObject(std::unique_ptr<Object> obj){
        this->objects.push_back(std::move(obj)); 
    }; 
    void deleteObject(int ObjId){
        this->objects.erase(objects.begin()+ObjId); 
    }
    GLuint getUniform(std::string label); 
}; 

class _2DRenderer : public Renderer{ 
    public: 
    _2DRenderer(); 
    ~_2DRenderer(); 

    void combineMeshes();
    void setupBuffer(); 
    void setupShaders(const char *vs, const char *fs); 
    void draw(); 
};  

class _3DRenderer : public Renderer{

};