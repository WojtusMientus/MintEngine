#pragma once

#include "Core/Game/Components/CameraComponent.h"
#include "Core/Game/Components/Component.h"
#include "Core/Input/InputBinding.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    class PlayerBehaviorComponent: public IComponent
    {
        DECLARE_COMPONENT(PlayerBehaviorComponent);

        public:
            PlayerBehaviorComponent() = default;
            ~PlayerBehaviorComponent() override = default;

            void StartPlay() override;
            void Tick(float32 InDeltaTime) override;
            void EndPlay() override;

            void SetProjectileSpeed(float32 InProjectileSpeed) { m_ProjectileSpeed = InProjectileSpeed; }
            NO_DISCARD FORCEINLINE float32 GetProjectileSpeed() const { return m_ProjectileSpeed; }


        private:


            void BindCallbacks();
            void UnBindCallbacks();

            void BindRotationMovement();
            void BindSceneFocus();
            void BindProjectileSpawn();

            void OnRotationChangedTriggered(const Vector2& InMouseOffset);

            void OnSceneFocusStarted();
            void OnSceneFocusEnded();

            void OnProjectileSpawn();


            bool m_CanPerformInputAction = false;
            bool m_ShouldSpawnProjectile = false;

            Vector2 m_LookVectorInput = Vec2::Zero;
            float32 m_RotationSpeed = 75.0f;

            TArray<InputBindingHandle> m_BoundInputBindings;
            TWeakObjectPtr<CameraComponent> m_CachedCameraComponent = nullptr;

            float32 m_ProjectileSpeed = 10.0f;

            const float32 m_MaxPitchAngle = 30.0f;

            float32 m_CameraPitch = 0.0f;
            float32 m_CameraYaw = 0.0f;
    };
}