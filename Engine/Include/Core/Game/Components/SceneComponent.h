#pragma once

#include "Component.h"
#include "Core/Math/Transform.h"
#include "Core/Utilities/CoreMacros.h"


namespace Mint::Core
{

    /** Represents local coordinates to parent GameObject. */
    class SceneComponent: public IComponent
    {
        DECLARE_COMPONENT(SceneComponent);

        public:
            SceneComponent() = default;
            ~SceneComponent() override = default;

            void SetWorldTransform(const Transform& InWorldTransform);
            void SetLocalTransform(const Transform& InLocalTransform);

            void SetWorldLocation(const Vector3& InWorldLocation);
            void SetLocalLocation(const Vector3& InLocalTranslation);

            void SetWorldRotationQuat(const Quat& InWorldRotationQuat);
            void SetWorldRotationDegrees(const Vector3& InWorldRotationDegrees);
            void SetWorldRotationRadians(const Vector3& InWorldRotationEulerAngles);

            void SetLocalRotationQuat(const Quat& InLocalRotationQuat);
            void SetLocalRotationDegrees(const Vector3& InLocalRotationDegrees);
            void SetLocalRotationRadians(const Vector3& InLocalRotationEulerAngles);

            void SetWorldScale(const Vector3& InWorldScale);
            void SetLocalScale(const Vector3& InLocalScale);

            NO_DISCARD FORCEINLINE Matrix4 GetWorldMatrix() const { return CombineWithParentTransform().GetModelMatrix(); }

            NO_DISCARD Transform GetWorldTransform() const;

            NO_DISCARD Vector3 GetWorldLocation() const;
            NO_DISCARD Quat GetWorldRotationQuat() const;
            NO_DISCARD Vector3 GetWorldRotationDegrees() const;
            NO_DISCARD Vector3 GetWorldScale() const;

            NO_DISCARD FORCEINLINE Transform& GetLocalTransform() { return m_Transform; }
            NO_DISCARD FORCEINLINE const Transform& GetLocalTransform() const { return m_Transform; }

            NO_DISCARD FORCEINLINE Vector3 GetLocalLocation() const { return m_Transform.GetLocation(); }
            NO_DISCARD FORCEINLINE Quat GetLocalRotationQuat() const { return m_Transform.GetRotationQuat(); }
            NO_DISCARD FORCEINLINE Vector3 GetLocalRotationDegrees() const { return m_Transform.GetRotationDegrees(); }
            NO_DISCARD FORCEINLINE Vector3 GetLocalScale() const { return m_Transform.GetScale(); }

            NO_DISCARD FORCEINLINE Vector3 GetLocalRightVector() const { return m_Transform.GetRight(); }
            NO_DISCARD FORCEINLINE Vector3 GetLocalUpVector() const { return m_Transform.GetUp(); }
            NO_DISCARD FORCEINLINE Vector3 GetLocalForwardVector() const { return m_Transform.GetForward(); }

            NO_DISCARD Transform CombineWithParentTransform() const;

            void AddWorldOffset(const Vector3& InWorldOffset);
            void AddLocalOffset(const Vector3& InLocalOffset);

        private:

            Transform m_Transform = Transform();
    };
}
