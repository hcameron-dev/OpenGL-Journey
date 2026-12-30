#pragma once

#include "glad/glad.h"
#include "GLFW/include/glfw3.h"
#include "GLFW/include/glfw3native.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <iostream>
#include <string>
#include <algorithm>

#include "collider_sphere.h"

class camera
{
    private:
        GLFWwindow *window;
        glm::vec3 camera_pos, camera_front, camera_up;

        collider_sphere main_collider;

        double deltatime, last_frame;
        float sensitivity;
        float yaw,pitch,roll;

        double cursor_last_x, cursor_last_y;

        float fov;
        bool camera_first;
    public:
        void make_priority()
        {   glfwSetWindowUserPointer(window,this);   }
        void set_window(GLFWwindow *window)
        {   this->window = window;  }

        // =====| deltatime |=====
        void update_deltatime()
        {
            deltatime = glfwGetTime() - last_frame;
            last_frame = glfwGetTime();
        }

        double get_deltatime()  const {    return deltatime;   }


        // =====| Collider |=====
        void update_camera_collider()
        {
            glm::vec3 camera_collider_pos = camera_pos;
            camera_collider_pos.y -= 1.0f;
            main_collider.set_center_position(camera_collider_pos);
        }

        void add_collisions(collider_box *coll)   {    main_collider.add_collision(coll);    }
        void add_collisions(collider_box coll)   {    main_collider.add_collision(&coll);    }

        glm::vec3 clamp_movement_to_collision(const glm::vec3 &position)   {    return main_collider.clamp_to_collision(position);    }

        void reset_collider()   {    main_collider.clear_known_colliders();    }

        // =====| sensitivity |=====
        float get_sensitivity() const {    return sensitivity;    }
        void set_sensitivity(float sensitivity)  {    this->sensitivity = sensitivity;    }

        // =====| FOV |=====
        float get_fov() const    {    return fov;    }
        float &grab_fov()    {    return fov;    }

        void set_fov(float fov)     {   this->fov = fov;   }

        // =====| Camera position |=====
        glm::vec3 get_pos() const {     return camera_pos;    }
        glm::vec3 &grab_pos() {     return camera_pos;    }

        glm::vec3 set_pos(glm::vec3 camera_pos) {    this->camera_pos = camera_pos;    }

        // =====| Camera front |=====
        glm::vec3 get_front() const {    return camera_front;   }
        glm::vec3 &grab_front() {   return camera_front;   }

        glm::vec3 set_front(glm::vec3 camera_front) {    this->camera_front = camera_front;    }

        // =====| Camera up |=====
        glm::vec3 get_up() const {    return camera_up;   }
        glm::vec3 &grab_up() {   return camera_up;   }

        glm::vec3 set_up(glm::vec3 camera_up) {    this->camera_up = camera_up;    }

        glm::vec3 get_right() const
        {    return glm::cross(camera_front, camera_up);    }

        glm::mat4 get_view_matrix() const
        {   return glm::lookAt(camera_pos, camera_pos + camera_front, camera_up);   }

        camera(GLFWwindow *window, glm::vec3 camera_pos, glm::vec3 camera_front, glm::vec3 camera_up) :
        window(window), camera_pos(camera_pos), camera_front(camera_front), camera_up(camera_up)
        {
            glfwSetWindowUserPointer(window, this);
            camera_first = true;
            fov = 90.0f;
            yaw = -90.0f;
            pitch = 30.0f;
            roll = 0.0f;
            sensitivity = 1.0f;

            deltatime = 0.0;
            last_frame = 0.0;
            update_camera_collider();
        }
        camera(GLFWwindow *window, glm::vec3 camera_pos, glm::vec3 camera_front, glm::vec3 camera_up, float yaw, float pitch, float roll, float fov = 90.0f) :
        window(window), camera_pos(camera_pos), camera_front(camera_front), camera_up(camera_up), yaw(yaw), pitch(pitch), roll(roll), fov(fov)
        {
            glfwSetWindowUserPointer(window, this);
            camera_first = true;
            sensitivity = 1.0f;

            deltatime = 0.0;
            last_frame = 0.0;
            update_camera_collider();
        }

        static void set_cursor_pos_callback(GLFWwindow *window, double x_pos, double y_pos)
        { 
            camera *current_camera = static_cast<camera*>(glfwGetWindowUserPointer(window));

            if (current_camera->camera_first)
            {
                current_camera->cursor_last_x = x_pos;
                current_camera->cursor_last_y = y_pos;

                current_camera->camera_first = false;
            }

            double offset_x = x_pos - current_camera->cursor_last_x;
            double offset_y = current_camera->cursor_last_y - y_pos;

            current_camera->cursor_last_x = x_pos;
            current_camera->cursor_last_y = y_pos;

            float current_sens = current_camera->sensitivity * static_cast<float>(current_camera->deltatime);

            current_camera->yaw += static_cast<float>(offset_x) * current_sens;
            current_camera->pitch += static_cast<float>(offset_y) * current_sens;

            current_camera->pitch = std::clamp(current_camera->pitch, -89.0f, 89.0f);

            glm::vec3 direction;
            direction.x = std::cos(glm::radians(current_camera->yaw))*std::cos(glm::radians(current_camera->pitch));
            direction.y = std::sin(glm::radians(current_camera->pitch));
            direction.z = std::sin(glm::radians(current_camera->yaw))*std::cos(glm::radians(current_camera->pitch));

            current_camera->camera_front = glm::normalize(direction);
        }
};