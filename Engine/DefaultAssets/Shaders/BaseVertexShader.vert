#version 460
layout (location = 0) in vec3 InPosition;

uniform mat4 u_ViewProjectionMat;

void main()
{
    gl_Position = u_ViewProjectionMat * vec4(InPosition, 1.0f);
}

