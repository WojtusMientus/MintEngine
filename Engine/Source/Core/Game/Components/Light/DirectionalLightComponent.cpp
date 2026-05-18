
#include "Core/Game/Components/Light/DirectionalLightComponent.h"
#include "Core/Renderer/Light/LightManager.h"


namespace Mint::Core
{
    DirectionalLightComponent::~DirectionalLightComponent() {}

    void DirectionalLightComponent::Init(GameObject* InGameObject)
    {
        SceneComponent::Init(InGameObject);
        LightManager::Get().RegisterDirectionalLight(this);
    }

    void DirectionalLightComponent::Shutdown()
    {
        LightManager::Get().UnRegisterDirectionalLight(this);
        SceneComponent::Shutdown();
    }

    DirectionalLightData DirectionalLightComponent::GetDirectionalLightData() const
    {
        DirectionalLightData LightData;

        LightData.Direction = GetWorldForwardVector();
        LightData.AmbientColor = m_AmbientColor;
        LightData.BaseColor = m_BaseColor;

        return LightData;
    }

    void DirectionalLightComponent::SetCastShadowsEnabled(bool InCanCastShadows)
    {
        m_CastShadows = InCanCastShadows;
    }

    void DirectionalLightComponent::SetLightEnabled(bool InIsLightEnabled)
    {
        if (InIsLightEnabled == m_IsLightEnabled)
        {
            return;
        }

        m_IsLightEnabled = InIsLightEnabled;

        if (m_IsLightEnabled)
        {
            LightManager::Get().SetActiveDirectionalLight(this);
        }
    }
}
