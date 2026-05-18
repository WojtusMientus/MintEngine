#version 460

layout (location = 0) in vec3 InPosition;
layout (location = 1) in vec3 InNormals;
layout (location = 2) in vec2 InTexCoordinates;

struct ObjectContext
{
    mat4 ModelMatrix;
};

struct MainLightShadowContext
{
    mat4 LightViewProjectionMatrix;
};

uniform ObjectContext u_ObjectContext;
uniform MainLightShadowContext u_MainLightShadowContext;

void main()
{
    gl_Position = u_MainLightShadowContext.LightViewProjectionMatrix * u_ObjectContext.ModelMatrix * vec4(InPosition, 1.0);
}
