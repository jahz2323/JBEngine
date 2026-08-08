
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

    // Draw each object in the scene
    for (const auto &obj : this->objects){ 
        Shader *shader = obj->getShader();
        if (!shader) {
            std::cerr << "Error: Object does not have a shader assigned." << std::endl;
            continue; // Skip this object
        }
        glm::vec3 camera_position = glm::vec3(glm::inverse(this->transforms.viewMatrix)[3]); // Extract camera position from view matrix
        shader->setUniformvec3(shader->ID, "camera_position", camera_position); // Set camera position uniform

        if (shader != currently_bound_shader) {

            shader->use();

            //Set shader uniforms
            shader->setUniform1i(shader->ID, "texture0", 0); 
            shader->setUniform1f(shader->ID, "uColorScalar",(red_value)); 
            shader->setUniformMat4(shader->ID, "viewMatrix", this->transforms.viewMatrix);
            shader->setUniformMat4(shader->ID, "projectionMatrix", this->transforms.projectionMatrix);
            shader->setUniform1f(shader->ID, "time", timevalue); // Set the time uniform for the shader
            for (const auto &light : this->lights) {
                shader->setUniformvec3(shader->ID, "light_color", light->getColor());
                shader->setUniformvec3(shader->ID, "light_position", light->getPosition());
            }

            currently_bound_shader = shader; // Update the currently bound shader
        }

        // Calculate the normal matrix for the current object
        glm::mat4 modelMatrix = obj->getModelMatrix();
        glm::mat3 normalMatrix = glm::transpose(glm::inverse(glm::mat3(modelMatrix)));
        shader->setUniformMat3(shader->ID, "normalMatrix", normalMatrix);
        
        shader->setUniformvec3(shader->ID, "object_color", glm::vec3(obj->getColor().r, obj->getColor().g, obj->getColor().b));

        // Set the model matrix uniform for the current object
        shader->setUniformMat4(shader->ID, "modelMatrix", obj->getModelMatrix());

        // Call Draw for Mesh
        Mesh& mesh = obj->getMesh();

        mesh.Draw(*shader);
    }
}


