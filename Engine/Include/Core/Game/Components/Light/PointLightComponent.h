#pragma once

#include "Core/Game/Components/SceneComponent.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    struct PointLightData;

    class PointLightComponent: public SceneComponent
    {
        DECLARE_COMPONENT(PointLightComponent);

        public:
            PointLightComponent() = default;
            ~PointLightComponent() override;

            void Init(GameObject* InGameObject) override;
            void Shutdown() override;

            NO_DISCARD PointLightData GetPointLightData() const;


            void SetBaseColor(const Vector3& InColor) { m_BaseColor = InColor; }
            NO_DISCARD FORCEINLINE Vector3 GetBaseColor() const { return m_BaseColor; }

            void SetRadius(float32 InRadius) { m_Radius = InRadius; }
            NO_DISCARD FORCEINLINE float32 GetRadius() const { return m_Radius; }

            void SetLightEnabled(bool InIsLightEnabled) { m_IsLightEnabled = InIsLightEnabled; }
            NO_DISCARD FORCEINLINE bool IsLightEnabled() const { return m_IsLightEnabled; }

        private:

            Vector3 m_BaseColor = Vec3::One;
            float32 m_Radius = 1.0f;

            bool m_IsLightEnabled = true;
    };
}