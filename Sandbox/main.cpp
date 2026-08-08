//stl 
#include <iostream>
#include <filesystem>


//externals
#include <glad/glad.h>
#include <GLFW/glfw3.h>

//custom headers 
#include "Keyboard.hpp"
#include "Mouse.hpp"
#include "Camera.hpp"

#include "Object.hpp"
#include "Shader.hpp"
#include "Renderer.hpp"
#include "Light.hpp"

using namespace std; 

//COLORS 
#define RED "#F54927"
#define BLUE "#171DFF"
#define GREEN "#17FF2A"
#define WHITE "#FFFFFF"
#define SILVER "#C0C0C0"

//WINDOW DIMENSIONS
extern const int WINDOW_WIDTH = 800;
extern const int WINDOW_HEIGHT = 600; 

#include "DynamicBodies.hpp"

//Include LoggingSystem from outside of the project directory
#include "LoggingSystem.hpp"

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
    Texture2D texture2 = Texture2D("Ice_Texture", "external\\Textures\\MATERIALSTexturePack\\PNGTextures\\4.png", 400, 400, 3);
    texture0.setWrapping(GL_CLAMP_TO_EDGE); 
    texture2.setWrapping(GL_REPEAT);

    _3DRenderer renderer;

    // Shaders 
    std::shared_ptr<Shader> Object_shader = std::make_shared<Shader>("external/Shaders/vertex_shader.vs", "external/Shaders/fragment_shader.fs");
    std::shared_ptr<Shader> Light_shader = std::make_shared<Shader>("external/Shaders/vertex_shader.vs", "external/Shaders/light_shader.fs");
    std::shared_ptr<Shader> Wave_shader = std::make_shared<Shader>("external/Shaders/water.vs", "external/Shaders/water.fs");
    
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
        
        // set Shader 
        cube->setShader(Object_shader);
        renderer.addObject(std::move(cube));
    }
    
    // create Wave2D object
    unique_ptr<Wave2D> wave = std::make_unique<Wave2D>(50,50, 1.0f, BLUE);
    wave->setPosition(glm::vec3(-25.0f, -25.0f, 0.0f)); // Center the wave in the scene
    wave->setRotation(glm::vec3(-90.0f, 0.0f, 0.0f)); // Rotate the wave to lie flat on the X-Y plane
    wave->setShader(Wave_shader);
    wave->addTexture(std::make_unique<Texture2D>(texture2));
    renderer.addObject(std::move(wave));

    // set a target circle for the point light to follow
    unique_ptr<Circle> targetCircle = std::make_unique<Circle>(1.0f, 5, BLUE);
    Circle* targetCirclePtr = targetCircle.get(); // Store the raw pointer to the target circle
    targetCircle->setPosition(glm::vec3(0.0f, 0.0f, 0.0f));
    targetCircle->setShader(Object_shader);
    targetCircle->addTexture(std::make_unique<Texture2D>(texture0));
  
    renderer.addObject(std::move(targetCircle));

    
    //Light Source - using a cube to represent the light source
    unique_ptr<PointLight> pointLight = std::make_unique<PointLight>(glm::vec3(1.2f, 1.0f, 2.0f), glm::vec3(1.0f, 1.0f, 1.0f), 1.0f);
    unique_ptr<Cube> lightSource = std::make_unique<Cube>(1.0f,1.0f,1.0f, SILVER);
    lightSource->setPosition(glm::vec3(1.2f, 1.0f, 2.0f));
    lightSource->setShader(Light_shader);
    Cube* lightSourcePtr = lightSource.get(); // Store the raw pointer to the light source
    PointLight* pointLightPtr = pointLight.get(); // Store the raw pointer to the point light
    renderer.addObject(std::move(lightSource));
    renderer.addLight(std::move(pointLight));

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

        //update wave 
        wave->update(currentframe); // Update the wave with the current time

        // Update the position of the light source in a circular path
        glm::vec3 lightPos = lightSourcePtr->getPosition(); // Get the position of the light source
        lightSourcePtr->setPosition(glm::vec3(40.0f * sin(currentframe), 70.0f * cos(currentframe), 0.0f)); // Update the position of the light source
        pointLightPtr->setPosition(lightSourcePtr->getPosition()); // Update the position of the point light to match the light source
        pointLightPtr->setTargetPosition(targetCirclePtr->getPosition()); // Update the target position of the point light
        
        //processInput(window);
        if (keyboard.justPressed(GLFW_KEY_ESCAPE)){
            std::cout << "Esc key pressed.. " << std::endl;
            glfwSetWindowShouldClose(window,true); 
        }
        
        camera.processInput(keyboard, mouse, deltatime); 
       
        glEnable(GL_DEPTH_TEST); 
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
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