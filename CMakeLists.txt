cmake_minimum_required(VERSION 3.20)
project(PhysicsSimulationEngine LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

include(FetchContent)
FetchContent_Declare(
    glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG        3.4 # Latest stable version
)

set(TOOLS_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../GraphicsEngineSDK/Tools" CACHE PATH "Path to Tools directory")
cmake_path(SET TOOLS_DIR NORMALIZE "${TOOLS_DIR}")

message(STATUS "Tools directory: ${TOOLS_DIR}")
if(EXISTS "${TOOLS_DIR}/CMakeLists.txt")
    # Tell CMake to build Tools outside of its normal source tree
    add_subdirectory("${TOOLS_DIR}" "${CMAKE_BINARY_DIR}/Tools")
  
    add_library(
    LoggingSystem
    STATIC 
    ${TOOLS_DIR}/LoggingSystem/src/LoggingSystem.cpp
)

    target_include_directories(
    LoggingSystem
    PUBLIC
    ${TOOLS_DIR}/LoggingSystem/include
)
else()
    message(FATAL_ERROR "Could not find Tools CMakeLists.txt at: ${TOOLS_DIR}")
endif()

# Disable building GLFW tests and docs to speed up build time
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(glfw) # Exposes the target named 'glfw'

add_library(glad STATIC
    ${CMAKE_CURRENT_SOURCE_DIR}/external/glad/glad.c
)

target_include_directories(glad PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/external/glad
)


message(STATUS "ADDING SUBDIRECTORIES")
#ADD TOOLS 
add_subdirectory(Engine/UserInput)
add_subdirectory(Engine/Scene)
add_subdirectory(Engine/Core)

add_executable(GraphicsEngine
    Sandbox/main.cpp
)

message(STATUS "LINKING LIBRARIES")
target_link_libraries(
    GraphicsEngine
    PRIVATE
    Core
    LoggingSystem
)

