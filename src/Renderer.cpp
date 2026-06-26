
#include <Core/Renderer.hpp>
#include <Core/OpenGLContext.hpp>


/**
 * Renderer
 */
Renderer::Renderer(){}
Renderer::~Renderer()
{ 
    if (m_VAO != 0) glDeleteVertexArrays(1, &m_VAO);
    if (m_VBO != 0) glDeleteBuffers(1, &m_VBO);
    if (m_EBO != 0) glDeleteBuffers(1, &m_EBO);    
}
void Renderer::drawMesh(Mesh &mesh){
    glBufferData(GL_ARRAY_BUFFER, mesh.vertices.size() * sizeof(Vertex), this->batchVertices.data(), GL_STATIC_DRAW);
}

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
_2DRenderer::_2DRenderer() {
    setup();
}
_2DRenderer::~_2DRenderer(){}

void _2DRenderer::combineMeshes()
{ 
    // this->batchVertices.clear();
    // this->batchIndices.clear();

    uint32_t offset = 0; 
    if (objects.size() <= 0) {
        std::cout << "No objects to render " << std::endl; 
        return;
    }

    //std::cout << "Total objects to combine" << batchVertices.size() << std::endl; 

    // iterate through added objects and create meshes to draw 
    for (int i=0; i< objects.size(); i++){
        Mesh mesh = objects[i]->generateMesh(); 
        for (int vertice=0; vertice < mesh.vertices.size(); vertice++){
            Vertex v = mesh.vertices[vertice]; 

            // Combine mesh vertices 
            this->batchVertices.emplace_back(v);
        }
        
        // order the original object meshes 
        for (int indice=0; indice < mesh.indices.size(); indice++){
            this->batchIndices.emplace_back(mesh.indices[indice] + offset); 
        }
        offset += mesh.vertices.size();
    }
}


void _2DRenderer::setup()
{
    glGenBuffers(1, &m_VBO); 
    glGenVertexArrays(1, &m_VAO); 
    glGenBuffers(1, &m_EBO);

    glBindVertexArray(m_VAO);

    glBindBuffer(GL_ARRAY_BUFFER, m_VBO); 
   
    // aPosition 
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, Vertex::position)); 
   
    // aColor 
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, Vertex::color)); 

    // aTexcoord
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, Vertex::texcoord)); 
    
    glBindVertexArray(0); 
}



void _2DRenderer::setShader(const char *vs, const char *fs)
{
    this->shader = std::make_unique<Shader>(vs,fs);
}

void _2DRenderer::draw()
{   
    combineMeshes(); 

    glBindBuffer(GL_ARRAY_BUFFER, m_VBO); 
    glBufferData(GL_ARRAY_BUFFER, batchVertices.size() * sizeof(Vertex), this->batchVertices.data(), GL_STATIC_DRAW);

    glBindVertexArray(m_VAO);
    glDrawArrays(GL_TRIANGLES,0,batchVertices.size());
    glBindVertexArray(0); 

    //clear batches 
    this->batchIndices.clear(); 
    this->batchVertices.clear(); 
}


/**
 * 3DRenderer
 */
_3DRenderer::_3DRenderer(){setup();}
_3DRenderer::~_3DRenderer(){}

void _3DRenderer::combineMeshes()
{ 
    //TODO: 
}

void _3DRenderer::setup()
{

    glGenBuffers(1, &m_VBO); 
    glGenVertexArrays(1, &m_VAO); 
    glGenBuffers(1, &m_EBO);

    glBindVertexArray(m_VAO);

    glBindBuffer(GL_ARRAY_BUFFER, m_VBO); 
   
    // aPosition 
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, Vertex::position)); 
   
    // aColor 
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, Vertex::color)); 

    // aTexcoord
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, Vertex::texcoord)); 
    
    glBindVertexArray(0); 
}



void _3DRenderer::setShader(const char *vs, const char *fs)
{
    this->shader = std::make_unique<Shader>(vs,fs);
}

void _3DRenderer::draw()
{   
    // GLFWtime 
    float timevalue = glfwGetTime(); 
    float red_value = (sin(timevalue) / 2.0f) + 0.5f;
    float spinAngle = timevalue * 50.0f;
    setUniform1f(this->shader->ID, "uColorScalar",(red_value)); 
    useShader(); 
    this->transforms.viewMatrix = glm::mat4(1.0f);
    this->transforms.viewMatrix = glm::translate(this->transforms.viewMatrix, glm::vec3(0.0f,0.0f, -3.0f));
    this->transforms.projectionMatrix = glm::perspective(glm::radians(45.0f), 800.0f/600.0f,0.1f, 100.0f); 
    setUniformMat4(this->shader->ID, "viewMatrix", this->transforms.viewMatrix);
    setUniformMat4(this->shader->ID, "projectionMatrix", this->transforms.projectionMatrix);

    setUniform1i(this->shader->ID, "texture0", 0); 
    setUniform1i(this->shader->ID, "texture1", 1); 
    for (const auto &obj : this->objects){ 
        if (obj->getTexture())
        {
            obj->getTexture()->bind(0);
        }
        obj->setRotation(glm::vec3{spinAngle,spinAngle,0.0f});
        setUniformMat4(this->shader->ID, "modelMatrix", obj->getModelMatrix());
        Mesh mesh = obj->generateMesh(); 
        
        glBindBuffer(GL_ARRAY_BUFFER, m_VBO); 
        glBufferData(GL_ARRAY_BUFFER, mesh.vertices.size() * sizeof(Vertex), mesh.vertices.data(), GL_STATIC_DRAW);

        glBindVertexArray(m_VAO);
        glDrawArrays(GL_TRIANGLES,0,mesh.vertices.size());
        glBindVertexArray(0); 
    }
}


