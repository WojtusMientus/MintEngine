#version 460

layout (location = 0) in vec3 InPosition;
layout (location = 1) in vec3 InNormals;
layout (location = 2) in vec2 InTexCoordinates;

out vec2 TexCoordinates;

void main()
{
    gl_Position = vec4(InPosition, 1.0f);
    TexCoordinates = InTexCoordinates;
}
