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
#include "sphere_collider.h"
#include "box_collider.h"

void sphere_collider::add_collisions(box_collider *other_collider)
{
    glm::vec3 half_extent = other_collider->get_axes() / 2.0f;

    glm::vec3 box_max = other_collider->get_collider_position() + half_extent;
    glm::vec3 box_min = other_collider->get_collider_position() - half_extent;

    glm::vec3 closest_position = glm::clamp(this->center_position,box_min,box_max);

    glm::vec3 distance = this->center_position - closest_position;
    float magnitude = glm::length(distance);

    if (magnitude > radius)
        return;
    // glm::vec3 normalized_coord = (closest_position != glm::vec3(0.0f,0.0f,0.0f)) ? glm::normalize(closest_position) : closest_position;
    // std::cout << "\nCOLLIDING: < "<< normalized_coord.x << ", " << normalized_coord.y << ", " << normalized_coord.z << " >";
    // known_box_colliders.insert(new box_collider(*other_collider));
    known_box_colliders.push_back(*other_collider);
}

bool sphere_collider::is_colliding(box_collider *other_collider, glm::vec3 new_center)
{
    glm::vec3 half_extent = other_collider->get_axes() / 2.0f;

    glm::vec3 box_max = other_collider->get_collider_position() + half_extent;
    glm::vec3 box_min = other_collider->get_collider_position() - half_extent;

    glm::vec3 closest_position = glm::clamp(new_center,box_min,box_max);

    glm::vec3 distance = new_center - closest_position;
    float magnitude = glm::length(distance);

    if (magnitude > radius)
        return false;
    return true;
}
