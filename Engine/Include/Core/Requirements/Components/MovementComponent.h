#pragma once

#include "Core/Game/Components/Component.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    class MovementComponent: public IComponent
    {
        DECLARE_COMPONENT(MovementComponent);

        public:
            MovementComponent() = default;
            ~MovementComponent() override = default;

            void Tick(float32 InDeltaTime) override;

            void SetMovementDirection(const Vector3& InVector)
                { m_MovementDirection = InVector; NormalizeDirectionInternal();}
            NO_DISCARD FORCEINLINE Vector3 GetMovementDirection() const { return m_MovementDirection; }

            void SetMovementSpeed(float32 InSpeed) { m_MovementSpeed = InSpeed; }
            NO_DISCARD FORCEINLINE float32 GetMovementSpeed() const { return m_MovementSpeed; }

        private:

            void NormalizeDirectionInternal();

            Vector3 m_MovementDirection = Vec3::Forward;
            float32 m_MovementSpeed = 1.0f;

            Vector3 m_NormalizedDirection = Vec3::Forward;
    };
}