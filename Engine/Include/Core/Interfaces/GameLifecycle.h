#pragma once

#include "Core/Aliases/Types.h"

namespace Mint::Core
{
    class IGameLifecycle
    {
        public:
            virtual ~IGameLifecycle() = default;

            virtual void InitPlay() {}
            virtual void StartPlay() {}
            virtual void Tick(float32 InDeltaTime) {}
            virtual void LateTick() {}
            virtual void EndPlay() {}
    };
}
