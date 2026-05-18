
#include "Core/Renderer/Light/LightManager.h"
#include "Core/Utilities/ArrayUtils.h"


namespace Mint::Core
{
    LightManager::~LightManager() {}

    void LightManager::Init()
    {
        ISubsystem<LightManager>::Init();

        m_LightContext.PointLightsData.Reserve(m_MaxPointLightCount);
    }

    void LightManager::UpdateLightContext()
    {
        m_LightContext.MainLightData = m_CurrentDirectionalLight.IsValid() && m_CurrentDirectionalLight.Get()->IsLightEnabled() ?
            m_CurrentDirectionalLight.Get()->GetDirectionalLightData(): DirectionalLightData();

        UpdatePointLightContext();
    }

    void LightManager::RegisterDirectionalLight(DirectionalLightComponent* InDirectionalLightComponent)
    {
        if (!IsValidRaw(InDirectionalLightComponent))
        {
            return;
        }

        m_WeakSceneDirectionalLights.Add(TWeakObjectPtr<DirectionalLightComponent>(InDirectionalLightComponent));

        if (!m_CurrentDirectionalLight.IsValid())
        {
            m_CurrentDirectionalLight = TWeakObjectPtr<DirectionalLightComponent>(InDirectionalLightComponent);
            return;
        }

        InDirectionalLightComponent->SetLightEnabled(false);
        MT_LOG_WARNING("Multiple DirectionalLightComponents registered. Only one directional light is supported. ");
    }

    void LightManager::UnRegisterDirectionalLight(const DirectionalLightComponent* InDirectionalLightComponent)
    {
        if (!IsValidRaw(InDirectionalLightComponent))
        {
            return;
        }

        const int32 ComponentIndex = ArrayUtils::FindWeakObjectIndex(m_WeakSceneDirectionalLights, InDirectionalLightComponent);
        if (ComponentIndex != INVALID_INDEX)
        {
            m_WeakSceneDirectionalLights.RemoveAt(ComponentIndex);
        }
    }

    void LightManager::RegisterPointLight(PointLightComponent* InPointLightComponent)
    {
        if (!IsValidRaw(InPointLightComponent))
        {
            return;
        }

        m_WeakScenePointLights.Add(TWeakObjectPtr<PointLightComponent>(InPointLightComponent));
    }

    void LightManager::UnRegisterPointLight(const PointLightComponent* InPointLightComponent)
    {
        if (!IsValidRaw(InPointLightComponent))
        {
            return;
        }

        const int32 ComponentIndex = ArrayUtils::FindWeakObjectIndex(m_WeakScenePointLights, InPointLightComponent);
        if (ComponentIndex != INVALID_INDEX)
        {
            m_WeakScenePointLights.RemoveAt(ComponentIndex);
        }
    }

    void LightManager::SetActiveDirectionalLight(DirectionalLightComponent* InDirectionalLightComponent)
    {
        if (!IsValidRaw(InDirectionalLightComponent))
        {
            m_CurrentDirectionalLight = TWeakObjectPtr<DirectionalLightComponent>(nullptr);
            return;
        }

        if (m_CurrentDirectionalLight.IsValid() && m_CurrentDirectionalLight.Get() != InDirectionalLightComponent)
        {
            m_CurrentDirectionalLight.Get()->SetLightEnabled(false);
        }

        m_CurrentDirectionalLight = TWeakObjectPtr<DirectionalLightComponent>(InDirectionalLightComponent);
    }

    void LightManager::UpdatePointLightContext()
    {
        m_LightContext.PointLightsData.Empty();

        for (const TWeakObjectPtr<PointLightComponent>& PointLight : m_WeakScenePointLights)
        {
            if (m_LightContext.PointLightsData.Num() >= m_MaxPointLightCount)
            {
                return;
            }

            if (!PointLight.IsValid() || !PointLight.Get()->IsLightEnabled())
            {
                continue;
            }

            m_LightContext.PointLightsData.Add(PointLight.Get()->GetPointLightData());
        }
    }
}
