
#include "Core/Requirements/Components/SplineMovementComponent.h"

#include "Core/Game/Object/GameObject.h"
#include "Core/Requirements/Managers/SplineManager.h"


namespace Mint::Core
{
    void SplineMovementComponent::Tick(float32 InDeltaTime)
    {
        IComponent::Tick(InDeltaTime);

        if (m_MovementSpeed == 0.0f)
        {
            return;
        }

        GameObject* ParentObject = GetParentObjectRaw();

        if (!IsValidRaw(ParentObject))
        {
            return;
        }

        m_InternalTimeCounter += (InDeltaTime * m_MovementSpeed);

        const Vector3 NewWorldLocation = SplineManager::Get().GetPositionAlongTheSpline(m_InternalTimeCounter);
        ParentObject->SetWorldLocation(NewWorldLocation);
    }
}
