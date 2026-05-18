
#include "Core/Assets/Shaders/ShaderUniformBinding.h"
#include "Core/Assets/Shaders/Shader.h"
#include "Core/Assets/Textures/Texture2D.h"
#include "Core/Renderer/Light/LightManager.h"
#include "Core/Renderer/RenderContext/RenderContext.h"


namespace Mint::Core
{
    void IShaderUniformBinding::Init(const Shader* InShader)
    {
        m_UniformLocation = InShader->GetUniformLocation(m_Name);
    }

    TArray<TUniquePtr<IUniformBinding>> IUniformBinding::CreateUniformBindings(
        const TArray<UniformBindingType>& InUniformBindingTypes)
    {
        TArray<TUniquePtr<IUniformBinding>> CreatedUniformBindings;
        CreatedUniformBindings.Reserve(InUniformBindingTypes.Num());

        for (UniformBindingType BindingType : InUniformBindingTypes)
        {
            CreatedUniformBindings.Add(CreateUniformBinding(BindingType));
        }

        return CreatedUniformBindings;
    }

    TUniquePtr<IUniformBinding> IUniformBinding::CreateUniformBinding(UniformBindingType InBindingType)
    {
        switch (InBindingType)
        {
            case UniformBindingType::ModelMatrix: return std::make_unique<ObjectModelMatrixBinding>();
            case UniformBindingType::ViewProjectionMatrix: return std::make_unique<SceneViewProjectionMatrixBinding>();

            case UniformBindingType::ObjectContext: return std::make_unique<ObjectContextUniformBinding>();
            case UniformBindingType::SceneContext: return std::make_unique<SceneContextUniformBinding>();

            case UniformBindingType::DirectionalLight: return std::make_unique<DirectionalLightContextUniformBinding>();
            case UniformBindingType::PointLights: return std::make_unique<PointLightsContextUniformBinding>();

            case UniformBindingType::DirectionalLightShadow: return std::make_unique<DirectionalLightShadowContextUniformBinding>();

            case UniformBindingType::FrameContext: return std::make_unique<FrameContextUniformBinding>();
            default: break;
        }
        CHECK_MESSAGE(false, "Unsupported Uniform Binding Type!");
        return nullptr;
    }

    void ISingleUniformBinding::CacheUniformLocations(const Shader* InShader)
    {
        m_UniformLocation = InShader->GetUniformLocation(GetUniformName());
    }

    void ObjectModelMatrixBinding::UploadBinding(const Shader* InShader,
        const RenderContext& InRenderContext)
    {
        InShader->SetUniformMatrix4f(m_UniformLocation, InRenderContext.ObjectContext.ModelMat);
    }

    void SceneViewProjectionMatrixBinding::UploadBinding(const Shader* InShader, const RenderContext& InRenderContext)
    {
        InShader->SetUniformMatrix4f(m_UniformLocation, InRenderContext.SceneContext.ViewProjectionMat);
    }

    void ObjectContextUniformBinding::UploadBinding(const Shader* InShader, const RenderContext& InRenderContext)
    {
        InShader->SetUniformMatrix4f(m_ModelMatLocation, InRenderContext.ObjectContext.ModelMat);
        InShader->SetUniformMatrix3f(m_NormalMatLocation, InRenderContext.ObjectContext.NormalMat);
    }

    void ObjectContextUniformBinding::CacheUniformLocations(const Shader* InShader)
    {
        m_ModelMatLocation = InShader->GetUniformLocation(Names::ShaderUniformBindings::Object::ModelMatrix);
        m_NormalMatLocation = InShader->GetUniformLocation(Names::ShaderUniformBindings::Object::NormalMatrix);
    }

    void SceneContextUniformBinding::UploadBinding(const Shader* InShader, const RenderContext& InRenderContext)
    {
        InShader->SetUniformMatrix4f(m_ViewProjectionMatLocation, InRenderContext.SceneContext.ViewProjectionMat);
        InShader->SetUniformVector3f(m_CameraPositionLocation, InRenderContext.SceneContext.CameraPosition);
    }

    void SceneContextUniformBinding::CacheUniformLocations(const Shader* InShader)
    {
        m_ViewProjectionMatLocation = InShader->GetUniformLocation(Names::ShaderUniformBindings::Scene::ViewProjectionMatrix);
        m_CameraPositionLocation = InShader->GetUniformLocation(Names::ShaderUniformBindings::Scene::CameraPosition);
    }

    void DirectionalLightContextUniformBinding::UploadBinding(const Shader* InShader,
        const RenderContext& InRenderContext)
    {
        InShader->SetUniformVector3f(m_DirectionLocation, InRenderContext.LightContext.MainLightData.Direction);
        InShader->SetUniformVector3f(m_AmbientColorLocation, InRenderContext.LightContext.MainLightData.AmbientColor);
        InShader->SetUniformVector3f(m_BaseColorLocation, InRenderContext.LightContext.MainLightData.BaseColor);
    }

    void DirectionalLightContextUniformBinding::CacheUniformLocations(const Shader* InShader)
    {
        m_DirectionLocation = InShader->GetUniformLocation(Names::ShaderUniformBindings::Light::DirectionalLight::Direction);
        m_AmbientColorLocation = InShader->GetUniformLocation(Names::ShaderUniformBindings::Light::DirectionalLight::AmbientColor);
        m_BaseColorLocation = InShader->GetUniformLocation(Names::ShaderUniformBindings::Light::DirectionalLight::BaseColor);
    }

    void PointLightsContextUniformBinding::UploadBinding(const Shader* InShader, const RenderContext& InRenderContext)
    {
        const int32 MaxPossibleLights = Math::Min(m_PointLightUniformLocations.Num(),
            InRenderContext.LightContext.PointLightsData.Num());

        InShader->SetUniformInt(m_PointLightsCountLocation, MaxPossibleLights);

        for (int32 Index = 0; Index < MaxPossibleLights; Index++)
        {
            InShader->SetUniformVector3f(m_PointLightUniformLocations[Index].PositionLocation,
                InRenderContext.LightContext.PointLightsData[Index].Location);

            InShader->SetUniformVector3f(m_PointLightUniformLocations[Index].BaseColorLocation,
                InRenderContext.LightContext.PointLightsData[Index].BaseColor);

            InShader->SetUniformFloat(m_PointLightUniformLocations[Index].RadiusLocation,
                InRenderContext.LightContext.PointLightsData[Index].Radius);
        }
    }

    void PointLightsContextUniformBinding::CacheUniformLocations(const Shader* InShader)
    {
        m_PointLightUniformLocations.AddZeroed(LightManager::Get().GetMaxPointLightCount());
        m_PointLightsCountLocation = InShader->GetUniformLocation(Names::ShaderUniformBindings::Light::PointLight::Count);

        const String PointLightsShaderName = Names::ShaderUniformBindings::Light::PointLight::ShaderName;

        for (int32 Index = 0; Index < m_PointLightUniformLocations.Num(); Index++)
        {
            const String PositionLocationName = PointLightsShaderName + "[" + std::to_string(Index) + "]."
                + Names::ShaderUniformBindings::Light::PointLight::Position;

            const String BaseColorLocationName = PointLightsShaderName + "[" + std::to_string(Index) + "]."
                + Names::ShaderUniformBindings::Light::PointLight::BaseColor;

            const String RadiusLocationName = PointLightsShaderName + "[" + std::to_string(Index) + "]."
                + Names::ShaderUniformBindings::Light::PointLight::Radius;

            m_PointLightUniformLocations[Index].PositionLocation = InShader->GetUniformLocation(PositionLocationName);
            m_PointLightUniformLocations[Index].BaseColorLocation = InShader->GetUniformLocation(BaseColorLocationName);
            m_PointLightUniformLocations[Index].RadiusLocation = InShader->GetUniformLocation(RadiusLocationName);
        }
    }

    void DirectionalLightShadowContextUniformBinding::UploadBinding(const Shader* InShader,
        const RenderContext& InRenderContext)
    {
        InShader->SetUniformInt(m_HasShadowMapLocation, InRenderContext.ShadowContext.MainLightShadowData.HasShadowMap);

        InShader->SetUniformMatrix4f(m_LightViewProjectionMatrixLocation, InRenderContext.ShadowContext.MainLightShadowData.LightViewProjectionMat);
        InShader->SetUniformFloat(m_ShadowBiasLocation, InRenderContext.ShadowContext.MainLightShadowData.ShadowBias);
        InShader->SetUniformInt(m_RadiusPCFLocation, InRenderContext.ShadowContext.MainLightShadowData.RadiusPCF);
        InShader->SetUniformInt(m_RadiusSquaredLocation, InRenderContext.ShadowContext.MainLightShadowData.RadiusSquared);

        InShader->SetUniformInt(m_ShadowMapTextureLocation, TextureSlots::MainLightShadowMapSlot);
        Texture2D::BindTexture(InRenderContext.ShadowContext.MainLightShadowData.ShadowMapTextureID, TextureSlots::MainLightShadowMapSlot);
    }

    void DirectionalLightShadowContextUniformBinding::CacheUniformLocations(const Shader* InShader)
    {
        m_HasShadowMapLocation = InShader->GetUniformLocation(Names::ShaderUniformBindings::Shadow::MainLightShadow::HasShadowMap);

        m_LightViewProjectionMatrixLocation = InShader->GetUniformLocation(Names::ShaderUniformBindings::Shadow::MainLightShadow::LightViewProjectionMatrix);
        m_ShadowBiasLocation = InShader->GetUniformLocation(Names::ShaderUniformBindings::Shadow::MainLightShadow::Bias);
        m_RadiusPCFLocation = InShader->GetUniformLocation(Names::ShaderUniformBindings::Shadow::MainLightShadow::RadiusPCF);
        m_RadiusSquaredLocation = InShader->GetUniformLocation(Names::ShaderUniformBindings::Shadow::MainLightShadow::RadiusSquared);

        m_ShadowMapTextureLocation = InShader->GetUniformLocation(Names::ShaderUniformBindings::Shadow::MainLightShadow::ShadowMapTexture);
    }

    void FrameContextUniformBinding::UploadBinding(const Shader* InShader, const RenderContext& InRenderContext)
    {
        InShader->SetUniformInt(m_SceneColorMapTextureLocation, TextureSlots::MainColorMapSlot);
        Texture2D::BindTexture(InRenderContext.FrameContext.SceneColorTextureID, TextureSlots::MainColorMapSlot);
    }

    void FrameContextUniformBinding::CacheUniformLocations(const Shader* InShader)
    {
        m_SceneColorMapTextureLocation = InShader->GetUniformLocation(Names::ShaderUniformBindings::Frame::MainColorMapTexture);
    }

    // void SceneRenderTextureBinding::UploadBinding(const Shader* InShader, const SceneContext& InSceneContext)
    // {
    //     InShader->SetUniformInt(m_UniformLocation, 0);
    //     Texture2D::BindTexture(InSceneContext.RenderTextureID);
    // }
}
