
#include "Core/Game/Components/Component.h"
#include "Core/Game/Object/GameObject.h"
#include "Core/Game/Object/ObjectUtils.h"


namespace Mint::Core
{
    void IComponent::Init(GameObject* InParent)
    {
        SetParent(InParent);
        SetName("DefaultComponentName");
    }

    void IComponent::Destroy()
    {
        if (IsValidRaw(m_Parent))
        {
            m_Parent->DestroyComponent(this);
        }
    }

    void IComponent::SetParent(GameObject* InParentObject)
    {
        CHECK_MESSAGE(InParentObject != nullptr, "Parent object is null");
        m_Parent = InParentObject;
    }
}
