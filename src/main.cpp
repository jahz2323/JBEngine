//stl 
#include <iostream>
#include <filesystem>


//externals
#include <glad/glad.h>
#include <GLFW/glfw3.h>

//custom headers 
#include <Core/Input/keyboard.hpp>
#include <Core/Input/mouse.hpp>
#include <Core/Scene/Camera.hpp>

#include <Core/Scene/Object.hpp>
#include <Core/Shader.hpp>
#include <Core/Renderer.hpp>

using namespace std; 

//COLORS 
#define RED "#F54927"
#define BLUE "#171DFF"
#define GREEN "#17FF2A"
#define WHITE "#FFFFFF"

//WINDOW DIMENSIONS
extern const int WINDOW_WIDTH = 800;
extern const int WINDOW_HEIGHT = 600; 

void PrintWorkingDirectory()
{
    std::cout << "WORKING DIR: "
              << std::filesystem::current_path() << std::endl;
    std::cout << "EXE PATH: "
          << std::filesystem::current_path() << "\n";
    std::cout << "VS EXISTS: "
          << std::filesystem::exists("Shaders/vertex_shader.vs") << "\n";
}

struct InputContext
{
    our::Keyboard* keyboard;
    our::Mouse* mouse;
};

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

void custom_key_callback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
    InputContext* context = static_cast<InputContext*>(glfwGetWindowUserPointer(window));
    if (context && context->keyboard)
    {
        glfwSetWindowUserPointer(window, context->keyboard);
        context->keyboard->keyEvent(key, scancode, action, mods);
        glfwSetWindowUserPointer(window, context);
    }
}
void custom_mouse_callback(GLFWwindow* window, double xpos, double ypos)
{
    InputContext* context = static_cast<InputContext*>(glfwGetWindowUserPointer(window));
    if (context && context->mouse)
    {
        glfwSetWindowUserPointer(window, context->mouse);
        context->mouse->CursorMoveEvent(xpos, ypos);
        glfwSetWindowUserPointer(window, context);
    }
}
void custom_scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
{
    InputContext* context = static_cast<InputContext*>(glfwGetWindowUserPointer(window));
    if (context && context->mouse)
    {
        glfwSetWindowUserPointer(window, context->mouse);
        context->mouse->ScrollEvent(xoffset, yoffset);
        glfwSetWindowUserPointer(window, context);
    }
}

int main()
{
     
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    
    GLFWwindow* window = glfwCreateWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "LearnOpenGL", NULL, NULL);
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

    // create Keyboard 
    our::Keyboard keyboard; 
    keyboard.enable(window); 
    glfwSetKeyCallback(window, custom_key_callback);

    //create Mouse 
    our::Mouse mouse; 
    mouse.enable(window); 
    glfwSetCursorPosCallback(window, custom_mouse_callback); 
    glfwSetScrollCallback(window, custom_scroll_callback);
    bool firstMouse = true;
    int LastX = WINDOW_WIDTH /2, LastY =WINDOW_HEIGHT /2; 

    InputContext inputContext{&keyboard, &mouse};
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    glfwSetWindowUserPointer(window, &inputContext);


    // Camera 
    Camera camera(glm::vec3(0.0f,0.0f,3.0f)); 
    float lastframe =0.0f; 
    
    //Create texture 
    //path to texture: external\Textures\MATERIALSTexturePack\PNGTextures\1.png
    Texture2D texture0 = Texture2D("default_texture", "external\\Textures\\MATERIALSTexturePack\\PNGTextures\\1.png", 400, 400, 3); 
    Texture2D texture1 = Texture2D("happy_face", "external\\Textures\\funny\\awesomeface.png", 400, 400, 3); 
    texture0.setWrapping(GL_CLAMP_TO_EDGE); 

    _3DRenderer renderer;

    glm::vec3 cubePositions[] = {
        glm::vec3( 0.0f,  0.0f,  0.0f), 
        glm::vec3( 2.0f,  5.0f, -15.0f), 
        glm::vec3(-1.5f, -2.2f, -2.5f),  
        glm::vec3(-3.8f, -2.0f, -12.3f),  
        glm::vec3( 2.4f, -0.4f, -3.5f),  
        glm::vec3(-1.7f,  3.0f, -7.5f),  
        glm::vec3( 1.3f, -2.0f, -2.5f),  
        glm::vec3( 1.5f,  2.0f, -2.5f), 
        glm::vec3( 1.5f,  0.2f, -1.5f), 
        glm::vec3(-1.3f,  1.0f, -1.5f)  
    };

    for(int i=0; i < std::size(cubePositions); ++i){
        unique_ptr<Cube> cube = std::make_unique<Cube>(1.0f,1.0f,1.0f, GREEN);
        if (i % 3==0){cube->setColor(BLUE);}
        cube->setPosition(cubePositions[i]); 
        cube->addTexture(std::make_unique<Texture2D>(texture1));
        renderer.addObject(std::move(cube));
    }
    
    // 2D Flat Plane 
    unique_ptr<Square> square = std::make_unique<Square>(50.0f, WHITE);
    square->setPosition(glm::vec3(0.0f, -10.0f, 0.0f)); 
    square->setRotation(glm::vec3(-90.0f, 0.0f, 0.0f));
    square->addTexture(std::make_unique<Texture2D>(texture0));
    renderer.addObject(std::move(square));
    

    renderer.setShader("Shaders/3D_Cube_Shader.vs", "Shaders/fragment_shader.fs");
    renderer.useShader();
    

    glViewport(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);  
    
    while(!glfwWindowShouldClose(window))
    {   
        if(firstMouse)
        {
            LastX = mouse.getMousePosition().x;
            LastY = mouse.getMousePosition().y;
            mouse.CursorMoveEvent(LastX, LastY);
            firstMouse = false;
        }
        float currentframe = static_cast<float>(glfwGetTime()); 
        float deltatime = currentframe - lastframe; 
        lastframe = currentframe; 

        //processInput(window);
        if (keyboard.justPressed(GLFW_KEY_ESCAPE)){
            std::cout << "Esc key pressed.. " << std::endl;
            glfwSetWindowShouldClose(window,true); 
        }
        
        camera.processInput(keyboard, mouse, deltatime); 
       
        glEnable(GL_DEPTH_TEST); 
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); 

        renderer.transforms.viewMatrix = camera.getViewMatrix();
        renderer.Render(); 

        glfwSwapBuffers(window);

        keyboard.update();
        mouse.update();
        glfwPollEvents(); 
    }

    glfwTerminate();
    return 0;
}