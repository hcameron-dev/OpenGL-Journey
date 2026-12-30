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
// #include "box_collider.h"

class collider;

class sphere_collider : public collider
{
    private:
        float radius; 
    public:

        float get_radius() const {   return radius;   }
        void set_radius(float radius) {   this->radius = radius;   }

        void add_collisions(box_collider*) override;
        void add_collisions(sphere_collider *a) override
        {
            std::cout << "TEST";
        }

        bool is_colliding(box_collider*, glm::vec3) override;
        bool is_colliding(sphere_collider*, glm::vec3) override
        {
            std::cout << "TEST";
            return false;
        }

        bool block_movement_to_collision(glm::vec3 position) override
        {
            glm::vec3 temp_position = position;
            temp_position.y -= 1.0f;
            if (temp_position != glm::vec3(0.0f,0.0f,0.0f))
                temp_position = glm::normalize(temp_position);
            std::cout << "\nGOING: < "<< temp_position.x << ", " << temp_position.y << ", " << temp_position.z << " >";
            for (int i = 0; i < known_box_colliders.size(); i++)
            {
                if (is_colliding(&known_box_colliders[i], position))
                    return true;
            }
            return false;
        }

        // glm::vec3 clamp_movement_to_collision(glm::vec3) override;

        // bool is_colliding() override;

        sphere_collider() : collider()
        {
            radius = 1.0f;
        }

        sphere_collider(glm::vec3 position, float radius) : collider(position), radius(radius)  {}

        // ~sphere_collider()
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