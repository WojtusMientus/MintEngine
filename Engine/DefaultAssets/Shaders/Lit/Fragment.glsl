#version 460
#define MAX_POINT_LIGHT_COUNT 8

struct Material
{
    vec3 BaseColor;
    sampler2D AlbedoTexture;
    sampler2D SpecularTexture;
    float SpecularPower;
};

struct SceneContext
{
    mat4 ViewProjectionMatrix;
    vec3 CameraPosition;
};

struct DirectionalLightContext
{
    vec3 Direction;
    vec3 AmbientColor;
    vec3 BaseColor;
};

struct PointLightContext
{
    vec3 Position;
    vec3 BaseColor;
    float Radius;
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

uniform Material u_Material;
uniform SceneContext u_SceneContext;
uniform DirectionalLightContext u_DirectionalLightContext;

uniform int u_PointLightCount;
uniform PointLightContext u_PointLightContexts[MAX_POINT_LIGHT_COUNT];

uniform MainLightShadowContext u_MainLightShadowContext;

out vec4 FragColor;

in vec3 NormalVector;
in vec2 TexCoordinates;

in vec3 FragPosition;
in vec4 FragPositionLightSpace;


float ShadowCalculation(vec4 FragPositionInLightSpace);

float CalculateSpecularExponent();
vec3 CalculateDirectionalLight(vec3 InViewDirectionFromFragmentToCamera, vec3 AlbedoTexture, vec3 SpecularTexture,
                               float SpecularExponent, float ShadowMultiplier, vec3 NormalizedNormalVector);
vec3 CalculatePointLight(PointLightContext InPointLight, vec3 InViewDirectionFromFragmentToCamera, vec3 AlbedoTexture,
                         vec3 SpecularTexture, float SpecularExponent, vec3 NormalizedNormalVector);



void main()
{
    vec3 NormalizedNormalVector = normalize(NormalVector);

    vec3 ViewDirectionFromFragmentToCamera = normalize(u_SceneContext.CameraPosition - FragPosition);
    vec3 AlbedoTexture =  vec3(texture(u_Material.AlbedoTexture, TexCoordinates));
    vec3 SpecularTexture =  vec3(texture(u_Material.SpecularTexture, TexCoordinates));

    float ShininessExponent = CalculateSpecularExponent();
    float ShadowValue = u_MainLightShadowContext.HasShadowMap ? 1.0f - ShadowCalculation(FragPositionLightSpace) : 1.0f;

    int MinNumberOfPointLights = min(u_PointLightCount, MAX_POINT_LIGHT_COUNT);

    vec3 ResultedColor = CalculateDirectionalLight(ViewDirectionFromFragmentToCamera, AlbedoTexture, SpecularTexture,
                                                   ShininessExponent, ShadowValue, NormalizedNormalVector);

    for (int Index = 0; Index < MinNumberOfPointLights; Index++)
    {
        ResultedColor += CalculatePointLight(u_PointLightContexts[Index], ViewDirectionFromFragmentToCamera,
                                             AlbedoTexture, SpecularTexture, ShininessExponent, NormalizedNormalVector);
    }

    FragColor = vec4(ResultedColor, 1.0f);
}


float CalculateSpecularExponent()
{
    float ClampedSpecularPower = clamp(u_Material.SpecularPower, 0.0f, 1.0f);
    float FinalExponent = exp2(mix(1.0f, 13.0f, ClampedSpecularPower)); // From 2 -> 8192
    return FinalExponent;
}

vec3 CalculateDirectionalLight(vec3 InViewDirectionFromFragmentToCamera, vec3 AlbedoTexture, vec3 SpecularTexture,
                               float SpecularExponent, float ShadowMultiplier, vec3 NormalizedNormalVector)
{
    vec3 AmbientColor = u_DirectionalLightContext.AmbientColor * AlbedoTexture;

    vec3 DirectionToLight = normalize(-u_DirectionalLightContext.Direction);
    float AlbedoStrength = max(dot(NormalizedNormalVector, DirectionToLight), 0.0f);
    vec3 AlbedoColor = u_DirectionalLightContext.BaseColor * AlbedoStrength * AlbedoTexture;

    vec3 ReflectedLightVector = reflect(u_DirectionalLightContext.Direction, NormalizedNormalVector);
    float SpecularStrength = pow(max(dot(InViewDirectionFromFragmentToCamera, ReflectedLightVector), 0.0f), SpecularExponent);
    vec3 SpecularColor = u_DirectionalLightContext.BaseColor * AlbedoStrength * SpecularStrength * SpecularTexture;

    return AmbientColor + ((AlbedoColor + SpecularColor) * ShadowMultiplier);
}


vec3 CalculatePointLight(PointLightContext InPointLight, vec3 InViewDirectionFromFragmentToCamera, vec3 AlbedoTexture,
                         vec3 SpecularTexture, float SpecularExponent, vec3 NormalizedNormalVector)
{
    vec3 DirectionToPointLight = InPointLight.Position - FragPosition;
    vec3 NormalizedDirectionToPointLight = normalize(DirectionToPointLight);
    float DistanceSquared = dot(DirectionToPointLight, DirectionToPointLight);

    float RadiusSquared = InPointLight.Radius * InPointLight.Radius;
    float Attenuation = pow(clamp(1.0 - (DistanceSquared / RadiusSquared), 0.0f, 1.0f), 2.0f);

    float AlbedoStrength = max(dot(NormalizedNormalVector, NormalizedDirectionToPointLight), 0.0f);
    vec3 AlbedoColor = InPointLight.BaseColor * AlbedoStrength * AlbedoTexture;

    vec3 ReflectedPointLightDirection = reflect(-NormalizedDirectionToPointLight, NormalizedNormalVector);
    float SpecularStrength = pow(max(dot(InViewDirectionFromFragmentToCamera, ReflectedPointLightDirection), 0.0f), SpecularExponent);
    vec3 SpecularColor = InPointLight.BaseColor * AlbedoStrength * SpecularStrength * SpecularTexture;

    return (AlbedoColor + SpecularColor) * Attenuation;
}

float ShadowCalculation(vec4 FragPositionInLightSpace)
{
    vec3 ProjectedCoordinates = FragPositionInLightSpace.xyz / FragPositionInLightSpace.w;
    vec3 ShadowMapCoordinates = ProjectedCoordinates * 0.5f + 0.5;

    if(ShadowMapCoordinates.z > 1.0)
    {
        return 0.0;
    }

    float CurrentDepthValue = ShadowMapCoordinates.z;

    float Bias = u_MainLightShadowContext.Bias;
    int RadiusPCF = u_MainLightShadowContext.RadiusPCF;
    int RadiusSquared = u_MainLightShadowContext.RadiusSquared;

    float FinalShadowValue = 0.0f;
    vec2 TexelSize = vec2(1.0f / textureSize(u_MainLightShadowContext.ShadowMapTexture, 0));

    for (int CoordX = -RadiusPCF; CoordX <= RadiusPCF; CoordX++)
    {
        for (int CoordY = -RadiusPCF; CoordY <= RadiusPCF; CoordY++)
        {
            float ShadowValuePCF = texture(u_MainLightShadowContext.ShadowMapTexture, ShadowMapCoordinates.xy + vec2(CoordX, CoordY) * TexelSize).r;
            FinalShadowValue += CurrentDepthValue - Bias > ShadowValuePCF ? 1.0f: 0.0;
        }
    }

    return FinalShadowValue / RadiusSquared;
}

