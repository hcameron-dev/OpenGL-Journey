#version 330 core

uniform vec4 test_color;

out vec4 frag_output;

void main()
{
    frag_output = test_color;
}