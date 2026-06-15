#version 330 core

in vec4 vColor; 
in vec2 vTexcoord; 

uniform sampler2D uTexture; 

out vec4 FragColor;

void main()
{
    //FragColor = texture(uTexture, vTexcoord) * vColor; 
    FragColor = vColor; 
    //FragColor = vec4(1.0f, 0.0f,0.0f, 1.0f); 
}