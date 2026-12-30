#include "collider_sphere.h"
#include "collider_box.h"


glm::vec3 collider_sphere::get_colliding_position(collider_box *box,glm::vec3 position)
{
    glm::vec3 temp_position = position;
    temp_position.y -= 1.0f;

    glm::vec3 half_extents = box->get_axes()/2.0f;

    glm::vec3 min = box->get_center_position() - half_extents;
    glm::vec3 max = box->get_center_position() + half_extents;

    glm::vec3 closest_position = glm::clamp(temp_position, min, max);
    glm::vec3 distance = temp_position - closest_position;
    float magnitude = glm::length(distance);

    if (magnitude > radius)
        return position;
    glm::vec3 temp_center = center_position;
    temp_center.y += 1.0f;
    return temp_center;
}