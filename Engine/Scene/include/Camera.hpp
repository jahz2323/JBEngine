#pragma once 

#include <glad/glad.h>
#include <glm/glm/vec3.hpp> // glm::vec3
#include <glm/glm/glm.hpp>
#include <glm/glm/gtc/matrix_transform.hpp>

#include "keyboard.hpp"
#include "mouse.hpp"
#include <iostream>




class Camera 
{
    private:
        float speed = 0.5f;
        float sensitivity = 0.1f;
        float yaw = -90.0f; 
        float pitch = 0.0f;
        float roll = 0.0f;
        float fov = 45.0f;   
        glm::vec3 m_position = glm::vec3(0.0f, 0.0f, 3.0f);
        glm::vec3 m_front = glm::vec3(0.0f, 0.0f, -1.0f);
        glm::vec3 m_up = glm::vec3(0.0f, 1.0f, 0.0f);
        glm::mat4 m_view;
        
    public: 
        //Constructor 
        Camera(const glm::vec3 &position = glm::vec3(0.0f, 0.0f, 3.0f),const glm::vec3 &target= glm::vec3(0.0f, 0.0f, -1.0f),const glm::vec3 &up = glm::vec3(0.0,1.0,0.0)) :
        m_position(position), m_front(target), m_up(up) {
            updateViewMatrix(); 
        }
        inline void setViewMatrix(glm::mat4 &view) {this->m_view= view;}
        inline void setTargetPosition(const glm::vec3 &target) {this->m_front = target;}
        inline void setPosition(const glm::vec3 &position) {this->m_position = position;}
        inline glm::mat4 getViewMatrix() const {return this->m_view;}
        inline glm::vec3 getTargetPosition() const {return this->m_front;}
        inline glm::vec3 getPosition() const {return this->m_position;}
        inline float getPitch() const {return this->pitch;}
        inline float getYaw() const {return this->yaw;}
        
        void updateViewMatrix()
        {
            //Position -> m_position

            //1. Calculate the forward vector (direction from camera position to target position)
            glm::vec3 forward_vec = m_front;

            //2. Calculate the right vector (perpendicular to forward and up vectors)
            glm::vec3 right_vec = glm::normalize(glm::cross(forward_vec, m_up));

            //3. Calculate the up vector 
            glm::vec3 up_vec = glm::cross(right_vec, forward_vec); 

            // We need to translate and rotate the world to the camera's position and orientation.
            //Create Translation and Rotation matrix 
            glm::mat4 translation_matrix = glm::mat4(
                1.0f, 0.0f, 0.0f, 0.0f,
                0.0f, 1.0f, 0.0f, 0.0f,
                0.0f, 0.0f, 1.0f, 0.0f,
                -m_position.x, -m_position.y, -m_position.z, 1.0f
            );

            glm::mat4 rotation_matrix = glm::mat4(
                right_vec.x, up_vec.x, -forward_vec.x, 0.0f,
                right_vec.y, up_vec.y, -forward_vec.y, 0.0f,
                right_vec.z, up_vec.z, -forward_vec.z, 0.0f,
                0.0f, 0.0f, 0.0f, 1.0f
            );
            this->m_view = rotation_matrix * translation_matrix;
        }

        void processMovement(const our::Keyboard &keyboard, float deltatime, float velocity = 0.0f)
        {
            if(velocity == 0.0f){velocity = speed * deltatime;}
            if(keyboard.isPressed(GLFW_KEY_LEFT_SHIFT)){speed = 3.0f;}
            if(keyboard.justReleased(GLFW_KEY_LEFT_SHIFT)){speed = 0.5f;}
            if(keyboard.isPressed(GLFW_KEY_W)){m_position += velocity*m_front;}
            if(keyboard.isPressed(GLFW_KEY_S)){m_position -= velocity*m_front;}
            if(keyboard.isPressed(GLFW_KEY_A)){m_position -= glm::normalize(glm::cross(m_front, m_up))*velocity;}
            if(keyboard.isPressed(GLFW_KEY_D)){m_position +=  glm::normalize(glm::cross(m_front, m_up))*velocity;}
    
            //this->m_position.y = 0.0f; // lock y-axis movement
            updateViewMatrix();
        }
        void processInput(const our::Keyboard &keyboard,const our::Mouse &mouse, float deltatime)
        {   
            //calculate cursor offset relative to the current frame 
            glm::vec2 mouse_delta = mouse.getMouseDelta();
            this->pitch -= mouse_delta[1] * this->sensitivity;
            this->yaw += mouse_delta[0] * this->sensitivity;
            if (pitch > 89.0f){this->pitch=89.0f;}
            if (pitch < -89.0f){this->pitch=-89.0f;}
            glm::vec3 direction;
            direction.x = cos(glm::radians(this->yaw)) * cos(glm::radians(this->pitch));
            direction.y = sin(glm::radians(this->pitch));
            direction.z = sin(glm::radians(this->yaw)) * cos(glm::radians(this->pitch));
            this->m_front=(glm::normalize(direction));

            float velocity = speed * deltatime; 
          
            processMovement(keyboard, deltatime, velocity);
            updateViewMatrix();
        }
        
};