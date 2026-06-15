#pragma once
#include <glm/glm/vec3.hpp> // glm::vec3
#include <Core/Scene/Mesh.hpp> 
#include <glm/glm/ext/scalar_constants.hpp>
#include <glm/glm/glm.hpp>
#include <glm/glm/gtc/matrix_transform.hpp>
#include <glm/glm/gtc/type_ptr.hpp>
#include <cmath>
#include <string>
#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <cmath> 
#include <memory>

#include <Core/Scene/Texture.hpp>


struct Color { 
    glm::vec4 color; 
    static glm::vec4 convertFromASCII(std::string ascii); 
    static int HexadecimalToDecimal(std::string hex); 
    static float MinMax(float x, float min, float max); 
    Color(float r, float g,float b, float a) : color(r,g,b,a) {}
};

/**
 * Class Object 
 * Object has:
 *  
 * NextID, 
 * Object_Position, 
 * IsStatic, 
 */

class Object{
    public:
    glm::mat4 modelMatrix; 
    float rotation; 
    glm::vec3 position; // centre coords, ((w//2, h//2))
    glm::vec2 scale; 

    bool state; 
    std::shared_ptr<Texture> texture; 
    Mesh mesh; 
    GPUMesh gpumesh; 

    glm::vec4 color; 
    glm::vec2 texcoord; 


    //CONSTRUCTORS 
    Object() {}
    virtual ~Object() = default; 
    virtual Mesh generateMesh() = 0; 
    Mesh& getMesh() {
        return mesh; 
    }

    inline void setPosition(glm::vec3 pos) {
        this->position = pos; 
    }
    inline glm::vec3 getPosition() const {
        return this->position; 
    }

    void setStatic(bool state);
    bool isStatic(); 
 
    inline void setTexture(std::shared_ptr<Texture> tex){
        this->texture = tex; 
    }
    inline std::shared_ptr<Texture> getTexture(){
        return this->texture; 
    }
    glm::mat4 getModelMatrix()
    {
        return this->modelMatrix; 
    }
}; 

class Shape2D : public Object {
    private:
    bool static_state; 
    
    public: 
    Shape2D(std::string c){
        this->color = (Color::convertFromASCII(c));
    } 
    virtual ~Shape2D() = default; 

    virtual float getArea()= 0; 
    virtual float getPerimeter()= 0; 
    virtual Mesh generateMesh() = 0; 
    void setColor(const std::string &c); 
    inline glm::vec4 getColor() const {return color;}
    bool isStatic(); 
}; 

class Square : public Shape2D {
    private: 
    static int object;
    
    public: 
    float width; 
    float height;
    Square(float size, std::string c) : width(size), height(size), Shape2D(c) {}
    ~Square() = default; 

    //overridden member functions 
    float getWidth(); 
    float getHeight(); 
    float getArea(); 
    float getPerimeter(); 
    Mesh generateMesh();
};

class Circle : public Shape2D { 
    private: 
    static int object;
   
    public: 
    float radius; 
    int faces; 
    Circle(float r, int f, std::string c): radius(r), faces(f), Shape2D(c) {}

    ~Circle() = default; 
    //overridden members 
    float getArea(); 
    float getPerimeter(); 
    float getRadius(); 
    Mesh generateMesh(); 

    //class-independant 
    inline void Set_Radius(float radius) {
        this->radius = radius; 
    }
}; 

class Triangle : public Shape2D {
    private:
    static int object;
    public:
    glm::vec3 v0; 
    glm::vec3 v1; 
    glm::vec3 v2; 

    Triangle(glm::vec3 v0, glm::vec3 v1, glm::vec3 v2, std::string c) : v0(v0), v1(v1), v2(v2), Shape2D(c)  {}
    ~Triangle() = default; 
    float getArea(); 
    float getPerimeter(); 
    Mesh generateMesh(); 
};

// class Camera : public Object { 

//     void rotateX(int angle); 
//     void rotateY(int angle);
//     void rotateZ(int angle);
// };