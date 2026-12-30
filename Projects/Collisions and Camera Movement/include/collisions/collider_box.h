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
#include "collider_sphere.h"

class collider_base;

class collider_box : public collider_base
{
    private:
        glm::vec3 axes;
    public:
        COLLISION_TYPE get_collision_type() override    {   return BOX;   }

        glm::vec3 get_axes() const {    return axes;    }
        void set_axes(glm::vec3 axes) {    this->axes = axes;    }

        glm::vec3 get_colliding_position(collider_sphere*,glm::vec3) override;

        collider_box() : collider_base()    {   axes = glm::vec3(1.0f,1.0f,1.0f);   }
        collider_box(glm::vec3 position) : collider_base(position) {   axes = glm::vec3(1.0f,1.0f,1.0f);   }
        collider_box(glm::vec3 position, glm::vec3 axes) : collider_base(position), axes(axes) {}

        ~collider_box() = default;
        
};