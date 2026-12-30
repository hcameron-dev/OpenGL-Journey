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

#include "collider_base.h"
#include "collider_box.h"

class collider_base;

class collider_sphere : public collider_base
{
    private:
        float radius;
    public:
        COLLISION_TYPE get_collision_type() override    {   return SPHERE;   }

        glm::vec3 clamp_to_collision(glm::vec3 position) override
        {
            for (int i = 0; i < known_collider_boxes.size(); i++)
            {
                position = get_colliding_position(&known_collider_boxes[i],position);
            }
            return position;
        }

        glm::vec3 get_colliding_position(collider_box*,glm::vec3) override;


        collider_sphere() : collider_base()    {   radius = 1.0f;   }
        collider_sphere(glm::vec3 position) : collider_base(position) {   radius = 1.0f;   }
        collider_sphere(glm::vec3 position, float radius) : collider_base(position), radius(radius) {}

        ~collider_sphere() = default;
        
};