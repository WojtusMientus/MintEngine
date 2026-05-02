
#include "Core/Game/Object/Object.h"
#include "Core/Game/Scene/Scene.h"


namespace Mint::Core
{
    void IObject::Init(Scene* InOwningScene)
    {
        IObjectLifecycle::Init(InOwningScene);
        SetParentScene(InOwningScene);
        SetName("DefaultObjectName");
    }


    void IObject::SetTransform(const Transform& InTransform)
    {
        m_Transform = InTransform;
    }

    void IObject::SetWorldLocation(const Vector3& InWorldLocation)
    {
        m_Transform.SetTranslation(InWorldLocation);
    }

    void IObject::SetWorldRotation(const Vector3& InWorldDegreesRotation)
    {
        m_Transform.SetRotationDegrees(InWorldDegreesRotation);
    }

    void IObject::SetWorldRotation(const Quat& InWorldQuatRotation)
    {
        m_Transform.SetRotationQuat(InWorldQuatRotation);
    }

    void IObject::SetWorldScale(const Vector3& InWorldScale)
    {
        m_Transform.SetScale(InWorldScale);
    }

    void IObject::AddWorldOffset(const Vector3& InWorldOffset)
    {
        m_Transform.SetTranslation(m_Transform.GetLocation() + InWorldOffset);
    }

    void IObject::AddLocalOffset(const Vector3& InLocalOffset)
    {
        m_Transform.SetTranslation(m_Transform.GetLocation() + m_Transform.GetRotationQuat() * InLocalOffset);
    }

    void IObject::AddWorldRotation(const Vector3& InWorldDegreesRotationOffset)
    {
        const Vector3& CurrentRotationDegrees = m_Transform.GetRotationDegrees();
        m_Transform.SetRotationDegrees(CurrentRotationDegrees + InWorldDegreesRotationOffset);
    }

    void IObject::SetParentScene(Scene* InParentScene)
    {
        CHECK_MESSAGE(InParentScene != nullptr, "Parent scene can't be nullptr!");
        m_OwningScene = InParentScene;
    }
}
