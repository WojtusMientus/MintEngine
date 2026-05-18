#pragma once

#include "Core/Game/Components/SceneComponent.h"


namespace Mint::Core
{
    struct DirectionalLightData;

    class DirectionalLightComponent: public SceneComponent
    {
        DECLARE_COMPONENT(DirectionalLightComponent);

        public:
            DirectionalLightComponent() = default;
            ~DirectionalLightComponent() override;

            void Init(GameObject* InGameObject) override;
            void Shutdown() override;


            NO_DISCARD DirectionalLightData GetDirectionalLightData() const;

            void SetAmbientColor(const Vector3& InAmbientColor) { m_AmbientColor = InAmbientColor; }
            NO_DISCARD FORCEINLINE Vector3 GetAmbientColor() const { return m_AmbientColor; }

            void SetBaseColor(const Vector3& InColor) { m_BaseColor = InColor; }
            NO_DISCARD FORCEINLINE Vector3 GetBaseColor() const { return m_BaseColor; }

            void SetCastShadowsEnabled(bool InCanCastShadows);
            NO_DISCARD FORCEINLINE bool CanCastShadows() const { return m_CastShadows; }

            void SetLightEnabled(bool InIsLightEnabled);
            NO_DISCARD FORCEINLINE bool IsLightEnabled() const { return m_IsLightEnabled; }


        private:

            Vector3 m_AmbientColor = Vector3(0.1f);
            Vector3 m_BaseColor = Vec3::One;

            bool m_CastShadows = true;
            bool m_IsLightEnabled = true;
    };
}