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
#include <unordered_set>
#include <vector>
#include <algorithm>

class box_collider;
class sphere_collider;

class collider
{
    protected:
        glm::vec3 center_position;
        std::vector<box_collider> known_box_colliders;

    public:
        void update_collider_position(glm::vec3 position) {    center_position = position;    }
        // void reset_blocking_axes() {    blocking_axes = glm::vec3();    }

        void clear_colliding_directions()
        {
            // for (auto current : known_box_colliders)
            // {
            //     // delete current.first;
            //     delete current;
            // }
            // known_box_colliders.clear();
            known_box_colliders.clear();
            known_box_colliders.resize(0);
        }

        glm::vec3 get_collider_position() const {    return center_position;    }

        // virtual glm::vec3 clamp_movement_to_collision(glm::vec3) = 0;
        virtual bool block_movement_to_collision(glm::vec3 position) = 0;


        virtual void add_collisions(box_collider*) = 0;
        virtual void add_collisions(sphere_collider*) = 0;

        virtual bool is_colliding(box_collider*, glm::vec3) = 0;
        virtual bool is_colliding(sphere_collider*, glm::vec3) = 0;

        // virtual bool is_colliding() const {    return known_colliders.empty();    }

        collider()  {    center_position = glm::vec3(0.0f,0.0f,0.0f);    }

        collider(glm::vec3 position) : center_position(position) {}

        // virtual ~collider() = default;

        virtual ~collider() = default;
        // {
        //     for (auto current : known_box_colliders)
        //     {
        //         // delete current.first;
        //         delete current;
        //     }
        //     known_box_colliders.clear();
        // }
};