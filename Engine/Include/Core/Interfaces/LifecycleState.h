#pragma once

#include "Core/Aliases/Types.h"
#include "Core/Utilities/CoreMacros.h"

namespace Mint::Core
{

    enum class LifecycleState: uint8
    {
        None,
        Initialized,
        PendingInitGame,
        PendingStartGame,
        Active,
        PendingDestroy,
    };

    class ILifecycleState
    {
        public:
            virtual ~ILifecycleState() = default;


            NO_DISCARD FORCEINLINE LifecycleState GetLifecycleState() const { return m_LifecycleState; }

            NO_DISCARD FORCEINLINE bool IsAlive() const { return m_LifecycleState != LifecycleState::None &&
                    m_LifecycleState != LifecycleState::PendingDestroy; }

            NO_DISCARD FORCEINLINE bool IsInitialized() const
                { return m_LifecycleState == LifecycleState::Initialized; }

            NO_DISCARD FORCEINLINE bool IsPendingInitGame() const
                { return m_LifecycleState == LifecycleState::PendingInitGame; }

            NO_DISCARD FORCEINLINE bool IsPendingStartGame() const
                { return m_LifecycleState == LifecycleState::PendingStartGame; }

            NO_DISCARD FORCEINLINE bool IsActive() const
                { return m_LifecycleState == LifecycleState::Active; }

            NO_DISCARD FORCEINLINE bool IsPendingDestroy() const
                { return m_LifecycleState == LifecycleState::PendingDestroy; }

        protected:

            void SetStateInternal(LifecycleState NewState) { m_LifecycleState = NewState; }

        private:

            LifecycleState m_LifecycleState = LifecycleState::None;
    };
}
