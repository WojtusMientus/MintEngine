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
    vec3 CameraPosition;
};

struct MainLightShadowContext
{
    bool HasShadowMap;

    mat4 LightViewProjectionMatrix;
    float Bias;
    int RadiusPCF;
    int RadiusSquared;

    sampler2D ShadowMapTexture;
};

uniform ObjectContext u_ObjectContext;
uniform SceneContext u_SceneContext;
uniform MainLightShadowContext u_MainLightShadowContext;

out vec3 NormalVector;
out vec2 TexCoordinates;

out vec3 FragPosition;
out vec4 FragPositionLightSpace;


void main()
{
    vec4 VertexWorldPosition = u_ObjectContext.ModelMatrix * vec4(InPosition, 1.0f);

    gl_Position = u_SceneContext.ViewProjectionMatrix * VertexWorldPosition;

    FragPosition = vec3(VertexWorldPosition);
    FragPositionLightSpace = u_MainLightShadowContext.LightViewProjectionMatrix * vec4(FragPosition, 1.0f);

    NormalVector = u_ObjectContext.NormalMatrix * InNormals;
    TexCoordinates = InTexCoordinates;
}
