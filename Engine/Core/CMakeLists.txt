add_library(Core STATIC
    src/Engine.cpp
    src/Renderer.cpp
)

target_include_directories(Core PUBLIC include)

target_link_libraries(Core PUBLIC
    Scene
)