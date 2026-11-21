#ifndef SHADER_H
#define SHADER_H

#include "glad/glad.h"
#include "GLFW/include/glfw3.h"
#include "GLFW/include/glfw3native.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <iostream>
#include <string>
#include <sstream>
#include <fstream>

class shader
{
    private:
        unsigned int shader_id;
        GLint get_uni(const char *UNI_NAME)
        {   return glGetUniformLocation(shader_id, UNI_NAME);   }
    public:

        void use()
        {   glUseProgram(shader_id);    }

        void set_uniform(const char *UNI_NAME, glm::mat4 &value)
        {   glUniformMatrix4fv(get_uni(UNI_NAME), 1, GL_FALSE, glm::value_ptr(value));  }
        void set_uniform(const char *UNI_NAME, glm::vec4 &value)
        {   glUniform4fv(get_uni(UNI_NAME), 1, glm::value_ptr(value));  }
        void set_uniform(const char *UNI_NAME, glm::vec4 &&value)
        {   glUniform4fv(get_uni(UNI_NAME), 1, glm::value_ptr(value));  }


        shader(std::string &&vertex_shader_loc, std::string &&fragment_shader_loc)
        {
            std::string vertex_shader_source, fragment_shader_source;

            std::fstream vertex_file(vertex_shader_loc, std::ios::in), frag_file(fragment_shader_loc, std::ios::in);
            vertex_file.exceptions(std::ios::failbit | std::ios::badbit);
            frag_file.exceptions(std::ios::failbit | std::ios::badbit);

            std::stringstream vertex_reader, frag_reader;
            try
            {
                vertex_file >> vertex_reader.rdbuf();
                frag_file >> frag_reader.rdbuf();
                vertex_shader_source = vertex_reader.str();
                fragment_shader_source = frag_reader.str();
            }
            catch (std::exception e)
            {
                std::cout << "Error reading from files.\n";
            };
            vertex_file.close();
            frag_file.close();

            int success;
            char info_log[512];

            unsigned int vertex_shader = glCreateShader(GL_VERTEX_SHADER);
            const char *vertex_shader_source_c = vertex_shader_source.c_str();
            glShaderSource(vertex_shader, 1, &vertex_shader_source_c, nullptr);
            glCompileShader(vertex_shader);

            glGetShaderiv(vertex_shader, GL_COMPILE_STATUS, &success);
            if (!success)
            {
                glGetShaderInfoLog(vertex_shader, 512, nullptr, info_log);
                std::cout << "VERTEX SHADER COMPILE ERROR::" << info_log << '\n';
            }

            unsigned int fragment_shader = glCreateShader(GL_FRAGMENT_SHADER);
            const char *fragment_shader_source_c = fragment_shader_source.c_str();
            glShaderSource(fragment_shader, 1, &fragment_shader_source_c, nullptr);
            glCompileShader(fragment_shader);

            glGetShaderiv(fragment_shader, GL_COMPILE_STATUS, &success);
            if (!success)
            {
                glGetShaderInfoLog(fragment_shader, 512, nullptr, info_log);
                std::cout << "FRAGMENT SHADER COMPILE ERROR::" << info_log << '\n';
            }

            shader_id = glCreateProgram();
            glAttachShader(shader_id, vertex_shader);
            glAttachShader(shader_id, fragment_shader);
            glLinkProgram(shader_id);

            glDeleteShader(vertex_shader);
            glDeleteShader(fragment_shader);

            glGetProgramiv(shader_id, GL_LINK_STATUS, &success);
            if (!success)
            {
                glGetProgramInfoLog(shader_id, 512, nullptr, info_log);
                std::cout << "PROGRAM LINKAGE ERROR::" << info_log << '\n';
            }
        }
    
    ~shader()
    {
        glDeleteProgram(shader_id);
    }
};


#endif