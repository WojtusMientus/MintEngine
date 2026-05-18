#pragma once

#include "EditorPanel.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    class ShadowMapPanel: public EditorPanel
    {
        DECLARE_EDITOR_PANEL(ShadowMap);

        public:

            ShadowMapPanel() = default;
            ~ShadowMapPanel() override;

            void ImGuiUpdateInternal(float32 InDeltaTime) override;
    };
}
