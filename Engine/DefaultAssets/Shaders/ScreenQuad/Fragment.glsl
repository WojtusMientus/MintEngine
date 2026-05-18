#version 460

struct FrameContext
{
    sampler2D ColorMapTexture;
};

uniform FrameContext u_FrameContext;

out vec4 FragColor;

in vec2 TexCoordinates;

void main()
{
    FragColor = vec4(vec3(texture(u_FrameContext.ColorMapTexture, TexCoordinates)), 1.0f);
}
