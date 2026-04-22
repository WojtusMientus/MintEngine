#version 460

layout (location = 0) in vec3 InPosition;
layout (location = 1) in vec3 InNormals;
layout (location = 2) in vec2 InTexCoordinates;

uniform mat4 u_ViewProjectionMat;

out vec3 NormalVector;
out vec2 TexCoordinates;

void main()
{
    gl_Position = u_ViewProjectionMat * vec4(InPosition, 1.0f);

    NormalVector = InNormals;
    TexCoordinates = InTexCoordinates;
}
