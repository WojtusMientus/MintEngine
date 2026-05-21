
#include "Core/Requirements/Components/DestroySceneSwitchingComponent.h"
#include "Core/Assets/Scenes/Management/SceneMetaData.h"
#include "Core/Assets/Scenes/Management/SceneRegistry.h"
#include "Core/Events/QueuedEvents/EventQueue.h"
#include "Core/Game/Object/GameObject.h"
#include "Core/Game/Scene/SceneManager.h"


namespace Mint::Core
{
    void DestroySceneSwitchingComponent::StartPlay()
    {
        IComponent::StartPlay();

        if (!IsValidParent())
        {
            return;
        }

        GameObject* ParentObject = GetParentObjectRaw();
        TWeakObjectPtr<SphereColliderComponent> SphereCollider = ParentObject->GetComponent<SphereColliderComponent>();

        if (!SphereCollider.IsValid())
        {
            return;
        }

        SphereCollider.Get()->OnSphereCollision.BindRaw(this, &DestroySceneSwitchingComponent::HandleCollision);
    }

    void DestroySceneSwitchingComponent::HandleCollision(CollisionChannel InOtherCollisionChannel)
    {
        if (InOtherCollisionChannel == m_DestroyObjectCollisionChannel)
        {
            if (IsValidParent())
            {
                GameObject* ParentObject = GetParentObjectRaw();
                ParentObject->Destroy();
            }
        }

        if (InOtherCollisionChannel == m_SceneSwitchCollisionChannel)
        {
            const TArray<const SceneMetaData*> RegisteredScenes = SceneRegistry::GetAllScenesMetaData();

            for (const SceneMetaData* Scene : RegisteredScenes)
            {
                if (IsValidRaw(Scene) && Scene->ID == m_SceneToSwitchID)
                {
                    EventQueue::Get().EnqueueRaw(&SceneManager::Get(), &SceneManager::LoadScene, *Scene);
                }
            }
        }
    }
}
