
#include "Renderer.hpp"


extern const int WINDOW_WIDTH;
extern const int WINDOW_HEIGHT;

/**
 * Renderer
 */
Renderer::Renderer(){}
Renderer::~Renderer(){}

/**
 * 2DRenderer
 * 
 */


void _2DRenderer::Render(){}
/**
 * 3DRenderer
 */


void _3DRenderer::Render()
{   
    // GLFWtime 
    float timevalue = glfwGetTime(); 
    float red_value = (sin(timevalue) / 2.0f) + 0.5f;
    float spinAngle = timevalue * 50.0f;

    this->transforms.projectionMatrix = glm::perspective(glm::radians(90.0f), static_cast<float>(WINDOW_WIDTH) / static_cast<float>(WINDOW_HEIGHT), 0.01f, 200.0f); 
    
    Shader* currently_bound_shader = nullptr; // Track the currently bound shader
    std::cout << "DEBUG PRINT" << std::endl;

    // Draw each object in the scene
    for (const auto &obj : this->objects){ 
        std::cout << "Attempting to access material for object with material ID: " << obj->getMaterialID() << std::endl;
        MaterialID matID = obj->getMaterialID();
        const Material& material = this->materialManager->getMaterial(matID);

        std::cout << "Retrieved material with shader ID: " << (material.getShader() ? material.getShader()->ID : 0) << std::endl;
        Shader* shader = material.getShader();
        
        if (!shader || shader == nullptr) {
            std::cerr << "Error: Object does not have a shader assigned." << std::endl;
            continue; // Skip this object
        }
        if (material.textures.empty()) {
            std::cerr << "Warning: Object's material has no textures assigned." << std::endl;
        }
        std::cout << "Rendering object with shader ID: " << shader->ID << std::endl;

        glm::vec3 camera_position = glm::vec3(glm::inverse(this->transforms.viewMatrix)[3]); // Extract camera position from view matrix
        shader->setUniformvec3(shader->ID, "camera_position", camera_position); // Set camera position uniform
        
        if (shader != currently_bound_shader) {

            shader->use();
            //bind the material (shader and textures)
        
            //Set shader uniforms
            shader->setUniformMat4(shader->ID, "viewMatrix", this->transforms.viewMatrix);
            shader->setUniformMat4(shader->ID, "projectionMatrix", this->transforms.projectionMatrix);
            shader->setUniform1f(shader->ID, "time", timevalue); // Set the time uniform for the shader
            
            for (const auto &light : this->lights) {
                shader->setUniformvec3(shader->ID, "light.position", light->getPosition());
                shader->setUniformvec3(shader->ID, "light.ambient", light->getAmbient());
                shader->setUniformvec3(shader->ID, "light.diffuse", light->getDiffuse());
                shader->setUniformvec3(shader->ID, "light.specular", light->getSpecular());
            }

            currently_bound_shader = shader; // Update the currently bound shader
        }
        material.bind(); // const function call

        // Calculate the normal matrix for the current object
        glm::mat4 modelMatrix = obj->getModelMatrix();
        glm::mat3 normalMatrix = glm::transpose(glm::inverse(glm::mat3(modelMatrix)));
        shader->setUniformMat3(shader->ID, "normalMatrix", normalMatrix);
        
        shader->setUniformvec3(shader->ID, "object_color", glm::vec3(obj->getColor().r, obj->getColor().g, obj->getColor().b));

        // Set the model matrix uniform for the current object
        shader->setUniformMat4(shader->ID, "modelMatrix", obj->getModelMatrix());

        // Call Draw for Mesh
        Mesh& mesh = obj->getMesh();

        mesh.Draw();
    }
}


