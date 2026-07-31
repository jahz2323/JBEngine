add_library(UserInput STATIC
    src/Window.cpp
)

target_include_directories(UserInput PUBLIC include)

# UserInput uses GLFW and GLAD. Making them PUBLIC passes them up the chain.
target_link_libraries(
    UserInput 
    PUBLIC
    glfw
    glad
)

