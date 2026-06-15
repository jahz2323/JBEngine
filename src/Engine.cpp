#include <Core/Engine.hpp>

Engine::Engine(Window &window, Renderer &renderer) : window(window), renderer(renderer) {} 
Engine::~Engine() {
    std::cout << "Closing application ... " << std::endl;  
}

void Engine::run() {
    // std::cout << "Combining meshes from stored objects.. " << std::endl; 
    // renderer.CombineMeshes(); 
    std::cout << "Setting up buffers.. " << std::endl; 
    renderer.setupBuffer(); 

    // std::cout << "Attempting to setup shaders at path " <<  << "/Shaders/" << std::endl; 
    renderer.setupShaders("Shaders/vertex_shader.vs", "Shaders/fragment_shader.fs");

    while(!window.isClosed())
    {
        window.changeWindowColor(1,0,0,0.2);
        this->renderer.draw(); 
        window.SwapBuffers();
        window.PollEvents();
    }
    return; 

}
