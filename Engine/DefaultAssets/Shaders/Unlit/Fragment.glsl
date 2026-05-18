#version 460

struct Material
{
    vec3 BaseColor;
    sampler2D AlbedoTexture;
};

uniform Material u_Material;

out vec4 FragColor;

in vec2 TexCoordinates;

void main()
{
    FragColor = vec4(u_Material.BaseColor, 1.0f) * texture(u_Material.AlbedoTexture, TexCoordinates);
}
