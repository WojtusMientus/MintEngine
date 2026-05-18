
#include "Core/Game/Components/SceneComponent.h"
#include "Core/Game/Object/GameObject.h"


namespace Mint::Core
{
    void SceneComponent::SetWorldTransform(const Transform& InWorldTransform)
    {
        SetWorldLocation(InWorldTransform.GetLocation());
        SetWorldRotationQuat(InWorldTransform.GetRotationQuat());
        SetWorldScale(InWorldTransform.GetScale());
    }

    void SceneComponent::SetLocalTransform(const Transform& InLocalTransform)
    {
        m_Transform = InLocalTransform;
    }

    void SceneComponent::SetWorldLocation(const Vector3& InWorldLocation)
    {
        if (!IsValidParent())
        {
            m_Transform.SetTranslation(InWorldLocation);
            return;
        }

        GameObject* RawParent = GetParentObjectRaw();
        m_Transform.SetTranslation((Math::InverseQuat(RawParent->GetWorldRotationQuat()) *
            (InWorldLocation - RawParent->GetWorldLocation())) / RawParent->GetWorldScale());
    }

    void SceneComponent::SetLocalLocation(const Vector3& InLocalTranslation)
    {
        m_Transform.SetTranslation(InLocalTranslation);
    }

    void SceneComponent::SetWorldRotationQuat(const Quat& InWorldRotationQuat)
    {
        if (!IsValidParent())
        {
            m_Transform.SetRotationQuat(InWorldRotationQuat);
            return;
        }

        m_Transform.SetRotationQuat(Math::InverseQuat(GetParentObjectRaw()->GetWorldRotationQuat()) * InWorldRotationQuat);
    }

    void SceneComponent::SetWorldRotationDegrees(const Vector3& InWorldRotationDegrees)
    {
        if (!IsValidParent())
        {
            m_Transform.SetRotationDegrees(InWorldRotationDegrees);
            return;
        }

        const Quat QuatDegrees = Math::QuatFromDegrees(InWorldRotationDegrees);
        m_Transform.SetRotationQuat(Math::InverseQuat(GetParentObjectRaw()->GetWorldRotationQuat()) * QuatDegrees);
    }

    void SceneComponent::SetWorldRotationRadians(const Vector3& InWorldRotationEulerAngles)
    {
        if (!IsValidParent())
        {
            m_Transform.SetRotationRadians(InWorldRotationEulerAngles);
            return;
        }

        const Quat QuatEulerAngles = Math::QuatFromRadians(InWorldRotationEulerAngles);
        m_Transform.SetRotationQuat(Math::InverseQuat(GetParentObjectRaw()->GetWorldRotationQuat()) * QuatEulerAngles);
    }

    void SceneComponent::SetLocalRotationQuat(const Quat& InLocalRotationQuat)
    {
        m_Transform.SetRotationQuat(InLocalRotationQuat);
    }

    void SceneComponent::SetLocalRotationDegrees(const Vector3& InLocalRotationDegrees)
    {
        m_Transform.SetRotationDegrees(InLocalRotationDegrees);
    }

    void SceneComponent::SetLocalRotationRadians(const Vector3& InLocalRotationEulerAngles)
    {
        m_Transform.SetRotationRadians(InLocalRotationEulerAngles);
    }

    void SceneComponent::SetWorldScale(const Vector3& InWorldScale)
    {
        if (!IsValidParent())
        {
            m_Transform.SetScale(InWorldScale);
            return;
        }

        m_Transform.SetScale(InWorldScale / GetParentObjectRaw()->GetWorldScale());
    }

    void SceneComponent::SetLocalScale(const Vector3& InLocalScale)
    {
        m_Transform.SetScale(InLocalScale);
    }

    Transform SceneComponent::GetWorldTransform() const
    {
        return CombineWithParentTransform();
    }

    Vector3 SceneComponent::GetWorldLocation() const
    {
        return CombineWithParentTransform().GetLocation();
    }

    Quat SceneComponent::GetWorldRotationQuat() const
    {
        return CombineWithParentTransform().GetRotationQuat();
    }

    Vector3 SceneComponent::GetWorldRotationDegrees() const
    {
        return Math::RadiansToDegrees(Math::ToEulerAngles(CombineWithParentTransform().GetRotationQuat()));
    }

    Vector3 SceneComponent::GetWorldScale() const
    {
        return CombineWithParentTransform().GetScale();
    }

    Vector3 SceneComponent::GetWorldRightVector() const
    {
        return GetWorldRotationQuat() * Vec3::Right;
    }

    Vector3 SceneComponent::GetWorldUpVector() const
    {
        return GetWorldRotationQuat() * Vec3::Up;
    }

    Vector3 SceneComponent::GetWorldForwardVector() const
    {
        return GetWorldRotationQuat() * Vec3::Forward;
    }

    Transform SceneComponent::CombineWithParentTransform() const
    {
        if (!IsValidParent())
        {
            return m_Transform;
        }

        Transform FinalTransform;
        const Transform& ParentTransform = GetParentObjectRaw()->GetTransform();

        const Vector3& ParentLocation = ParentTransform.GetLocation();
        const Quat& ParentRotation = ParentTransform.GetRotationQuat();
        const Vector3& ParentScale = ParentTransform.GetScale();

        FinalTransform.SetTranslation(ParentLocation + ParentRotation * (ParentScale * m_Transform.GetLocation()));
        FinalTransform.SetRotationQuat(ParentRotation * m_Transform.GetRotationQuat());
        FinalTransform.SetScale(ParentScale * m_Transform.GetScale());

        return FinalTransform;
    }

    Transform SceneComponent::GetParentTransform() const
    {
        if (!IsValidParent())
        {
            return m_Transform;
        }

        return GetParentObjectRaw()->GetTransform();
    }

    void SceneComponent::AddWorldOffset(const Vector3& InWorldOffset)
    {
        SetWorldLocation(GetWorldLocation() + InWorldOffset);
    }

    void SceneComponent::AddLocalOffset(const Vector3& InLocalOffset)
    {
        m_Transform.SetTranslation(m_Transform.GetLocation() + m_Transform.GetRotationQuat() * InLocalOffset);
    }
}
