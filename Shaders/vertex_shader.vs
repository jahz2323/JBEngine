#version 330 core
layout (location = 0) in vec3 aPosition;
layout (location = 1) in vec4 aColor; 
layout (location = 2) in vec2 aTexcoord; 


uniform float uScalar; 
uniform float uColorScalar; 
//uniform mat4 modelMatrix;
//uniform mat4 viewMatrix;
//uniform mat4 projectionMatrix;

out vec4 vColor; 
out vec2 vTexcoord; 
out float vColorScalar; 


void main()
{
    //vec4 localposition = vec4(aPosition, 1.0); 
    vColor = aColor;
    vTexcoord = aTexcoord;
    vColorScalar = uColorScalar; 
    //glPosition = projectionMatrix * viewMatrix * modelMatrix * aPosition;
    gl_Position  = vec4(aPosition.x + uScalar, aPosition.y, aPosition.z, 1.0f); 
}