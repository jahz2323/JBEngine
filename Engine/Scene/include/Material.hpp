#pragma once
#include <glad/glad.h>
#include <glm/glm/glm.hpp>

// stl
#include <vector>
#include <memory>

// user includes
#include "Shader.hpp"
#include "Texture.hpp"

using namespace glm;

struct Material
{
    std::shared_ptr<Shader> shader;
    std::vector<std::shared_ptr<Texture>> textures;
    vec3 ambientColor;
    vec3 diffuseColor;
    vec3 specularColor;
    float shininess;

    Material(std::shared_ptr<Shader> shader, std::vector<std::shared_ptr<Texture>> textures, vec3 ambientColor, vec3 diffuseColor, vec3 specularColor, float shininess): shader(shader), textures(textures), ambientColor(ambientColor), diffuseColor(diffuseColor), specularColor(specularColor), shininess(shininess){}

    // Function to set up textures in the shader
    void bind() const
    {
        if (!shader || shader == nullptr)
        {
            std::cerr << "Error: Material does not have a shader assigned." << std::endl;
            return; // Exit the function if no shader is assigned
        }
        Shader &shader = *this->shader; // Dereference the shared_ptr to get the Shader object

        // setup Material uniforms
        shader.setUniform1f(shader.ID, "material.shininess", this->shininess);
        shader.setUniformvec3(shader.ID, "material.ambientColor", this->ambientColor);
        shader.setUniformvec3(shader.ID, "material.diffuseColor", this->diffuseColor);
        shader.setUniformvec3(shader.ID, "material.specularColor", this->specularColor);

        for (unsigned int i = 0; i < textures.size(); i++)
        {
            if (!textures[i] || textures[i] == nullptr){
                std::cerr << "Warning: Material has a null texture at index " << i << "." << std::endl;
                continue; // Skip this texture
            }

            glActiveTexture(GL_TEXTURE0 + i); // activate proper texture unit before binding
            // retrieve texture number (the N in diffuse_textureN)
            std::string number;
            std::string name = textures[i]->name;
            if (name == "texture_diffuse")
            {
                glUniform1i(glGetUniformLocation(shader.ID, "material.diffuse"), i);
                //continue; // Skip the rest of the loop for diffuse textures
            }
            if (name == "texture_specular")
            {
                glUniform1i(glGetUniformLocation(shader.ID, "material.specular"), i);
                // continue; // Skip the rest of the loop for specular textures
            }

            shader.setInt((name + number).c_str(), i);
            glUniform1i(glGetUniformLocation(shader.ID, (name + number).c_str()), i);
            glBindTexture(GL_TEXTURE_2D, textures[i]->getTextureObject());
        }
    }

    void addTexture(const std::shared_ptr<Texture> &texture) { this->textures.push_back(texture); }
    Shader *getShader() const { return shader.get(); }
    std::vector<std::shared_ptr<Texture>> getTextures() const { return textures; }
};

using MaterialID = uint32_t;
constexpr MaterialID DEFAULT_MATERIAL_ID = 0;

// Factory class for generating different types of materials
class MaterialManager
{
private:
    std::vector<Material> materials;
    std::unordered_map<std::string, MaterialID> nameToID; // Map to store materials by name
public:
    MaterialManager()
    {
        materials.push_back(Material(nullptr, {}, vec3(0.0f, 0.0f, 0.0f), vec3(0.0f, 0.0f, 0.0f), vec3(0.0f, 0.0f, 0.0f), 0.0f)); // Default material
        nameToID["default"] = DEFAULT_MATERIAL_ID;                                            // Map "default" to the default material
    }

    void createMaterial(const std::string &name, std::shared_ptr<Shader> shader, std::vector<std::shared_ptr<Texture>> textures, vec3 ambientColor, vec3 diffuseColor, vec3 specularColor, float shininess)
    {
        materials.push_back(Material(shader, textures, ambientColor, diffuseColor, specularColor, shininess));
        nameToID[name] = materials.size() - 1;
    }

    const Material &getMaterial(MaterialID id)
    {
        if (id < materials.size())
        {
            return materials[id];
        }
        else
        {
            std::cerr << "Error: Material ID " << id << " is out of range." << std::endl;
            // Return a default material or throw an exception
            return Material(nullptr, {}, vec3(0.0f, 0.0f, 0.0f), vec3(0.0f, 0.0f, 0.0f), vec3(0.0f, 0.0f, 0.0f), 0.0f);
        }
    }

    const Material &getMaterial(const std::string &name)
    {
        if (nameToID.count(name) > 0)
        {
            return materials[nameToID[name]];
        }
        else
        {
            std::cerr << "Error: Material with name '" << name << "' not found." << std::endl;
            // Return a default material or throw an exception
            return Material(nullptr, {}, vec3(0.0f, 0.0f, 0.0f), vec3(0.0f, 0.0f, 0.0f), vec3(0.0f, 0.0f, 0.0f), 0.0f);
        }
    }

    MaterialID getMaterialID(const std::string &name)
    {
        if (nameToID.count(name) > 0)
        {
            return nameToID[name];
        }
        else
        {
            std::cerr << "Error: Material with name '" << name << "' not found." << std::endl;
            return DEFAULT_MATERIAL_ID; // Return default material ID
        }
    }
};

// TODO: PBR Materials
