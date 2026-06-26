//stl 
#include <iostream>
#include <filesystem>


//externals
#include <glad/glad.h>
#include <GLFW/glfw3.h>

//custom headers 
#include <Core/Scene/Object.hpp>
#include <Core/Shader.hpp>
#include <Core/Renderer.hpp>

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

    
    auto cube = std::make_unique<Cube>(5.0f,5.0f,5.0f, GREEN);
   
    //Create texture 
    //path to texture: external\Textures\MATERIALSTexturePack\PNGTextures\1.png
    Texture2D texture0 = Texture2D("external\\Textures\\MATERIALSTexturePack\\PNGTextures\\1.png", 400, 400, 3); 
    Texture2D texture1 = Texture2D("external\\Textures\\funny\\awesomeface.png", 400, 400, 3); 
    texture0.setWrapping(GL_CLAMP_TO_EDGE); 

    _3DRenderer renderer;
    renderer.addObject(std::move(cube));

    renderer.setShader("Shaders/3D_Cube_Shader.vs", "Shaders/fragment_shader.fs"); 
    renderer.useShader();

    glViewport(0, 0, 800, 600);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);  
    
    while(!glfwWindowShouldClose(window))
    {
        processInput(window);
        glEnable(GL_DEPTH_TEST); 

        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        renderer.draw(); 

        glfwSwapBuffers(window);
        glfwPollEvents();    
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    }

    glfwTerminate();
    return 0;
}