#include <Core/OpenGLContext.hpp>
#include "Core/Window.hpp"

Window::Window(int width, int height, const char *title, GLFWmonitor *monitor,  GLFWwindow *share){
    GLFW_Init(); //initalise GLFW along with options to configure 
    
    GLFWwindow *window = glfwCreateWindow(width, height, title, monitor, share);
    if (window == NULL){ 
        std::cout << "Falied to create GLFW Window" << std::endl;
        glfwTerminate();   
    } 
    glfwMakeContextCurrent(window); 
    
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Failed to initialize GLAD" << std::endl;
        std::exit(-1);
    }

    //create viewport 
    glViewport(0,0, width, height); 
    this->window = window; 
}

Window::~Window(){
    std::cout << "Window destructor called " << std::endl; 
    glfwDestroyWindow(this->window);
    glfwTerminate();
}

void Window::GLFW_Init(){
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3); 
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3); 
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE); 
    return; 
}

void Window::GLFW_AdjustWindow(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}



void Window::changeWindowColor(float R, float G, float B, float A){
    glClearColor(R,G,B,A);
    glClear(GL_COLOR_BUFFER_BIT);
}

bool Window::isClosed()
{
    return glfwWindowShouldClose(this->window);
}

void Window::SwapBuffers(){ glfwSwapBuffers(this->window); }
void Window::PollEvents(){ glfwPollEvents();}