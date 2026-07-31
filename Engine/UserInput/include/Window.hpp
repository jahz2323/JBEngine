#pragma once 
#include <iostream> 
#include <glad/glad.h>
#include <GLFW/glfw3.h>

/**
 * Window 
 * 
 * GLFW Init 
 * OpenGL Context
 * Swap Buffers
 * Polling events
 * Resize callbacks 
 */
class Window { 
private: 
struct GLFWwindow* window;
struct GLFWmonitor* monitor;
unsigned int window_lifetime;
public:

Window(int width, int height, const char *title, GLFWmonitor *monitor,  GLFWwindow *share);
~Window(); 
Window(const Window&) = delete;
Window& operator=(const Window&) = delete;

void GLFW_Init(); //
void GLFW_AdjustWindow(GLFWwindow *window, int width, int height);

// window attribute functions 
void changeWindowColor(float R, float G, float B, float A); 
bool isClosed(); 
void PollEvents(); 
void SwapBuffers(); 
};
