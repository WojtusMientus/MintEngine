
#include "Core/Requirements/Components/ProjectileLifetimeComponent.h"
#include "Core/Game/Object/GameObject.h"


namespace Mint::Core
{
    void ProjectileLifetimeComponent::Tick(float32 InDeltaTime)
    {
        IComponent::Tick(InDeltaTime);

        m_InternalLifetimeCounter += InDeltaTime;

        if (m_InternalLifetimeCounter >= m_Lifetime)
        {
            if (IsValidParent())
            {
                GetParentObjectRaw()->Destroy();
            }
        }
    }
}
