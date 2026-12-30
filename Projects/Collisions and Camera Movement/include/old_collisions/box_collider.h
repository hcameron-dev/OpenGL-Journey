#pragma once

#include "glad/glad.h"
#include "GLFW/include/glfw3.h"
#include "GLFW/include/glfw3native.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <glm/gtx/hash.hpp>

#include <iostream>
#include <string>
#include <algorithm>
#include "collider.h"
// #include "sphere_collider.h"

class collider;

class box_collider : public collider
{
    private:
        glm::vec3 box_axes;
        
    public:
        glm::vec3 get_axes() const {    return box_axes;    }
        void set_axes(glm::vec3 box_axes) {    this->box_axes = box_axes;    }

        void add_collisions(box_collider *a) override
        {
            std::cout << "test";
        }
        void add_collisions(sphere_collider*) override;

        bool is_colliding(box_collider*, glm::vec3) override
        {
            std::cout << "TEST";
            return false;
        }
        bool is_colliding(sphere_collider*, glm::vec3) override
        {
            std::cout << "TEST";
            return false;
        }

        bool block_movement_to_collision(glm::vec3 position) override
        {
            std::cout << "test";
            return false;
        }


        // glm::vec3 clamp_movement_to_collision(glm::vec3) override;

        // bool is_colliding() override;

        box_collider() : collider()
        {
            box_axes = glm::vec3(1.0f,1.0f,1.0f);
        }

        box_collider(glm::vec3 position, glm::vec3 box_axes) : collider(position), box_axes(box_axes)  {}

        // ~box_collider()
        // {
        //     if (!known_box_colliders.empty())
        //     {
        //         for (auto current : known_box_colliders)
        //         {
        //             // delete current.first;
        //             delete current;
        //         }
        //         known_box_colliders.clear();
        //     }
        // }
};