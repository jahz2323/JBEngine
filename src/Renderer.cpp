
#include <Core/Renderer.hpp>
#include <Core/OpenGLContext.hpp>

Renderer::Renderer(){}

void Renderer::drawMesh(Mesh &mesh){
    glDrawElements(GL_TRIANGLES, mesh.indices.size(), GL_UNSIGNED_INT, 0); 
}


_2DRenderer::_2DRenderer() {
    this->VBO = 0;
    this->EBO = 1;
    this->VAO = 2; 
    glGenBuffers(1, &VBO); 
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &EBO); 

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_MIRRORED_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_MIRRORED_REPEAT);
}
_2DRenderer::~_2DRenderer(){}

void _2DRenderer::combineMeshes(){ 
    uint32_t offset = 0; 
    if (objects.size() <= 0) {
        std::cout << "No objects to render " << std::endl; 
        return;
    }

    // iterate through added objects and create meshes to draw 
    for (int i=0; i< objects.size(); i++){
        Mesh mesh = objects[i]->generateMesh(); 
        for (int vertice=0; vertice < mesh.vertices.size(); vertice++){
            Vertex v = mesh.vertices[vertice]; 

            // Provide GPU vertex indicies 
            v.VertexID = vertice; 

            // Combine mesh vertices 
            this->BatchVertices.emplace_back(v);
        }
        
        // order the original object meshes 
        for (int indice=0; indice < mesh.indices.size(); indice++){
            this->BatchIndices.emplace_back(mesh.indices[indice] + offset); 
        }
        offset += mesh.vertices.size();
    }
}


void _2DRenderer::setupBuffer(){
    glBindVertexArray(this->VAO); 
    glBindBuffer(GL_ARRAY_BUFFER, this->VBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, this->EBO); 
    GLsizei stride = sizeof(Vertex); 

    //Attribute 0 : Position
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, (void*)offsetof(Vertex, position)); 
    glEnableVertexAttribArray(0); 

    //Attribute 1: Color 
    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, stride, (void*)offsetof(Vertex, color)); 
    glEnableVertexAttribArray(1);

    //Attribute 2: Texture 
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, stride, (void*)offsetof(Vertex, texcoord));
    glEnableVertexAttribArray(2);
    
}



void _2DRenderer::setupShaders(const char *vs, const char *fs){
    this->shader = std::make_unique<Shader>(vs,fs);
}

void _2DRenderer::draw(){
    this->shader->use(); 
    this->shader->setMat4("viewMatrix", t.viewMatrix); 
    this->shader->setMat4("projectionMatrix", t.projectionMatrix); 
    
    for (auto& obj : this->objects) {
        this->shader->setMat4("modelMatrix", obj->getModelMatrix()); 
        
        // get and bind texture 
        obj->getTexture()->bind(); 

        //drawobject
        drawMesh(obj->getMesh());
    } 
}

