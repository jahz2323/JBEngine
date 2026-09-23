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
    //Renderer
    _3DRenderer renderer;
    
    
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
    Texture2D Diffuse_texture = Texture2D("texture_diffuse", "external\\Textures\\opengl_tutorial\\container2.png", 500, 500, 3); // can use enum here to specify texture type 
    Texture2D Specular_texture = Texture2D("texture_specular", "external\\Textures\\opengl_tutorial\\container2_specular.png", 500, 500, 3); // can use enum here to specify texture type
  
    // Shaders 
    std::shared_ptr<Shader> Object_shader = std::make_shared<Shader>("external/Shaders/vertex_shader.vs", "external/Shaders/fragment_shader.fs");
    std::shared_ptr<Shader> Light_shader = std::make_shared<Shader>("external/Shaders/vertex_shader.vs", "external/Shaders/light_shader.fs");
    std::shared_ptr<Shader> Wave_shader = std::make_shared<Shader>("external/Shaders/water.vs", "external/Shaders/water.fs");
    
    MaterialManager materialManager;
    renderer.setMaterialManager(&materialManager); //IMPORTANT: Set the material manager for the renderer
    materialManager.createMaterial("default_material", 
        Object_shader, 
        { std::make_shared<Texture2D>(texture0) }, 
        glm::vec3(0.2f, 0.2f, 0.2f), glm::vec3(0.5f, 0.5f, 0.5f), glm::vec3(1.0f, 1.0f, 1.0f),5.0f);

    materialManager.createMaterial("water_material", 
        Wave_shader, 
        { std::make_shared<Texture2D>(texture2) }, 
        glm::vec3(0.2f, 0.2f, 0.2f), glm::vec3(0.5f, 0.5f, 0.5f), glm::vec3(1.0f, 1.0f, 1.0f), 100.0f);
    
    materialManager.createMaterial("light_material", 
        Light_shader, 
        { std::make_shared<Texture2D>(texture1) }, 
        glm::vec3(0.2f, 0.2f, 0.2f), glm::vec3(0.5f, 0.5f, 0.5f), glm::vec3(1.0f, 1.0f, 1.0f), 100.0f);
    materialManager.createMaterial("Emerald",
        Object_shader, 
        { std::make_shared<Texture2D>(texture1), std::make_shared<Texture2D>(Diffuse_texture), std::make_shared<Texture2D>(Specular_texture) }, 
        glm::vec3(0.0215f, 0.1745f, 0.0215f), glm::vec3(0.07568f, 0.61424f, 0.07568f), glm::vec3(0.633f, 0.727811f, 0.633f), 76.8f
    );
    materialManager.createMaterial("Gold",
        Object_shader, 
        { std::make_shared<Texture2D>(texture1), std::make_shared<Texture2D>(Diffuse_texture), std::make_shared<Texture2D>(Specular_texture) }, 
        glm::vec3(0.24725f, 0.1995f, 0.0745f), glm::vec3(0.75164f, 0.60648f, 0.22648f), glm::vec3(0.628281f, 0.555802f, 0.366065f), 51.2f
    );

    MaterialID defaultMaterialID = materialManager.getMaterialID("default_material");
    MaterialID waterMaterialID = materialManager.getMaterialID("water_material");
    MaterialID lightMaterialID = materialManager.getMaterialID("light_material");
    MaterialID emeraldMaterialID = materialManager.getMaterialID("Emerald");
    MaterialID goldMaterialID = materialManager.getMaterialID("Gold");

    std::cout << "Material setup complete...." << std::endl;
    std::cout << "Creating Objects..." << std::endl;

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
        if (i % 2 == 0){cube->setMaterialID(emeraldMaterialID);} // Assign the emerald material to even-indexed cubes
        else {cube->setMaterialID(goldMaterialID);} // Assign the gold material to odd-indexed cubes
        cube->setPosition(cubePositions[i]); 
        renderer.addObject(std::move(cube));
    }
    
    // create Wave2D object
    unique_ptr<Wave2D> wave = std::make_unique<Wave2D>(50,50, 1.0f, BLUE);
    Wave2D* wavePtr = wave.get(); // Store the raw pointer to the wave object
    wave->setPosition(glm::vec3(-10.0f, -5.0f, 0.0f)); // Center the wave in the scene
    wave->setRotation(glm::vec3(-90.0f, 0.0f, 0.0f)); // Rotate the wave to lie flat on the X-Y plane
    wave->setMaterialID(waterMaterialID); // Assign the water material to the wave
    
    // set a target circle for the point light to follow
    unique_ptr<Circle> targetCircle = std::make_unique<Circle>(1.0f, 20, BLUE);
    Circle* targetCirclePtr = targetCircle.get(); // Store the raw pointer to the target circle
    targetCircle->setMaterialID(defaultMaterialID); // Assign the default material to the target circle
    targetCircle->setPosition(glm::vec3(0.0f, 10.0f, 0.0f));
    
    //create a static point light in the scene
    unique_ptr<PointLight> CubeLight = std::make_unique<PointLight>(
        glm::vec3(0.0f, 0.0f, 2.0f), // Position of the light
        glm::vec3(0.0f, 0.0f, 0.0f), // Target position of the light
        glm::vec3(1.0f, 1.0f, 1.0f), // Color of the light
        glm::vec3(0.5f, 0.5f, 0.5f), // Ambient component
        glm::vec3(0.5f, 0.5f, 0.5f), // Diffuse component
        glm::vec3(1.0f, 1.0f, 1.0f), // Specular component
        1.0f
    );
    unique_ptr<Cube> CubeLightObject = std::make_unique<Cube>(0.1f,0.1f,0.1f, RED);
    CubeLightObject->setMaterialID(lightMaterialID); // Assign the light material to the static light source
    Cube* CubeLightObjectPtr = CubeLightObject.get(); // Store the raw pointer to the cube light object
    PointLight* CubeLightPtr = CubeLight.get(); // Store the raw pointer to the point light

    renderer.addObject(std::move(wave));
    renderer.addObject(std::move(targetCircle));
    renderer.addLight(std::move(CubeLight));
    renderer.addObject(std::move(CubeLightObject));


    std::cout << "Object creation complete..." << std::endl;
    std::cout << "Starting main loop..." << std::endl;

    glViewport(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);  
    bool isWireframe = false;
    while(!glfwWindowShouldClose(window))
    {   
        glfwPollEvents(); 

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
        if (keyboard.justPressed(GLFW_KEY_M)) {
            isWireframe = !isWireframe;
            glPolygonMode(GL_FRONT_AND_BACK, isWireframe ? GL_LINE : GL_FILL);
        }
        //Proces camera & matrix updates 
        camera.processInput(keyboard, mouse, deltatime); 
        renderer.transforms.viewMatrix = camera.getViewMatrix();
        
        //move cube light in a circular path around the origin
        float radius = 5.0f; // Radius of the circular path
        float lightX = radius * cos(currentframe); // Calculate the X position based on the current time
        float lightY = radius * sin(currentframe); // Calculate the Y position based on the current time
        CubeLightObjectPtr->setPosition(glm::vec3(lightX, 0.0f, lightY)); // Update the position of the cube light
        CubeLightPtr->setPosition(glm::vec3(lightX, 0.0f, lightY)); // Update the position of the user camera light
        CubeLightPtr->setTargetPosition(glm::vec3(0.0f,-5.0f,-2.0f)); // Update the target position of the user camera light

        //Render
        glEnable(GL_DEPTH_TEST); 
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); 
        renderer.Render(); 

        glfwSwapBuffers(window);
        keyboard.update();
        mouse.update();
    }

    glfwTerminate();
    return 0;
}