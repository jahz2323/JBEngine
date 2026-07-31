add_library(Scene STATIC
    src/Mesh.cpp
    src/Object.cpp
    src/Texture.cpp
)

target_include_directories(Scene PUBLIC include)


target_link_libraries(Scene PUBLIC
    UserInput
)