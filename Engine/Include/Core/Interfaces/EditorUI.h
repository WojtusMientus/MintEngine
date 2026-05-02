#pragma once

#include "Core/Aliases/Types.h"

namespace Mint::Core
{
    class Scene;

    class IEditorUI
    {
        public:
            virtual ~IEditorUI() = default;

            virtual void Init() {}
            virtual void PostInit() {}
            virtual void ImGuiUpdate(float32 InDeltaTime) = 0;
            virtual void Shutdown() {}
    };
}
