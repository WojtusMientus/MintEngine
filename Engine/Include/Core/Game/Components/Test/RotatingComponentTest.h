#pragma once

#include "../Component.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    class RotatingComponentTest: public IComponent
    {
        DECLARE_COMPONENT(RotatingComponent);

        public:
            RotatingComponentTest() = default;
            ~RotatingComponentTest() override = default;

            void EngineUpdate(float32 InDeltaTime) override;

            void SetRotationAxis(const Vector3& InRotationAxis) { m_RotationAxis = Math::Normalize(InRotationAxis); }
            void SetRotationSpeed(const float32 InRotationSpeed) { m_RotationSpeed = InRotationSpeed; }

        private:

            Vector3 m_RotationAxis = Vec3::One;
            Quat m_Rotation = Quat(Vec3::Zero);
            float32 m_RotationSpeed = 45.0f;

            float32 m_CurrentAngle = 0.0f;
    };

}
