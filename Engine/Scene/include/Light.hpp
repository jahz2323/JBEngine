#pragma once
#include <glm/glm/glm.hpp>

class Light
{
public:
    glm::vec3 position;
    glm::vec3 color;
    float intensity;
    glm::vec3 ambient;
    glm::vec3 diffuse;
    glm::vec3 specular;

    Light(const glm::vec3 &pos, const glm::vec3 &col, const glm::vec3 &amb = glm::vec3(0.1f), const glm::vec3 &diff = glm::vec3(0.5f), const glm::vec3 &spec = glm::vec3(1.0f), float intensity = 1.0f)
        : position(pos), color(col), intensity(intensity), ambient(amb), diffuse(diff), specular(spec) {}

    void setPosition(const glm::vec3 &pos) { position = pos; }
    void setColor(const glm::vec3 &col) { color = col; }
    void setIntensity(float intensity) { intensity = intensity; }

    glm::vec3 getPosition() const { return position; }
    glm::vec3 getColor() const { return color; }
    float getIntensity() const { return intensity; }
    glm::vec3 getAmbient() const { return ambient; }
    glm::vec3 getDiffuse() const { return diffuse; }
    glm::vec3 getSpecular() const { return specular; }
};

class PointLight : public Light
{
public:
    glm::vec3 target_position;
    float intensity;

    PointLight(const PointLight &) = default;
    PointLight(const glm::vec3 &pos, const glm::vec3 &target_pos, const glm::vec3 &col, const glm::vec3 &amb, const glm::vec3 &diff, const glm::vec3 &spec, float intensity) : Light(pos, col, amb, diff, spec, intensity), target_position(target_pos) {}
    void setTargetPosition(const glm::vec3 &target_pos) { target_position = target_pos; }
    glm::vec3 getTargetPosition() const { return target_position; }
};
