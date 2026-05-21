
#include "Core/Requirements/Components/SphereColliderComponent.h"
#include "Core/Requirements/Managers/SphereCollisionManager.h"


namespace Mint::Core
{
    void SphereColliderComponent::Init(GameObject* InGameObject)
    {
        SceneComponent::Init(InGameObject);
        SphereCollisionManager::Get().RegisterSphereCollider(this);
    }

    void SphereColliderComponent::Shutdown()
    {
        SceneComponent::Shutdown();
        SphereCollisionManager::Get().UnRegisterSphereCollider(this);
    }
}
