#version 460

out vec4 FragColor;

in vec3 NormalVector;
in vec2 TexCoordinates;


void main()
{
    FragColor = vec4(NormalVector, 1.0f);
}
