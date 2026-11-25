#include "glad/glad.h"
#include "GLFW/include/glfw3.h"
#include "GLFW/include/glfw3native.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include "shader.h"

#include <iostream>
#include <string>

void framebuffer_size_callback(GLFWwindow*, int, int);
void input_handling(GLFWwindow*);

int main()
{
    // SET UP
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow *window = glfwCreateWindow(1920, 1090, "Window", nullptr, nullptr);
    if (!window)
    {
        std::cout << "Window failed to create.\n";
        return 1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress)))
    {
        std::cout << "glad failed to load.\n";
        return 1;
    }

    shader main_shader("glsl/vertex_shader.glsl","glsl/fragment_shader.glsl");

    // Vertex data set up.
    float vertex_data[]
    {
        -0.5f, 0.5f, 0.0f, /* Top left */      0.0f, 1.0f,
        -0.5f, -0.5f, 0.0f, /* Bottom Left */  0.0f, 0.0f,
        0.5f, -0.5f, 0.0f,  /* Bottom Right */ 1.0f, 0.0f,
        0.5f, 0.5f, 0.0f,  /* Top Right */     1.0f, 1.0f,
        0.0f, 0.5f, 0.0f, /* Top Mid */        0.5f, 1.0f 
    };

    unsigned int indices[]
    {
        1, 2, 4, // Basic triangle
        0, 1, 2, // Basic square
        0, 2, 3 
    };

    // Buffer objects
    unsigned int VBO, VAO, EBO;

    glGenBuffers(1, &VBO);
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);

    glBufferData(GL_ARRAY_BUFFER, sizeof(vertex_data), vertex_data, GL_STATIC_DRAW);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);
    
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), reinterpret_cast<void*>(0));
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), reinterpret_cast<void*>(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);


    // Textures
    unsigned int texture[2];
    glGenTextures(2, texture);
    glBindTexture(GL_TEXTURE_2D, texture[0]);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    int width, height, nr_channel;
    stbi_set_flip_vertically_on_load(true);

    unsigned char *tex_data = stbi_load("content\\textures\\bee.png", &width, &height, &nr_channel, 0);
    if (tex_data)
    {
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, tex_data);
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else
        std::cout << "Failed to load texture" << std::endl;
    
    stbi_image_free(tex_data);
    tex_data = nullptr;

    glBindTexture(GL_TEXTURE_2D, texture[1]);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    tex_data = stbi_load("content\\textures\\flower.png", &width, &height, &nr_channel, 0);
    if (tex_data)
    {
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, tex_data);
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else
        std::cout << "Failed to load texture" << std::endl;
    
    stbi_image_free(tex_data);
    tex_data = nullptr;
    glBindTexture(GL_TEXTURE_2D, 0);
    
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // Render loop
    int win_h, win_w;
    double cur_x, cur_y;
    while (!glfwWindowShouldClose(window))
    {
        input_handling(window);
        glfwGetCursorPos(window, &cur_x, &cur_y);

        glfwGetFramebufferSize(window,&win_w,&win_h);

        cur_x = (2.0f * static_cast<float>(cur_x)) / win_w - 1.0f;
        cur_y = 1.0f - (2.0f * static_cast<float>(cur_y)) / win_h;

        glClearColor(0.0f, 0.5f, 0.5f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        main_shader.use();
        glBindTexture(GL_TEXTURE_2D, texture[0]);
        glBindVertexArray(VAO);

        // Transformation of bee
        glm::mat4 transform(1.0f);
        transform = glm::scale(transform, glm::vec3(1.0f/6.0f,1.0f/5.0f,1.0f/5.0f));
        transform = glm::translate(transform, glm::vec3(cur_x*3 + sin(glfwGetTime()), cur_y*3 + cos(glfwGetTime()), 0.0f));
        transform = glm::rotate(transform, static_cast<float>(sin(glfwGetTime())), glm::vec3(0.0f, 0.0f, 1.0f));
        main_shader.set_uniform("transform", transform);

        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, reinterpret_cast<void*>(3 * sizeof(unsigned int)));
        glBindTexture(GL_TEXTURE_2D, texture[1]);

        // Transformation of flower
        transform = glm::mat4(1.0f);
        transform = glm::scale(transform, glm::vec3(1.0f/8.0f,1.0f/5.0f,1.0f/8.0f));
        transform = glm::translate(transform, glm::vec3(cur_x*5.5f, cur_y*5.5f, 0.0f));
        main_shader.set_uniform("transform", transform);
                                                
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, reinterpret_cast<void*>(3 * sizeof(unsigned int)));

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
    glDeleteVertexArrays(1, &VAO);
    glfwDestroyWindow(window);
    return 0;
}

void input_handling(GLFWwindow *window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}

void framebuffer_size_callback(GLFWwindow *window, int width, int height)
{   glViewport(0,0,width,height);   }