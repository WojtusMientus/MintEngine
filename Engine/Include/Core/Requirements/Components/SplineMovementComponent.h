#pragma once

#include "Core/Game/Components/Component.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    class SplineMovementComponent: public IComponent
    {
        DECLARE_COMPONENT(SplineMovementComponent);

        public:
            SplineMovementComponent() = default;
            ~SplineMovementComponent() override = default;

            void Tick(float32 InDeltaTime) override;

            void SetMovementSpeed(float32 InMovementSpeed) { m_MovementSpeed = InMovementSpeed; }
            NO_DISCARD FORCEINLINE float32 GetMovementSpeed() const { return m_MovementSpeed; }

        private:

            float32 m_MovementSpeed = 1.0f;
            float32 m_InternalTimeCounter = 0.0f;
    };
}