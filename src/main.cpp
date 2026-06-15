#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
// #include <Core/Engine.hpp>
// #include <Core/Window.hpp>


#include <Core/Scene/Object.hpp>
#include <filesystem>
#include <Core/Shader.hpp>

using namespace std; 

#define RED "#F54927"
#define BLUE "#171DFF"
#define GREEN "#17FF2A"

void PrintWorkingDirectory()
{
    std::cout << "WORKING DIR: "
              << std::filesystem::current_path() << std::endl;
    std::cout << "EXE PATH: "
          << std::filesystem::current_path() << "\n";
    std::cout << "VS EXISTS: "
          << std::filesystem::exists("Shaders/vertex_shader.vs") << "\n";
}


void processInput(GLFWwindow *window) 
{
    if(glfwGetKey(window, GLFW_KEY_ESCAPE)==GLFW_PRESS)
    {
        glfwSetWindowShouldClose(window,true); 
    }
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}  

int main()
{
    
    
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    
    GLFWwindow* window = glfwCreateWindow(800, 600, "LearnOpenGL", NULL, NULL);
    if (window == NULL)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);

    
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }    

    
    // float vertices[] = {
    //     -0.5f, -0.5f, 0.0f, 
    //     0.5f, -0.5f, 0.0f, 
    //     0.0f, 0.5f, 0.0f
    // }; 
    glm::vec3 v0(-0.5f, -0.5f, 0.0f); 
    glm::vec3 v1(0.5f, -0.5f, 0.0f);
    glm::vec3 v2(0.0f, 0.5f, 0.0f);
    Triangle t1(v0,v1,v2, BLUE);
    Mesh triangleMesh = t1.generateMesh();
    //convert Mesh to valid vertices 
    glm::vec4 c1 = t1.getColor(); 
    cout << "color components" << "r" << c1.r << "g" << c1.g << "b" << c1.b << "a" << c1.a << endl;

    GLuint VBO; 
    GLuint VAO;
    glGenBuffers(1, &VBO); 
    glGenVertexArrays(1, &VAO); 
    
    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO); 
    glBufferData(GL_ARRAY_BUFFER, sizeof(t1.generateMesh().vertices) * sizeof(Vertex), triangleMesh.vertices.data(), GL_STATIC_DRAW);

    // aPosition 
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, Vertex::position)); 
   
    // aColor 
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, Vertex::color)); 

    // aTexcoord
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, Vertex::texcoord)); 
    
    
    Shader shader("Shaders/vertex_shader.vs", "Shaders/fragment_shader.fs"); 
    
    
    PrintWorkingDirectory(); 
    glViewport(0, 0, 800, 600);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);  
    
    
    while(!glfwWindowShouldClose(window))
    {
        processInput(window);

        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        
        shader.use(); 
        glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLES,0,3);

        glfwSwapBuffers(window);
        glfwPollEvents();    
    }

    glfwTerminate();
    return 0;
}