
#include "Core/Game/Components/RotatingComponent.h"
#include "Core/Game/Object/GameObject.h"

namespace Mint::Core
{
    void RotatingComponent::StartPlay()
    {
        IComponent::StartPlay();
        m_RotationAxisInternal = Math::Normalize(m_RotationAxis);
    }

    void RotatingComponent::Tick(float32 InDeltaTime)
    {
        IComponent::Tick(InDeltaTime);

        GameObject* ParentObject = GetParentObjectRaw();

        if (!IsValidRaw(ParentObject))
        {
            return;
        }

        m_CurrentAngle += InDeltaTime * m_RotationSpeed;
        ParentObject->SetWorldRotation(Math::AngleAxis(m_RotationAxisInternal, m_CurrentAngle));
    }
}
