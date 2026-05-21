
#include "Core/Requirements/Managers/SphereCollisionManager.h"

#include "Core/Game/Scene/SceneManager.h"
#include "Core/Utilities/ArrayUtils.h"


namespace Mint::Core
{
    SphereCollisionManager::~SphereCollisionManager() {}

    void SphereCollisionManager::Init()
    {
        ISubsystem<SphereCollisionManager>::Init();
        m_RegisteredSphereColliders.Reserve(m_InitialCollisionArraySize);
    }

    void SphereCollisionManager::Update(float32 InDeltaTime)
    {
        ISubsystem<SphereCollisionManager>::Update(InDeltaTime);
        HandleSphereCollidersCollision();
    }

    void SphereCollisionManager::RegisterSphereCollider(SphereColliderComponent* InSphereColliderComponent)
    {
        if (!IsValidRaw(InSphereColliderComponent))
        {
            return;
        }

        m_RegisteredSphereColliders.Add(TWeakObjectPtr<SphereColliderComponent>(InSphereColliderComponent));
    }

    void SphereCollisionManager::UnRegisterSphereCollider(const SphereColliderComponent* InSphereColliderComponent)
    {
        if (!IsValidRaw(InSphereColliderComponent))
        {
            return;
        }

        const int32 ComponentIndex = ArrayUtils::FindWeakObjectIndex(m_RegisteredSphereColliders, InSphereColliderComponent);
        if (ComponentIndex != INVALID_INDEX)
        {
            m_RegisteredSphereColliders.RemoveAt(ComponentIndex);
        }
    }

    void SphereCollisionManager::HandleSphereCollidersCollision()
    {
        for (int32 BaseIndex = 0; BaseIndex < m_RegisteredSphereColliders.Num(); BaseIndex++)
        {
            for (int32 Index = BaseIndex + 1; Index < m_RegisteredSphereColliders.Num(); Index++)
            {
                if (!m_RegisteredSphereColliders[BaseIndex].IsValid() || !m_RegisteredSphereColliders[Index].IsValid())
                {
                    continue;
                }

                TWeakObjectPtr<SphereColliderComponent> FirstCollider = m_RegisteredSphereColliders[BaseIndex];
                TWeakObjectPtr<SphereColliderComponent> SecondCollider = m_RegisteredSphereColliders[Index];

                const Vector3 DistanceVector = FirstCollider.Get()->GetWorldLocation() - SecondCollider.Get()->GetWorldLocation();
                const float DistanceSquared = Math::Dot(DistanceVector, DistanceVector);

                const float SumOfRadius = FirstCollider.Get()->GetRadius() + SecondCollider.Get()->GetRadius();
                const float SumSquared = SumOfRadius * SumOfRadius;

                CollisionEntry CurrentCollisionEntry(FirstCollider.Get()->GetCollisionChannel(),
                    SecondCollider.Get()->GetCollisionChannel());

                if (DistanceSquared < SumSquared && m_RegisteredCollisionProfiles.contains(CurrentCollisionEntry))
                {
                    FirstCollider.Get()->OnSphereCollision.Broadcast(SecondCollider.Get()->GetCollisionChannel());
                    SecondCollider.Get()->OnSphereCollision.Broadcast(FirstCollider.Get()->GetCollisionChannel());
                }
            }
        }
    }


    TSet<CollisionEntry, CollisionEntryHasher> SphereCollisionManager::m_RegisteredCollisionProfiles = {
        {
            CollisionChannel::Enemy,
            CollisionChannel::PlayerProjectile
        },
        {
            CollisionChannel::Enemy,
            CollisionChannel::Player
        },
        {
            CollisionChannel::Finish,
            CollisionChannel::Player
        }
    };
}
