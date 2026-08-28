#include "MemoryInterface.hpp"
#include <iostream>
#include <Object.hpp>
#include <filesystem>

struct DummyTexture {
    std::string name;
    std::string path;
    int width, height, channels;

    DummyTexture(std::string n, std::string p, int w, int h, int c)
        : name(n), path(p), width(w), height(h), channels(c) {}
};

int main() 
{
    std::cout << "Current working directory: " << std::filesystem::current_path() << std::endl;
    
    
    std::cout << "Creating Memoryinterface" << std::endl;
    //instantiate MemoryInterface
    MemoryInterface memoryInterface;

    std::cout << "Initalising Memoryinterface with BUMP_ALLOCATOR of size " << sizeof(DummyTexture) << std::endl;
    //create new BUMP_ALLOCATOR with 1 nodes for type DummyTexture 
    memoryInterface.initalise(1, sizeof(DummyTexture), AllocatorType::BUMP_ALLOCATOR);

    //request memory for 1 DummyTexture objects using the BUMP_ALLOCATOR
    DummyTexture* texture1 = memoryInterface.requestMemory<DummyTexture, AllocatorType::BUMP_ALLOCATOR>(
        "default_texture", 
        "external\\Textures\\MATERIALSTexturePack\\PNGTextures\\1.png", 
        400, 
        400, 
        3
    );
    std::cout << "Texture1 allocated at: " << texture1 << std::endl;

    // try to request memory for a second DummyTexture object using the BUMP_ALLOCATOR
    DummyTexture* texture2 = memoryInterface.requestMemory<DummyTexture, AllocatorType::BUMP_ALLOCATOR>(
        "happy_face", 
        "external\\Textures\\funny\\awesomeface.png", 
        400, 
        400, 
        3
    );
    
    if (texture2 == nullptr) {
        std::cout << "Failed to allocate memory for second DummyTexture object using BUMP_ALLOCATOR" << std::endl;
    }
    //release memory for the first DummyTexture object
    memoryInterface.releaseMemory<DummyTexture, AllocatorType::BUMP_ALLOCATOR>(texture1);


}

// void MeasureFrames()
// {
//     LoggingSystem::GetInstance();
// }
