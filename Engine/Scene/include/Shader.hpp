

#ifndef SHADER_H
#define SHADER_H

#include <glad/glad.h>

#include <string>
#include <fstream>
#include <sstream>
#include <iostream>

#include <glm/glm/glm.hpp>
#include <glm/glm/gtc/matrix_transform.hpp>
#include <glm/glm/gtc/type_ptr.hpp>

/**
 * Shader class -
 * read in VS and FS path, initalise glshader program 
 * Constructor (string, string)
 * Use shader 
 */


class Shader
{
public:
    unsigned int ID;
    // constructor generates the shader on the fly
    // ------------------------------------------------------------------------
    Shader(const char* vertexPath, const char* fragmentPath)
    { 
        std::cout << "Opening VS: " << vertexPath << '\n';
        std::cout << "Opening FS: " << fragmentPath << '\n';
        
        // 1. retrieve the vertex/fragment source code from filePath
        std::string vertexCode;
        std::string fragmentCode;
        std::ifstream vShaderFile;
        std::ifstream fShaderFile;
        // ensure ifstream objects can throw exceptions:
        vShaderFile.exceptions (std::ifstream::failbit | std::ifstream::badbit);
        fShaderFile.exceptions (std::ifstream::failbit | std::ifstream::badbit);
        try 
        {
            // open files
            vShaderFile.open(vertexPath);
            fShaderFile.open(fragmentPath);
            if (!vShaderFile.is_open()) { std::cerr << "Error opening file" << std::endl;}
            if (!fShaderFile.is_open()) { std::cerr << "Error opening file" << std::endl;}
            std::stringstream vShaderStream, fShaderStream;
            // read file's buffer contents into streams
            vShaderStream << vShaderFile.rdbuf();
            fShaderStream << fShaderFile.rdbuf();
            // close file handlers
            vShaderFile.close();
            fShaderFile.close();
            // convert stream into string
            vertexCode   = vShaderStream.str();
            fragmentCode = fShaderStream.str();
            //std::cout << "---- VS SOURCE ----\n";
            //std::cout << vertexCode << '\n';

            //std::cout << "---- FS SOURCE ----\n";
            //std::cout << fragmentCode << '\n';
            
            // std::cout << "Vertex code size: " << vertexCode.size() << std::endl;
            // std::cout << "Fragment code size: " << fragmentCode.size() << std::endl;
            const char* vShaderCode = vertexCode.c_str();
            const char * fShaderCode = fragmentCode.c_str();
            // 2. compile shaders
            unsigned int vertex, fragment;
            // vertex shader
            vertex = glCreateShader(GL_VERTEX_SHADER);
            glShaderSource(vertex, 1, &vShaderCode, NULL);
            glCompileShader(vertex);
            checkCompileErrors(vertex, "VERTEX");
            // fragment Shader
            fragment = glCreateShader(GL_FRAGMENT_SHADER);
            glShaderSource(fragment, 1, &fShaderCode, NULL);
            glCompileShader(fragment);
            checkCompileErrors(fragment, "FRAGMENT");
            // shader Program
            ID = glCreateProgram();
            glAttachShader(ID, vertex);
            glAttachShader(ID, fragment);
            glLinkProgram(ID);
            checkCompileErrors(ID, "PROGRAM");
            // delete the shaders as they're linked into our program now and no longer necessary
            glDeleteShader(vertex);
            glDeleteShader(fragment);

        }
        catch (std::ifstream::failure& e)
        {
            std::cout << "ERROR::SHADER::FILE_NOT_SUCCESSFULLY_READ: " << e.what() << std::endl;
        }
       
    }
    // activate the shader
    // ------------------------------------------------------------------------
    void use() 
    { 
        glUseProgram(ID); 
    }
    // utility uniform functions
    // ------------------------------------------------------------------------
    void setBool(const std::string &name, bool value) const
    {         
        glUniform1i(glGetUniformLocation(ID, name.c_str()), (int)value); 
    }
    // ------------------------------------------------------------------------
    void setInt(const std::string &name, int value) const
    { 
        glUniform1i(glGetUniformLocation(ID, name.c_str()), value); 
    }
    // ------------------------------------------------------------------------
    void setFloat(const std::string &name, float value) const
    { 
        glUniform1f(glGetUniformLocation(ID, name.c_str()), value); 
    }
    
    // ------------------------------------------------------------------------
    void setMat4(const std::string &name, glm::mat4 value) const 
    {
        glUniformMatrix4fv(glGetUniformLocation(ID, name.c_str()),
                       1, GL_FALSE,
                       glm::value_ptr(value));
    }
     // shader related methods     
    void setUniform1i(GLuint shaderID, const char * label, int value)
    {
        glUniform1i(glGetUniformLocation(shaderID, label), value);
    }
    void setUniform1f(GLuint shaderID, const char * label, float value)
    {
        glUniform1f(glGetUniformLocation(shaderID, label), value);
    }
    void setUniformMat4(GLuint shaderID, const char * label, const glm::mat4 &value)
    {
        glUniformMatrix4fv(glGetUniformLocation(shaderID, label),1, GL_FALSE, (&value[0][0]));
    }
    void setUniformvec3(GLuint shaderID, const char * label, const glm::vec3 &value)
    {
        glUniform3fv(glGetUniformLocation(shaderID, label), 1, glm::value_ptr(value));
    }
    void setUniformMat3(GLuint shaderID, const char * label, const glm::mat3 &value)
    {
        glUniformMatrix3fv(glGetUniformLocation(shaderID, label), 1, GL_FALSE, glm::value_ptr(value));
    }
    

private:
    // utility function for checking shader compilation/linking errors.
    // ------------------------------------------------------------------------
    void checkCompileErrors(unsigned int shader, std::string type)
    {int success;
        char infoLog[1024];
        if (type != "PROGRAM")
        {
            glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
            if (!success)
            {
                glGetShaderInfoLog(shader, 1024, NULL, infoLog);
                std::cout << "ERROR::SHADER_COMPILATION_ERROR of type: " << type << "\n" << infoLog << "\n -- --------------------------------------------------- -- " << std::endl;
            }
        }
        else
        {
            glGetProgramiv(shader, GL_LINK_STATUS, &success);
            if (!success)
            {
                glGetProgramInfoLog(shader, 1024, NULL, infoLog);
                std::cout << "ERROR::PROGRAM_LINKING_ERROR of type: " << type << "\n" << infoLog << "\n -- --------------------------------------------------- -- " << std::endl;
            }
        }
    }
};


class ComputeShader : public Shader {

};
#endif

