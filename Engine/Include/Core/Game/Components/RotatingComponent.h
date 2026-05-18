#pragma once

#include "Component.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    class RotatingComponent: public IComponent
    {
        DECLARE_COMPONENT(RotatingComponent);

        public:
            RotatingComponent() = default;
            ~RotatingComponent() override = default;

            void StartPlay() override;
            void Tick(float32 InDeltaTime) override;


            void SetRotationAxis(const Vector3& InRotationAxis) { m_RotationAxis = InRotationAxis; }
            NO_DISCARD FORCEINLINE Vector3 GetRotationAxis() const { return m_RotationAxis; }

            void SetRotationSpeed(const float32 InRotationSpeed) { m_RotationSpeed = InRotationSpeed; }
            NO_DISCARD FORCEINLINE float32 GetRotationSpeed() const { return m_RotationSpeed; }


        private:

            Vector3 m_RotationAxis = Vec3::One;
            float32 m_RotationSpeed = 45.0f;

            Vector3 m_RotationAxisInternal = Vec3::One;
            float32 m_CurrentAngle = 0.0f;
    };
}
