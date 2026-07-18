#version 330 core

in vec4 vColor; 
in vec2 vTexcoord; 
in float vColorScalar; 


uniform sampler2D texture0; 
uniform sampler2D texture1; 


out vec4 FragColor;

void main()
{
    FragColor = mix(texture(texture1, vTexcoord), texture(texture0, vTexcoord), 0.4) * vColor; 
    //FragColor = vColor* vColorScalar; 
  
    //FragColor = vec4(1.0f, 0.0f,0.0f, 1.0f); 
}