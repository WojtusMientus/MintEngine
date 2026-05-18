#version 460

layout (location = 0) in vec3 InPosition;
layout (location = 1) in vec3 InNormals;
layout (location = 2) in vec2 InTexCoordinates;

struct ObjectContext
{
    mat4 ModelMatrix;
    mat3 NormalMatrix;
};

struct SceneContext
{
    mat4 ViewProjectionMatrix;
};

uniform ObjectContext u_ObjectContext;
uniform SceneContext u_SceneContext;

out vec3 NormalVector;

void main()
{
    gl_Position = u_SceneContext.ViewProjectionMatrix * u_ObjectContext.ModelMatrix * vec4(InPosition, 1.0f);
    NormalVector = u_ObjectContext.NormalMatrix * InNormals;
}
