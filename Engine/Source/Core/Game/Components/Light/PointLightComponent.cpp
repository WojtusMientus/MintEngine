
#include "Core/Game/Components/Light/PointLightComponent.h"
#include "Core/Renderer/Light/LightManager.h"


namespace Mint::Core
{
    PointLightComponent::~PointLightComponent() {}

    void PointLightComponent::Init(GameObject* InGameObject)
    {
        SceneComponent::Init(InGameObject);
        LightManager::Get().RegisterPointLight(this);
    }

    void PointLightComponent::Shutdown()
    {
        LightManager::Get().UnRegisterPointLight(this);
        SceneComponent::Shutdown();
    }

    PointLightData PointLightComponent::GetPointLightData() const
    {
        PointLightData PointLightData;

        PointLightData.Location = GetWorldLocation();
        PointLightData.BaseColor = m_BaseColor;
        PointLightData.Radius = m_Radius;

        return PointLightData;
    }
}
