
#include <Core/Renderer.hpp>
#include <Core/OpenGLContext.hpp>

extern const int WINDOW_WIDTH;
extern const int WINDOW_HEIGHT;

/**
 * Renderer
 */
Renderer::Renderer(){}
Renderer::~Renderer(){}
void Renderer::setUniform1i(GLuint shaderID, const char * label, int value)
{
    glUniform1i(glGetUniformLocation(shaderID, label), value);
}
void Renderer::setUniform1f(GLuint shaderID, const char * label, float value)
{
    glUniform1f(glGetUniformLocation(shaderID, label), value);
}
void Renderer::setUniformMat4(GLuint shaderID, const char * label, const glm::mat4 &value)
{
    glUniformMatrix4fv(glGetUniformLocation(shaderID, label),1, GL_FALSE, (&value[0][0]));
}
void Renderer::useShader()
{
    this->shader->use();
}

/**
 * 2DRenderer
 * 
 */

void _2DRenderer::setShader(const char *vs, const char *fs)
{
    this->shader = std::make_unique<Shader>(vs,fs);
}

void _2DRenderer::Render(){}
/**
 * 3DRenderer
 */
void _3DRenderer::setShader(const char *vs, const char *fs)
{
    this->shader = std::make_unique<Shader>(vs,fs);
}

void _3DRenderer::Render()
{   
    // GLFWtime 
    float timevalue = glfwGetTime(); 
    float red_value = (sin(timevalue) / 2.0f) + 0.5f;
    float spinAngle = timevalue * 50.0f;

    this->transforms.projectionMatrix = glm::perspective(glm::radians(90.0f), static_cast<float>(WINDOW_WIDTH) / static_cast<float>(WINDOW_HEIGHT), 0.01f, 200.0f); 
    
    //Use shader and draw objects
    useShader(); 

    //Set shader uniforms
    setUniform1f(this->shader->ID, "uColorScalar",(red_value)); 
    setUniformMat4(this->shader->ID, "viewMatrix", this->transforms.viewMatrix);
    setUniformMat4(this->shader->ID, "projectionMatrix", this->transforms.projectionMatrix);
    setUniform1i(this->shader->ID, "texture0", 0); 
    //setUniform1i(this->shader->ID, "texture1", 1);
    

    // Draw each object in the scene
    for (const auto &obj : this->objects){ 

        // Set the model matrix uniform for the current object
        setUniformMat4(this->shader->ID, "modelMatrix", obj->getModelMatrix());

        // Call Draw for Mesh
        Mesh& mesh = obj->getMesh();
        // std::cout << "Vertices: " << mesh.vertices.size() << std::endl;
        // std::cout << "Indices: " << mesh.indices.size() << std::endl;
        mesh.Draw(*this->shader);
    }
}


