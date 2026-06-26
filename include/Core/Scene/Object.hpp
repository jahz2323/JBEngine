#pragma once

//Project includes 
#include <Core/Scene/Texture.hpp>
#include <Core/Scene/Mesh.hpp> 

//STL
#include <cmath>
#include <string>
#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <cmath> 
#include <memory>
#include <vector>

// External includes
#include <glm/glm/ext/scalar_constants.hpp>
#include <glm/glm/glm.hpp>
#include <glm/glm/gtc/matrix_transform.hpp>
#include <glm/glm/gtc/type_ptr.hpp>

struct Volume
{ 
    float width, height, depth; 
    Volume(float width, float height, float depth) : width(width), height(height), depth(depth) {}
};

struct Color { 
    glm::vec4 color; 
    static glm::vec4 convertFromASCII(std::string ascii); 
    static int HexadecimalToDecimal(std::string hex); 
    static float MinMax(float x, float min, float max); 
    Color(float r, float g,float b, float a) : color(r,g,b,a) {}
};

enum ObjectStateFlag{
    DIRTY = true, 
    CLEAN = false 
}; 

class Object{
    public:
    glm::vec3 position = glm::vec3(0.0f);
    glm::vec3 rotation = glm::vec3(0.0f);
    glm::vec3 scale = glm::vec3(1.0f);
    protected:
    std::shared_ptr<Texture> texture; 
    Mesh mesh; 
    glm::vec4 color; 
    glm::vec2 texcoord; 
    glm::mat4 modelMatrix = glm::mat4(1.0f);
    ObjectStateFlag state = DIRTY; 
    public:
    Object() {}
    virtual ~Object() = default; 
    virtual Mesh generateMesh() = 0; 
    Mesh& getMesh() {return mesh; }
    void setColor(const std::string &c);
    inline std::shared_ptr<Texture> getTexture(){ return this->texture; }
    void   setTextureCoordinates(std::vector<glm::vec2>& coords); 
    inline void setPosition(glm::vec3 pos) { this->position = pos; state = DIRTY; }
    inline void setRotation(glm::vec3 rotation) { this->rotation = rotation; state = DIRTY; }
    inline void setScale(glm::vec3 scale) { this->scale = scale; state = DIRTY; }
    inline void setTexture(std::shared_ptr<Texture> tex){this->texture = tex; }
    inline void setModelMatrix(glm::mat4 &mat4){this->modelMatrix=mat4;}
    inline glm::vec3 getPosition() const {return this->position; }
    inline glm::vec3 getScale() const {return this->scale;}
    inline glm::vec3 getRotation() const {return this->rotation;}
    inline glm::vec4 getColor() const {return color;}
    glm::mat4 getModelMatrix(); 
}; 

class Shape3D : public Object 
{
    public: 
    Shape3D(std::string c)
    {
        this->color = (Color::convertFromASCII(c)); 
    }
    virtual ~Shape3D() = default;
    virtual float getVolume() const= 0;
    virtual Mesh generateMesh() =0;
}; 

class Shape2D : public Object {
    public: 
    Shape2D(std::string c){
        this->color = (Color::convertFromASCII(c));
    } 
    virtual ~Shape2D() = default; 
    virtual float getArea()= 0; 
    virtual float getPerimeter()= 0; 
    virtual Mesh generateMesh() = 0; 
}; 

class Square : public Shape2D {
    protected: 
    float width; 
    float height;
    public: 
    Square(float size, std::string c) : width(size), height(size), Shape2D(c) {}
    ~Square() = default; 
    float getWidth(); 
    float getHeight(); 
    float getArea(); 
    float getPerimeter(); 
    Mesh generateMesh();
};

class Circle : public Shape2D { 
    protected: 
    float radius; 
    int faces;
    public:  
    Circle(float r, int f, std::string c): radius(r), faces(f), Shape2D(c) {}
    ~Circle() = default; 
    float getArea(); 
    float getPerimeter(); 
    float getRadius(); 
    Mesh generateMesh(); 
    inline void Set_Radius(float radius) {this->radius = radius; }
}; 

class Triangle : public Shape2D {
    protected:
    glm::vec3 v0; 
    glm::vec3 v1; 
    glm::vec3 v2; 
    public:
    Triangle(glm::vec3 v0, glm::vec3 v1, glm::vec3 v2, std::string c) : v0(v0), v1(v1), v2(v2), 
    Shape2D(c)  {}
    ~Triangle() = default; 
    float getArea(); 
    float getPerimeter(); 
    Mesh generateMesh(); 
};

class Cube: public Shape3D { 
    protected:
    float width, height, depth; 
    public: 
    Cube(float width, float height, float depth, std::string c) : width(width), height(height), depth(depth), 
    Shape3D(c) {}
    ~Cube() = default; 
    Mesh generateMesh() override ; 
    float getVolume() const override; 
}; 