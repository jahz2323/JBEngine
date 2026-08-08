#pragma once 
#include <glm/glm/glm.hpp>

class Light 
{
    public: 
    glm::vec3 position; 
    glm::vec3 color; 
    float intensity; 

    Light(const glm::vec3& pos, const glm::vec3& col, float intens) 
        : position(pos), color(col), intensity(intens) {}

    void setPosition(const glm::vec3& pos) { position = pos; }
    void setColor(const glm::vec3& col) { color = col; }
    void setIntensity(float intens) { intensity = intens; }

    glm::vec3 getPosition() const { return position; }
    glm::vec3 getColor() const { return color; }
    float getIntensity() const { return intensity; }
};

class PointLight : public Light
{
    public: 
    glm::vec3 position; 
    glm::vec3 color; 
    glm::vec3 target_position;
    float intensity; 

    PointLight(const glm::vec3& pos, const glm::vec3& col, float intens) 
        : Light(pos, col, intens) {
        //set target to point at negative y direction by default
        target_position = pos + glm::vec3(0.0f, -1.0f, 0.0f);
    }
    
    void setTargetPosition(const glm::vec3& target_pos) { target_position = target_pos; }
    glm::vec3 getTargetPosition() const { return target_position; }
};
