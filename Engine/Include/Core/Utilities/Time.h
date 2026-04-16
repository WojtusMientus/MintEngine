#pragma once

#include "Core/Utilities/Core.h"

namespace Mint::Core
{
    class Time
    {
        public:

            static void Init();
            static void PreUpdate();

            NO_DISCARD FORCEINLINE static float32 GetDeltaTime() { return m_DeltaTime; }

            NO_DISCARD FORCEINLINE static float32 GetDeltaTimeInSeconds() { return m_DeltaTime; }
            NO_DISCARD FORCEINLINE static float32 GetDeltaTimeInMilliSeconds() { return m_DeltaTime * 1000.0f; }

            NO_DISCARD FORCEINLINE static uint32 GetFPS() { return (uint32)(1.0f / m_DeltaTime); }

        private:

            inline static float32 m_DeltaTime = 0.0f;
            inline static float32 m_LastFrameTime = 0.0f;
    };
}