
#include "Core/Requirements/Components/MovementComponent.h"
#include "Core/Game/Object/GameObject.h"


namespace Mint::Core
{
    void MovementComponent::Tick(float32 InDeltaTime)
    {
        IComponent::Tick(InDeltaTime);

        if (m_MovementDirection == Vec3::Zero || m_MovementSpeed == 0.0f)
        {
            return;
        }

        GameObject* ParentObject = GetParentObjectRaw();

        if (!IsValidRaw(ParentObject))
        {
            return;
        }

        const Vector3 OffsetLocation = m_NormalizedDirection * (m_MovementSpeed * InDeltaTime);
        ParentObject->AddWorldOffset(OffsetLocation);
    }

    void MovementComponent::NormalizeDirectionInternal()
    {
        m_NormalizedDirection = Math::Normalize(m_MovementDirection);
    }
}
