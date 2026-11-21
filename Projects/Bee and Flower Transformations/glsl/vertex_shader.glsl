#version 330 core
layout(location = 0) in vec3 apos;
layout(location = 1) in vec2 atex;

uniform mat4 transform;
out vec2 tex_coords;

void main()
{
    gl_Position = transform * vec4(apos, 1.0f);
    tex_coords = atex;
}