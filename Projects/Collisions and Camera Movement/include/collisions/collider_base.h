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
#include <vector>

// #include "collider_box.h"
// #include "collider_sphere.h"

class collider_sphere;
class collider_box;

class collider_base
{
    public:
        enum COLLISION_TYPE { BOX, SPHERE };
    protected:
        glm::vec3 center_position;
        std::vector<collider_box> known_collider_boxes;
        std::vector<collider_sphere> known_collider_spheres;
    public:
        virtual COLLISION_TYPE get_collision_type() = 0;

        virtual glm::vec3 clamp_to_collision(glm::vec3 position) {return position;}

        virtual void add_collision(collider_box *collider) {    known_collider_boxes.push_back(*collider);    }
        virtual void add_collision(collider_sphere *collider) {   known_collider_spheres.push_back(*collider);   }

        // virtual void add_collision(collider_box &&collider) {    known_collider_boxes.push_back(collider);    }
        // virtual void add_collision(collider_sphere &&collider) {   known_collider_spheres.push_back(collider);   }

        void clear_known_colliders()
        {
            known_collider_boxes.clear();
            known_collider_boxes.resize(0);

            known_collider_spheres.clear();
            known_collider_spheres.resize(0);
        }

        virtual glm::vec3 get_colliding_position(collider_box *box,glm::vec3 position)  {return position;}
        virtual glm::vec3 get_colliding_position(collider_sphere *sphere,glm::vec3 position)  {return position;}


        virtual glm::vec3 get_center_position() const {   return center_position;   }
        virtual void set_center_position(glm::vec3 position) {   center_position = position;   }

        collider_base() {    center_position = glm::vec3(0.0f,0.0f,0.0f);    }
        collider_base(glm::vec3 position) : center_position(position) {}


        virtual  ~collider_base() = default;
};