#include "glad/glad.h"
#include "GLFW/include/glfw3.h"
#include "GLFW/include/glfw3native.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include "shader.h"
#include "camera.h"
#include "sphere_collider.h"
#include "box_collider.h"

#include <iostream>
#include <string>
#include <algorithm>

void resize_callback(GLFWwindow*,int,int);

void input_handling(GLFWwindow*);

void ground(GLFWwindow*, shader*, unsigned int&);

void room_1(GLFWwindow*, shader*, unsigned int&);

int main()
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow *window = glfwCreateWindow(800,600,"Game Window",nullptr, nullptr);
    if (window == nullptr)
    {
        std::cout << "\nWindow failed to launch";
        glfwDestroyWindow(window);
        return 1;
    }
    glfwMakeContextCurrent(window);
    glfwSetWindowSizeCallback(window, resize_callback);
    glfwSetCursorPosCallback(window, camera::set_cursor_pos_callback);

    if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress)))
    {
        std::cout << "\nGlad failed to load.";
        glfwDestroyWindow(window);
        return 1;
    }

    float vertex_data[]
    {
        -1.0f,-1.0f,1.0f, // front face: Bottom left
        -1.0f,1.0f,1.0f, // front face: Top left
        1.0f,-1.0f,1.0f, // front face: Bottom Right
        1.0f,1.0f,1.0f, // front face: Top Right

       -1.0f,-1.0f,-1.0f,// back face: Bottom left
        -1.0f,1.0f,-1.0f, // back face: Top left
        1.0f,-1.0f,-1.0f, // back face: Bottom Right
        1.0f,1.0f,-1.0f, // back face: Top Right

        -1.0f,-1.0f,1.0f, // left face: Bottom left
        -1.0f,1.0f,1.0f, // left face: Top left
        -1.0f,-1.0f,-1.0f, // left face: Bottom right
        -1.0f,1.0f,-1.0f, // left face: Top right

        1.0f,-1.0f,1.0f, // right face: Bottom left
        1.0f,1.0f,1.0f, // right face: Top left
        1.0f,-1.0f,-1.0f, // right face: Bottom right
        1.0f,1.0f,-1.0f, // right face: Top right

        -1.0f,-1.0f,1.0f, // bottom face: Bottom left
        -1.0f,-1.0f,-1.0f, // bottom face: Top left
        1.0f,-1.0f,1.0f, // bottom face: Bottom right
        1.0f,-1.0f,-1.0f, // bottom face: Top right

        -1.0f,1.0f,1.0f, // top face: Bottom left
        -1.0f,1.0f,-1.0f, // top face: Top left
        1.0f,1.0f,1.0f, // top face: Bottom right
        1.0f,1.0f,-1.0f, // top face: Top right
    };
    unsigned int indices[]
    {
        // Front face
        0,1,2,
        1,2,3,

        // Back face
        4,5,6,
        5,6,7,

        // Left face
        8,9,10,
        9,10,11,

        // Right face
        12,13,14,
        13,14,15,

        // Bottom face
        16,17,18,
        17,18,19,

        // Top face
        20,21,22,
        21,22,23
    };
    shader main_shader("glsl\\vertex_shader.glsl","glsl\\fragment_shader.glsl");

    unsigned int VBO, VAO, EBO;

    glGenBuffers(1,&VBO);
    glGenBuffers(1,&EBO);

    glGenVertexArrays(1,&VAO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);

    glBufferData(GL_ARRAY_BUFFER, sizeof(vertex_data),vertex_data,GL_STATIC_DRAW);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices),indices,GL_STATIC_DRAW);

    glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,3 * sizeof(float), static_cast<void*>(0));
    glEnableVertexAttribArray(0);

    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);


    camera main_camera(window, glm::vec3(0.0f,1.0f,0.0f), glm::vec3(0.0f,0.0f,-1.0f), glm::vec3(0.0f,1.0f,0.0f));
    main_camera.set_sensitivity(15.0f);

    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    // glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
    glEnable(GL_DEPTH_TEST);
    while (!glfwWindowShouldClose(window))
    {
        input_handling(window);

        int window_width, window_height;
        glfwGetWindowSize(window,&window_width, &window_height);

        main_camera.reset_collider();
        main_camera.update_camera_collider();
        main_camera.make_priority();
        main_camera.update_deltatime();

        glClearColor(0.1f,0.1f,0.5f,1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        room_1(window, &main_shader, VAO);
        ground(window, &main_shader, VAO);

        glm::mat4 view = main_camera.get_view_matrix();

        glm::mat4 projection = glm::perspective(glm::radians(main_camera.get_fov()), static_cast<float>(window_width)/static_cast<float>(window_height),0.1f,800.0f);

        main_shader.set_uniform("view",view);
        main_shader.set_uniform("projection",projection);

        glfwPollEvents();
        glfwSwapBuffers(window);
    }
    glDeleteVertexArrays(1,&VAO);
    glDeleteBuffers(1,&VBO);
    glDeleteBuffers(1,&EBO);

    glfwDestroyWindow(window);
}
void resize_callback(GLFWwindow *window, int width, int height)
{   glViewport(0,0,width,height);   }

void input_handling(GLFWwindow *window)
{
    camera *main_camera = static_cast<camera*>(glfwGetWindowUserPointer(window));

    float movement_speed = 10.0f;

    movement_speed *= static_cast<float>(main_camera->get_deltatime());
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        main_camera->grab_pos() += glm::normalize(glm::cross(main_camera->get_up(), main_camera->get_right())) * movement_speed;
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        main_camera->grab_pos() -= glm::normalize(glm::cross(main_camera->get_up(), main_camera->get_right())) * movement_speed;
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        main_camera->grab_pos() -= glm::normalize(main_camera->get_right()) * movement_speed;
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        main_camera->grab_pos() += glm::normalize(main_camera->get_right()) * movement_speed;
    main_camera->grab_pos() = main_camera->clamp_movement_to_collision(main_camera->grab_pos());

    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window,true);
}

void ground(GLFWwindow *window, shader *main_shader, unsigned int &VAO)
{
    camera *main_camera = static_cast<camera*>(glfwGetWindowUserPointer(window));
    glBindVertexArray(VAO);
    main_shader->use();

    for (int i = 0; i < 100; i++)
    {
        for (int j = 0; j < 100; j++)
        {
            glm::mat4 model(1.0f);
            model = glm::translate(model, glm::vec3(j*2.0f - 100.0f,-0.01f,-i*2.0f + 100.0f));
        
            main_shader->set_uniform("model",model);
            main_shader->set_uniform("test_color",glm::vec4(0.0f,0.3f,0.0f,1.0f));

            glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, reinterpret_cast<void*>(24 * sizeof(unsigned int)));
        }
    }
}

void room_1(GLFWwindow *window, shader *main_shader, unsigned int &VAO)
{
    camera *main_camera = static_cast<camera*>(glfwGetWindowUserPointer(window));
    glBindVertexArray(VAO);
    main_shader->use();

    glm::mat4 model(1.0f);

    // float x_test = 10.0f * static_cast<float>(std::sin(glm::radians(glfwGetTime()*100)));
    // float z_test = 10.0f * static_cast<float>(std::cos(glm::radians(glfwGetTime()*100)));

    // glm::vec3 model_translate_pos(x_test,5.0f,z_test);
    // glm::vec3 model_translate_pos(1.0f,-1.0f,1.0f);

    // box_collider temp_collider(glm::vec3(1.0f,0.0f,1.0f), glm::vec3(10.0f,1.0f,10.0f));
    // main_camera->add_collisions(glm::vec3(1.0f,0.0f,1.0f), glm::vec3(10.0f,1.0f,10.0f));

    model = glm::translate(model, glm::vec3(1.0f,0.0f,1.0f));
    model = glm::scale(model,glm::vec3(10.0f,1.0f,10.0f));
        
    main_shader->set_uniform("model",model);
    main_shader->set_uniform("test_color",glm::vec4(0.2f,0.2f,0.2f,1.0f));

    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, reinterpret_cast<void*>(24 * sizeof(unsigned int)));

    model = glm::translate(model, glm::vec3(0.0f,12.0f,0.0f));
        
    main_shader->set_uniform("model",model);

    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, reinterpret_cast<void*>(24 * sizeof(unsigned int)));

    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 10; j++)
        {
            if (!((j == 4 || j == 5) && (i == 0 || i == 1)))
            {
                main_camera->add_collisions({glm::vec3(static_cast<float>(j)*2.0f - 8.0f,static_cast<float>(i)*2.0f,-10.0f)});


                model = glm::mat4(1.0f);
                model = glm::translate(model, glm::vec3(static_cast<float>(j)*2.0f - 8.0f,static_cast<float>(i)*2.0f,-10.0f));

                main_shader->set_uniform("model",model);
                main_shader->set_uniform("test_color",glm::vec4(0.1f,0.1f,0.1f,1.0f));
                glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
            }
            
            main_camera->add_collisions({glm::vec3(static_cast<float>(j)*2.0f - 8.0f,static_cast<float>(i)*2.0f,10.0f)});

            model = glm::mat4(1.0f);
            model = glm::translate(model, glm::vec3(static_cast<float>(j)*2.0f - 8.0f,static_cast<float>(i)*2.0f,10.0f));

            main_shader->set_uniform("model",model);
            main_shader->set_uniform("test_color",glm::vec4(0.1f,0.1f,0.1f,1.0f));
            glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

            main_camera->add_collisions({glm::vec3(12.0f,static_cast<float>(i)*2.0f,static_cast<float>(j)*2.0f - 8.0f)});


            model = glm::mat4(1.0f);
            model = glm::translate(model, glm::vec3(12.0f,static_cast<float>(i)*2.0f,static_cast<float>(j)*2.0f - 8.0f));

            main_shader->set_uniform("model",model);
            main_shader->set_uniform("test_color",glm::vec4(0.1f,0.1f,0.1f,1.0f));
            glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, reinterpret_cast<void*>(12 * sizeof(unsigned int)));

            // temp_collider.update_collider_position(glm::vec3(-8.0f,static_cast<float>(i)*2.0f,static_cast<float>(j)*2.0f - 8.0f));
            main_camera->add_collisions({glm::vec3(-8.0f,static_cast<float>(i)*2.0f,static_cast<float>(j)*2.0f - 8.0f)});

            model = glm::mat4(1.0f);
            model = glm::translate(model, glm::vec3(-8.0f,static_cast<float>(i)*2.0f,static_cast<float>(j)*2.0f - 8.0f));

            main_shader->set_uniform("model",model);
            main_shader->set_uniform("test_color",glm::vec4(0.1f,0.1f,0.1f,1.0f));
            glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, reinterpret_cast<void*>(12 * sizeof(unsigned int)));


        }
    }

}