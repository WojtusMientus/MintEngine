#version 460

out vec4 FragColor;

in vec3 NormalVector;
in vec2 TexCoordinates;

uniform vec4 BaseColor;
uniform sampler2D DiffuseTexture;
uniform sampler2D SpecularTexture;

void main()
{
    FragColor = BaseColor * texture(DiffuseTexture, TexCoordinates);
}
