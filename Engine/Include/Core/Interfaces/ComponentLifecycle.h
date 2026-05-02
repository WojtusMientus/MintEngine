#pragma once

#include "Core/Aliases/Types.h"

namespace Mint::Core
{
    class GameObject;

    class IComponentLifecycle
    {
        public:
            virtual ~IComponentLifecycle() = default;

            virtual void Init(GameObject* InGameObject) = 0;
            virtual void PostInit() {}
            virtual void EngineUpdate(float32 InDeltaTime) {}
            virtual void Shutdown() {}
    };
}
