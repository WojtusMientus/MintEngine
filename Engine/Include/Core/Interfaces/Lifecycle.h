#pragma once

#include "Core/Aliases/Types.h"

namespace Mint::Core
{
    class ILifecycle
    {
        public:
            virtual ~ILifecycle() = default;

            virtual void Init() {};
            virtual void PostInit() {};
            virtual void PreUpdate() {};
            virtual void Update(float32 InDeltaTime) {};
            virtual void PostUpdate() {};
            virtual void Shutdown() {};
    };
}
