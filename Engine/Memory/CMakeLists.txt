set(TOOLS_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../GraphicsEngineSDK/Tools" CACHE PATH "Path to Tools directory")
cmake_path(SET TOOLS_DIR NORMALIZE "${TOOLS_DIR}")

message(STATUS "Tools directory: ${TOOLS_DIR}")
if(EXISTS "${TOOLS_DIR}")
    if (NOT TARGET LoggingSystem)
        add_library(LoggingSystem STATIC "${TOOLS_DIR}/LoggingSystem/src/LoggingSystem.cpp")

        target_include_directories(LoggingSystem PUBLIC "${TOOLS_DIR}/LoggingSystem/include")
    endif()
    
    if (NOT TARGET MemoryPool)
        add_library(MemoryPool INTERFACE)
        target_include_directories(MemoryPool INTERFACE "${TOOLS_DIR}/MemoryPool/include")
    endif()

else()
    message(FATAL_ERROR "Could not find Tools: ${TOOLS_DIR}")
endif()

add_library(Memory STATIC
    src/MemoryInterface.cpp
)

target_include_directories(Memory PUBLIC include)

#require the external tool libs 
target_link_libraries(Memory PUBLIC
    LoggingSystem
    MemoryPool
)