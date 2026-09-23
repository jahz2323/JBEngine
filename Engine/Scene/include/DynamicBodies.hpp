#pragma once
#define _USE_MATH_DEFINES
#include <memory>
#include "Object.hpp"
#include "glm/glm/glm.hpp"
#include <math.h>
#include <vector>
#include <cmath>


#define GRAVITY 9.81f
using namespace std;
using namespace glm;

class DynamicBody 
{
    private: 
    float velocity = 0.0f; 
    float acceleration = 0.0f; 
    float mass = 1.0f; 
    vec3 direction = normalize(vec3(0.0f, 0.0f, 0.0f));

    public:
    DynamicBody(float mass) : mass(mass) {}
    ~DynamicBody() = default;

    //Setters 
    void setVelocity(float newVelocity) {
        velocity = newVelocity;
    }
    void setAcceleration(float newAcceleration) {
        acceleration = newAcceleration;
    }
    void setDirection(const vec3& newDirection) {
        direction = normalize(newDirection);
    }
    void setMass(float newMass) {
        mass = newMass;
    }

    //Getters
    float getVelocity() const {
        return velocity;
    }
    float getAcceleration() const {
        return acceleration;
    }
    vec3 getDirection() const {
        return direction;
    }
    float getMass() const {
        return mass;
    }
}; 


class Wave2D : public DynamicBody, public Shape2D
{
    private:
    int width;
    int height;
    public:
    Wave2D(int width, int height, float mass, const std::string c)
    : Shape2D(c), DynamicBody(mass) {
        // Uses normal triangles, indexed drawing 

        //create a grid of rectangle strips to represent the wave surface
        this->width = width;
        this->height = height;
        
        //assume each square has a size of 1.0f for simplicity, can be adjusted later
        float squareSize = 1.0f;
        
        this->mesh.vertices.reserve(width * height);
        this->mesh.indices.reserve(width * height * 5); 

        for (int y =0; y<height; y++){
            for(int x =0; x<width; x++){
                vec3 position = vec3(x * squareSize, y * squareSize, 0.0f);
                vec4 color = this->color;
                vec2 texcoord = vec2(static_cast<float>(x) / (width - 1), static_cast<float>(y) / (height - 1));
                vec3 normal = vec3(0.0f, 0.0f, 1.0f);
                this->mesh.vertices.push_back({position, color, texcoord, normal});
            }
        }
        
        this->mesh.indices.reserve(width*height*6);

        int rowStride = width; // Number of vertices in a row
        for (int y = 0; y < height - 1; y++) {
            for (int x = 0; x < width - 1; x++) {
                int bottomleft = y * width +  x; 
                int bottomright = bottomleft + 1;
                int topleft = (y + 1) * width + x;
                int topright = topleft + 1;

                this->mesh.indices.push_back(bottomleft);
                this->mesh.indices.push_back(bottomright);
                this->mesh.indices.push_back(topleft);

                this->mesh.indices.push_back(topleft);
                this->mesh.indices.push_back(topright);
                this->mesh.indices.push_back(bottomright);
            }
        }

        this->mesh.setupMesh();
    }
    float getArea() override {
        return static_cast<float>(width * height);
    }
    float getPerimeter() override {
        return static_cast<float>(2 * (width + height));
    }
    float getWidth() {
        return static_cast<float>(width);
    }
    float getHeight() {
        return static_cast<float>(height);
    }
  
    void update(float time) {
        // vec2 d1 = normalize(vec2(1.0f, 1.0f)); 
        // vec2 d2 = normalize(vec2(1.0f, 0.3f));
        // vec2 d3 = normalize(vec2(-0.2f, -1.0f));

        // //Speed 
        // float s1 = 0.5f;
        // float s2 = 0.3f;
        // float s3 = 0.8f;

        // //Wavelength L
        // float L1 = 10.0f; // Increased wavelength so waves span multiple squares
        // float L2 = 5.0f;
        // float L3 = 2.5f;

        // // Frequencies 
        // float f1 = 0.2f; 
        // float f2 = 0.4f; 
        // float f3 = 0.15f;

        // // Angular frequencies w=2*pi/L
        // float w1 = 2.0f * M_PI / L1;
        // float w2 = 2.0f * M_PI / L2;
        // float w3 = 2.0f * M_PI / L3;

        // // Amplitude 
        // float a1 = 0.3f; 
        // float a2 = 0.15f; 
        // float a3 = 0.008f;

        // // Phase constnat - S * xpi/L 
        // float phi1 = s1 * w1;
        // float phi2 = s2 * w2;
        // float phi3 = s3 * w3;

        // // For each Plane2D, update vertices based on the wave function
        // for (auto& squareptr : squarePtrs) {

        //     Square* square = squareptr; // Get the raw pointer to the square
        //     vec3 squarePos = square->getPosition();
        //     std::vector<Vertex>& vertices = square->getMesh().vertices;
        //     int numVertices = vertices.size();

        //     for (int i = 0; i < numVertices; ++i) {
        //         // calculate relative position of vertex in world space
        //         float WorldX = squarePos.x + square->getMesh().vertices[i].position.x;
        //         float WorldZ = squarePos.z + square->getMesh().vertices[i].position.y; 

        //         // Calculate the dot products for the three wave directions
        //         float dot1 = dot(vec2(WorldX, WorldZ), d1);
        //         float dot2 = dot(vec2(WorldX, WorldZ), d2);
        //         float dot3 = dot(vec2(WorldX, WorldZ), d3);

        //         // wave functions h(x, y, z) = a * sin(w * dot - s * time + p)
        //         float y1 = a1 * sin(w1 * dot1 * time + phi1);
        //         float y2 = a2 * sin(w2 * dot2 * time + phi2);
        //         float y3 = a3 * sin(w3 * dot3 * time + phi3);

        //         float newY = y1 + y2 + y3; // Combine the three waves
                
        //         vertices[i].position.z = newY; // Update the vertex position


        //         // Normal Calculations - Binormal and Tangent Vectors 
        //         float dhdx = a1 * w1 * cos(w1 * dot1 * time + phi1) * d1.x + 
        //                a2 * w2 * cos(w2 * dot2 * time + phi2) * d2.x + 
        //                a3 * w3 * cos(w3 * dot3 * time + phi3) * d3.x;

        //         float dhdz = a1 * w1 * cos(w1 * dot1 * time + phi1) * d1.y + 
        //                a2 * w2 * cos(w2 * dot2 * time + phi2) * d2.y + 
        //                a3 * w3 * cos(w3 * dot3 * time + phi3) * d3.y;

        //         vec3 tangent = normalize(vec3(1.0f, 0.0f, dhdx));
        //         vec3 binormal = normalize(vec3(0.0f, 1.0f, dhdz));
        //         vec3 normal = normalize(vec3(-dhdx, -dhdz, -1.0f)); // Normal vector pointing upwards

        //         vertices[i].normal = normal; // Update the vertex normal
        //     }
        //     square->getMesh().setupMesh(); // Update the mesh after modifying vertices
        // }
    }

    
};