#version 460

out vec4 FragColor;

in vec3 NormalVector;

void main()
{
    FragColor = vec4(normalize(NormalVector), 1.0f);
}
