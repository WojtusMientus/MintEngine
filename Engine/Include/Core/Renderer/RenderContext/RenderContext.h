
#pragma once

#include "Core/Aliases/Types.h"


namespace Mint::Core
{

    struct ObjectContext
    {
        Matrix4 ModelMat = Matrix4(1.0f);
        Matrix3 NormalMat = Matrix3(1.0f);
    };

    struct SceneContext
    {
        Matrix4 ViewProjectionMat = Matrix4(1.0f);
        Vector3 CameraPosition = Vector3(0.0f);
    };

    struct DirectionalLightData
    {
        Vector3 Direction = Vector3(0.0f, -1.0f, 0.0f);
        Vector3 AmbientColor = Vector3(0.0f);
        Vector3 BaseColor = Vector3(0.0f);
    };

    struct PointLightData
    {
        Vector3 Location = Vec3::Zero;
        Vector3 BaseColor = Vector3(1.0f);
        float32 Radius = 1.0f;
    };

    struct LightContext
    {
        DirectionalLightData MainLightData;
        TArray<PointLightData> PointLightsData;
    };

    struct MainLightShadowData
    {
        bool HasShadowMap = false; // For skipping shadow calculation

        Matrix4 LightViewProjectionMat = Matrix4(1.0f);
        float32 ShadowBias = 0.0f;
        int32 RadiusPCF = 0;
        int32 RadiusSquared = 1;

        uint32 ShadowMapTextureID = 0;
    };

    struct ShadowContext
    {
        MainLightShadowData MainLightShadowData;
    };

    struct FrameContext
    {
        uint32 SceneColorTextureID = 0;
    };

    struct RenderContext
    {
        ObjectContext ObjectContext;
        SceneContext SceneContext;
        LightContext LightContext;
        ShadowContext ShadowContext;
        FrameContext FrameContext;
    };
}
