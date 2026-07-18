cmake_minimum_required(VERSION 3.20)
project(PhysicsSimulation)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# -----------------------------
# Sources
# -----------------------------
set(SOURCES
    src/main.cpp
    src/Scene/Texture.cpp
    src/Scene/Mesh.cpp
    src/Scene/Object.cpp
    src/Renderer.cpp
    external/glad/src/glad.c
    external/Textures/
)

add_executable(PhysicsSimulation ${SOURCES})

target_include_directories(
    PhysicsSimulation PRIVATE
    include
)

find_package(glfw3 REQUIRED)

target_link_libraries(
    PhysicsSimulation PRIVATE
    glfw
    opengl32
    gdi32
    user32
)

