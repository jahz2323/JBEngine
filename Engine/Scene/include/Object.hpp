#pragma once

// Project includes
#include "Texture.hpp"
#include "Mesh.hpp"
#include "Material.hpp"

// STL
#include <cmath>
#include <string>
#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <cmath>
#include <memory>
#include <vector>

// External includes
#define GLM_SWIZZLE
#include <glm/glm/ext/scalar_constants.hpp>
#include <glm/glm/glm.hpp>
#include <glm/glm/gtc/matrix_transform.hpp>
#include <glm/glm/gtc/type_ptr.hpp>

enum ObjectStateFlag
{
    DIRTY = true,
    CLEAN = false
};

struct Color
{
    glm::vec4 color;
    static glm::vec4 convertFromASCII(std::string ascii);
    static int HexadecimalToDecimal(std::string hex);
    static float MinMax(float x, float min, float max);
    Color(float r, float g, float b, float a) : color(r, g, b, a) {}
};

class Object
{
public:
    glm::vec3 position = glm::vec3(0.0f);
    glm::vec3 rotation = glm::vec3(0.0f);
    glm::vec3 scale = glm::vec3(1.0f);

protected:
    Mesh mesh = Mesh({}, {});
    MaterialID materialID = DEFAULT_MATERIAL_ID; // Default material ID

    glm::vec4 color;
    glm::vec2 texcoord;
    glm::vec3 normal;
    glm::mat4 modelMatrix = glm::mat4(1.0f);
    ObjectStateFlag state = DIRTY;

public:
    Object() = default;
    virtual ~Object() = default;
    Mesh &getMesh() { return this->mesh; }
    void setColor(const std::string &c);

    inline void setPosition(glm::vec3 pos)
    {
        this->position = pos;
        state = DIRTY;
    }
    inline void setRotation(glm::vec3 rotation)
    {
        this->rotation = rotation;
        state = DIRTY;
    }
    inline void setRotationX(float angle)
    {
        this->rotation.x = angle;
        state = DIRTY;
    }
    inline void setRotationY(float angle)
    {
        this->rotation.y = angle;
        state = DIRTY;
    }
    inline void setRotationZ(float angle)
    {
        this->rotation.z = angle;
        state = DIRTY;
    }
    inline void setScale(glm::vec3 scale)
    {
        this->scale = scale;
        state = DIRTY;
    }
    inline void setMaterialID(MaterialID id)
    {
        this->materialID = id;
    }

    inline MaterialID getMaterialID() const { return this->materialID; }
    inline glm::vec3 getPosition() const { return this->position; }
    inline glm::vec3 getScale() const { return this->scale; }
    inline glm::vec3 getRotation() const { return this->rotation; }
    inline glm::vec3 getNormal() const { return this->normal; }
    inline glm::vec4 getColor() const { return color; }

    glm::mat4 getModelMatrix();
};

class Shape3D : public Object
{
public:
    Shape3D(const std::string c) { this->color = (Color::convertFromASCII(c)); }
    virtual ~Shape3D() = default;
    virtual float getVolume() const = 0;
};

class Shape2D : public Object
{
public:
    Shape2D(const std::string c) { this->color = (Color::convertFromASCII(c)); }
    virtual ~Shape2D() = default;
    virtual float getArea() = 0;
    virtual float getPerimeter() = 0;
};

class Square : public Shape2D
{
protected:
    float width;
    float height;

public:
    Square(float size, const std::string c) : width(size), height(size), Shape2D(c)
    {
        this->mesh.vertices.reserve(6);
        this->mesh.indices.reserve(6);
        float w = this->getWidth();
        float h = this->getHeight();
        if (w <= 0 || h <= 0 || (w != h))
        {
            std::cerr << "Error: Width and Height must be positive values and equal." << std::endl;
            return;
        }

        this->mesh.vertices =
            {
                {glm::vec3(-w, -h, 0.0f), color, glm::vec2(0, 0), glm::vec3(0.0f, 1.0f, 0.0f)},
                {glm::vec3(w, -h, 0.0f), color, glm::vec2(1, 0), glm::vec3(0.0f, 1.0f, 0.0f)},
                {glm::vec3(w, h, 0.0f), color, glm::vec2(1, 1), glm::vec3(0.0f, 1.0f, 0.0f)},
                {glm::vec3(-w, -h, 0.0f), color, glm::vec2(0, 0), glm::vec3(0.0f, 1.0f, 0.0f)},
                {glm::vec3(w, h, 0.0f), color, glm::vec2(1, 1), glm::vec3(0.0f, 1.0f, 0.0f)},
                {glm::vec3(-w, h, 0.0f), color, glm::vec2(0, 1), glm::vec3(0.0f, 1.0f, 0.0f)}};
        this->mesh.indices =
            {
                0, 1, 2,
                3, 4, 5};
        this->mesh.setupMesh();
    }
    ~Square() = default;
    float getWidth();
    float getHeight();
    float getArea();
    float getPerimeter();

    void setVertices(int vert_index, glm::vec3 new_position)
    {
        if (vert_index < 0 || vert_index >= this->mesh.vertices.size())
        {
            std::cerr << "Vertex index out of bounds!" << std::endl;
            return;
        }
        this->mesh.vertices[vert_index].position = new_position;
        // this->mesh.setupMesh(); // Update the mesh after modifying vertices
    }
};

class Circle : public Shape2D
{
protected:
    float radius;
    int faces;

public:
    Circle(float r, int f, const std::string c) : radius(r), faces(f), Shape2D(c)
    {
        this->mesh.vertices.reserve(this->faces + 1);

        // Center point vertex
        this->mesh.vertices.emplace_back(glm::vec3(0.0f), color, glm::vec2(0.5f, 0.5f), glm::vec3(0.0f, 0.0f, 1.0f));

        for (int start = 0; start < this->faces; start++)
        {
            float theta = 2.0f * glm::pi<float>() * start / this->faces;
            float x = this->radius * cosf(theta);
            float y = this->radius * sinf(theta);

            this->mesh.vertices.emplace_back(glm::vec3(x, y, 0.0f), color, glm::vec2(0.5f + 0.5f * cosf(theta), 0.5f + 0.5f * sinf(theta)), glm::vec3(0.0f, 0.0f, 1.0f)); // Normal pointing out of the screen
        }

        // Generate indices for the fan layout
        this->mesh.indices.reserve(this->faces * 3);
        for (int i = 1; i <= this->faces; i++)
        {
            this->mesh.indices.push_back(0);
            this->mesh.indices.push_back(i);
            this->mesh.indices.push_back((i % this->faces) + 1);
        }
        this->mesh.setupMesh();
    }
    ~Circle() = default;
    float getArea();
    float getPerimeter();
    float getRadius();
    inline void Set_Radius(float radius) { this->radius = radius; }
};

class Triangle : public Shape2D
{
protected:
    glm::vec3 v0;
    glm::vec3 v1;
    glm::vec3 v2;

public:
    Triangle(glm::vec3 v0, glm::vec3 v1, glm::vec3 v2, const std::string c) : v0(v0), v1(v1), v2(v2), Shape2D(c)
    {
        this->mesh.vertices.reserve(3);
        this->mesh.indices.reserve(3);
        this->mesh.vertices = {
            {v0, color, {0, 0}, glm::vec3(0.0f, 0.0f, 1.0f)},
            {v1, color, {1, 0}, glm::vec3(0.0f, 0.0f, 1.0f)},
            {v2, color, {0, 1}, glm::vec3(0.0f, 0.0f, 1.0f)}};
        this->mesh.indices = {
            0, 1, 2};
        this->mesh.setupMesh();
    }
    ~Triangle() = default;
    float getArea();
    float getPerimeter();
};

class Cube : public Shape3D
{
protected:
    float width, height, depth;

public:
    Cube(float width, float height, float depth, const std::string c) : width(width), height(height), depth(depth), Shape3D(c)
    {
        setScale(glm::vec3(width, height, depth));
        this->mesh.vertices.reserve(24);
        this->mesh.indices.reserve(36);
        this->mesh.vertices = {
            // Back Face (Positions, Color, TexCoords, Normals)
            {glm::vec3(0.5f, -0.5f, -0.5f), color, glm::vec2(1.0f, 0.0f), glm::vec3(0.0f, 0.0f, -1.0f)},
            {glm::vec3(-0.5f, -0.5f, -0.5f), color, glm::vec2(0.0f, 0.0f), glm::vec3(0.0f, 0.0f, -1.0f)},
            {glm::vec3(0.5f, 0.5f, -0.5f), color, glm::vec2(1.0f, 1.0f), glm::vec3(0.0f, 0.0f, -1.0f)},
            {glm::vec3(0.5f, 0.5f, -0.5f), color, glm::vec2(1.0f, 1.0f), glm::vec3(0.0f, 0.0f, -1.0f)},
            {glm::vec3(-0.5f, 0.5f, -0.5f), color, glm::vec2(0.0f, 1.0f), glm::vec3(0.0f, 0.0f, -1.0f)},
            {glm::vec3(-0.5f, -0.5f, -0.5f), color, glm::vec2(0.0f, 0.0f), glm::vec3(0.0f, 0.0f, -1.0f)},

            // Front Face
            {glm::vec3(-0.5f, -0.5f, 0.5f), color, glm::vec2(0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 1.0f)},
            {glm::vec3(0.5f, -0.5f, 0.5f), color, glm::vec2(1.0f, 0.0f), glm::vec3(0.0f, 0.0f, 1.0f)},
            {glm::vec3(0.5f, 0.5f, 0.5f), color, glm::vec2(1.0f, 1.0f), glm::vec3(0.0f, 0.0f, 1.0f)},
            {glm::vec3(0.5f, 0.5f, 0.5f), color, glm::vec2(1.0f, 1.0f), glm::vec3(0.0f, 0.0f, 1.0f)},
            {glm::vec3(-0.5f, 0.5f, 0.5f), color, glm::vec2(0.0f, 1.0f), glm::vec3(0.0f, 0.0f, 1.0f)},
            {glm::vec3(-0.5f, -0.5f, 0.5f), color, glm::vec2(0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 1.0f)},

            // Left Face
            {glm::vec3(-0.5f, 0.5f, 0.5f), color, glm::vec2(1.0f, 0.0f), glm::vec3(-1.0f, 0.0f, 0.0f)},
            {glm::vec3(-0.5f, 0.5f, -0.5f), color, glm::vec2(1.0f, 1.0f), glm::vec3(-1.0f, 0.0f, 0.0f)},
            {glm::vec3(-0.5f, -0.5f, -0.5f), color, glm::vec2(0.0f, 1.0f), glm::vec3(-1.0f, 0.0f, 0.0f)},
            {glm::vec3(-0.5f, -0.5f, -0.5f), color, glm::vec2(0.0f, 1.0f), glm::vec3(-1.0f, 0.0f, 0.0f)},
            {glm::vec3(-0.5f, -0.5f, 0.5f), color, glm::vec2(0.0f, 0.0f), glm::vec3(-1.0f, 0.0f, 0.0f)},
            {glm::vec3(-0.5f, 0.5f, 0.5f), color, glm::vec2(1.0f, 0.0f), glm::vec3(-1.0f, 0.0f, 0.0f)},

            // Right Face
            {glm::vec3(0.5f, 0.5f, 0.5f), color, glm::vec2(1.0f, 0.0f), glm::vec3(1.0f, 0.0f, 0.0f)},
            {glm::vec3(0.5f, 0.5f, -0.5f), color, glm::vec2(1.0f, 1.0f), glm::vec3(1.0f, 0.0f, 0.0f)},
            {glm::vec3(0.5f, -0.5f, -0.5f), color, glm::vec2(0.0f, 1.0f), glm::vec3(1.0f, 0.0f, 0.0f)},
            {glm::vec3(0.5f, -0.5f, -0.5f), color, glm::vec2(0.0f, 1.0f), glm::vec3(1.0f, 0.0f, 0.0f)},
            {glm::vec3(0.5f, -0.5f, 0.5f), color, glm::vec2(0.0f, 0.0f), glm::vec3(1.0f, 0.0f, 0.0f)},
            {glm::vec3(0.5f, 0.5f, 0.5f), color, glm::vec2(1.0f, 0.0f), glm::vec3(1.0f, 0.0f, 0.0f)},

            // Bottom Face
            {glm::vec3(-0.5f, -0.5f, -0.5f), color, glm::vec2(0.0f, 0.0f), glm::vec3(0.0f, -1.0f, 0.0f)},
            {glm::vec3(-0.5f, -0.5f, 0.5f), color, glm::vec2(0.0f, 1.0f), glm::vec3(0.0f, -1.0f, 0.0f)},
            {glm::vec3(0.5f, -0.5f, -0.5f), color, glm::vec2(1.0f, 0.0f), glm::vec3(0.0f, -1.0f, 0.0f)},
            {glm::vec3(0.5f, -0.5f, -0.5f), color, glm::vec2(1.0f, 0.0f), glm::vec3(0.0f, -1.0f, 0.0f)},
            {glm::vec3(-0.5f, -0.5f, 0.5f), color, glm::vec2(0.0f, 1.0f), glm::vec3(0.0f, -1.0f, 0.0f)},
            {glm::vec3(0.5f, -0.5f, 0.5f), color, glm::vec2(1.0f, 1.0f), glm::vec3(0.0f, -1.0f, 0.0f)},

            // Top Face
            {glm::vec3(-0.5f, 0.5f, -0.5f), color, glm::vec2(0.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f)},
            {glm::vec3(-0.5f, 0.5f, 0.5f), color, glm::vec2(0.0f, 1.0f), glm::vec3(0.0f, 1.0f, 0.0f)},
            {glm::vec3(0.5f, 0.5f, -0.5f), color, glm::vec2(1.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f)},
            {glm::vec3(0.5f, 0.5f, -0.5f), color, glm::vec2(1.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f)},
            {glm::vec3(-0.5f, 0.5f, 0.5f), color, glm::vec2(0.0f, 1.0f), glm::vec3(0.0f, 1.0f, 0.0f)},
            {glm::vec3(0.5f, 0.5f, 0.5f), color, glm::vec2(1.0f, 1.0f), glm::vec3(0.0f, 1.0f, 0.0f)}

        };
        this->mesh.indices = {
            0, 1, 2, 3, 4, 5,       // Back Face
            6, 7, 8, 9, 10, 11,     // Front Face
            12, 13, 14, 15, 16, 17, // Left Face
            18, 19, 20, 21, 22, 23, // Right Face
            24, 25, 26, 27, 28, 29, // Bottom Face
            30, 31, 32, 33, 34, 35  // Top Face
        };
        this->mesh.setupMesh();
    }
    ~Cube() = default;
    float getVolume() const override;
};