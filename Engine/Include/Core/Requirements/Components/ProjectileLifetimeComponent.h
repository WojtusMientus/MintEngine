#pragma once

#include "Core/Game/Components/Component.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    class ProjectileLifetimeComponent: public IComponent
    {
        DECLARE_COMPONENT(ProjectileLifetimeComponent);

        public:
            ProjectileLifetimeComponent() = default;
            ~ProjectileLifetimeComponent() override = default;

            void Tick(float32 InDeltaTime) override;

            void SetLifetime(float32 InLifetime) { m_Lifetime = InLifetime; }
            NO_DISCARD FORCEINLINE float32 GetLifetime() const { return m_Lifetime; }

        private:

            float32 m_Lifetime = 0.65f;
            float32 m_InternalLifetimeCounter = 0.0f;
    };
}