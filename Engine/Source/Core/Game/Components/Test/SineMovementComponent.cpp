
#include "Core/Game/Components/Test/SineMovementComponent.h"
#include "Core/Game/Object/GameObject.h"


namespace Mint::Core
{
    // void SineMovementComponent::StartPlay()
    // {
    //     IComponent::StartPlay();
    //
    //     GameObject* ParentObject = GetParentObjectRaw();
    //
    //     if (!IsValidRaw(ParentObject))
    //     {
    //         return;
    //     }
    //
    //     m_StartingPosition = ParentObject->GetWorldLocation();
    // }
    //
    // void SineMovementComponent::Tick(float32 InDeltaTime)
    // {
    //     IComponent::Tick(InDeltaTime);
    //
    //     GameObject* ParentObject = GetParentObjectRaw();
    //
    //     if (!IsValidRaw(ParentObject))
    //     {
    //         return;
    //     }
    //
    //     m_ElapsedTime += InDeltaTime;
    //     Vector3 NewPosition = m_StartingPosition + m_Axis * m_Amplitude * Math::Sin(m_SineSpeed * m_ElapsedTime);
    //     ParentObject->SetWorldLocation(NewPosition);
    // }
}
