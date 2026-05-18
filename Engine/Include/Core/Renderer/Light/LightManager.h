#pragma once

#include "Core/Game/Components/Light/DirectionalLightComponent.h"
#include "Core/Game/Components/Light/PointLightComponent.h"
#include "Core/Interfaces/ISubsystem.h"
#include "Core/Renderer/RenderContext/RenderContext.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{

    class LightManager: public ISubsystem<LightManager>
    {
        DEFINE_LOG_CATEGORY(LightManager)

        public:
            LightManager() = default;
            ~LightManager() override;

            void Init() override;

            void UpdateLightContext();
            NO_DISCARD FORCEINLINE LightContext GetLightContext() const { return m_LightContext; }

            NO_DISCARD FORCEINLINE int32 GetMaxPointLightCount() const { return m_MaxPointLightCount; }

            NO_DISCARD FORCEINLINE TWeakObjectPtr<DirectionalLightComponent> GetCurrentDirectionalLight() const
                { return m_CurrentDirectionalLight; }

            NO_DISCARD FORCEINLINE Vector3 GetCurrentDirectionalLightForward() const
                { return m_CurrentDirectionalLight.IsValid() ?
                m_CurrentDirectionalLight.Get()->GetWorldForwardVector(): -Vec3::Up; }

            NO_DISCARD FORCEINLINE bool CanMainLightCastShadows() const
                { return m_CurrentDirectionalLight.IsValid() ?
                m_CurrentDirectionalLight.Get()->IsLightEnabled() && m_CurrentDirectionalLight.Get()->CanCastShadows() : false; }


            void RegisterDirectionalLight(DirectionalLightComponent* InDirectionalLightComponent);
            void UnRegisterDirectionalLight(const DirectionalLightComponent* InDirectionalLightComponent);

            void RegisterPointLight(PointLightComponent* InPointLightComponent);
            void UnRegisterPointLight(const PointLightComponent* InPointLightComponent);

            void SetActiveDirectionalLight(DirectionalLightComponent* InDirectionalLightComponent);

        private:

            void UpdatePointLightContext();

            LightContext m_LightContext;

            TWeakObjectPtr<DirectionalLightComponent> m_CurrentDirectionalLight = nullptr;

            TArray<TWeakObjectPtr<DirectionalLightComponent>> m_WeakSceneDirectionalLights;
            TArray<TWeakObjectPtr<PointLightComponent>> m_WeakScenePointLights;


            inline static constexpr int32 m_MaxPointLightCount = 8;
    };
}