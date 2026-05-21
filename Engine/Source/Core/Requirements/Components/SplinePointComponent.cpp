
#include "Core/Requirements/Components/SplinePointComponent.h"
#include "Core/Requirements/Managers/SplineManager.h"


namespace Mint::Core
{
    void SplinePointComponent::Init(GameObject* InGameObject)
    {
        SceneComponent::Init(InGameObject);
        SplineManager::Get().RegisterSplinePoint(this);
    }

    void SplinePointComponent::Shutdown()
    {
        SceneComponent::Shutdown();
        SplineManager::Get().UnRegisterSplinePoint(this);
    }

    void SplinePointComponent::SetPriority(uint32 InPriority)
    {
        m_Priority = InPriority;
        SplineManager::Get().UpdateSplinePointsPriorityList();
    }
}
