#version 330 core
out vec4 frag_color;

uniform sampler2D tex_data;

in vec2 tex_coords;

void main()
{
    frag_color = texture(tex_data, tex_coords);
}