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
#include "box_collider.h"
#include "sphere_collider.h"

void box_collider::add_collisions(sphere_collider *other_collider)
{
    // glm::vec3 half_extent = box_axes / 2.0f;

    // glm::vec3 box_max = other_collider->get_collider_position() + half_extent;
    // glm::vec3 box_min = other_collider->get_collider_position() - half_extent;

    // glm::vec3 closest_position = glm::clamp(this->center_position,box_min,box_max);

    // glm::vec3 distance = other_collider->get_collider_position() - closest_position;
    // float magnitude = glm::length(distance);

    // if (magnitude <= other_collider->get_radius())
    // {
    //     if (distance != glm::vec3(0.0f,0.0f,0.0f))
    //         colliding_directions[magnitude] = new glm::vec3(glm::normalize(distance));
    //     else
    //         colliding_directions[magnitude] = new glm::vec3(0.0f,0.0f,0.0f);
    // }
}
