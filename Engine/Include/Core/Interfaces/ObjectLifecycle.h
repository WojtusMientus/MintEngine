#pragma once

#include "Core/Aliases/Types.h"

namespace Mint::Core
{
    class Scene;

    class IObjectLifecycle
    {
        public:
            virtual ~IObjectLifecycle() = default;

            virtual void Init(Scene* InOwningScene) {}
            virtual void PostInit() {}
            virtual void EngineUpdate(float32 InDeltaTime) {}
            virtual void Shutdown() {}
    };
}
