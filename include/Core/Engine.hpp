#pragma once
#include <iostream> 
#include <Core/Window.hpp>
#include <Core/Renderer.hpp>


/**
 * Engine - 
 * application lifecycle
 * game loop
 * update loop
 * render loop
 * timing
 * scene management
 */
class Engine { 
    private: 
    //std::vector<Object>; // May need to fix - dont want to store N objects, 
    Window &window; 
    Renderer &renderer; 
    public: 
    // initalisation 
    Engine(Window &window, Renderer& renderer); 
    ~Engine(); 

    // update and draw functions 
    void run(); 
    void update();
    void drawObjects();  
};  
