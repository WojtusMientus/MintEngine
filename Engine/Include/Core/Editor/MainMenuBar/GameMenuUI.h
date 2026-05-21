#pragma once

#include "Core/Assets/Scenes/Management/SceneMetaData.h"
#include "Core/Interfaces/EditorUI.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    class GameMenuUI: public IEditorUI
    {
        DEFINE_LOG_CATEGORY(GameMenuUI)

        public:
            GameMenuUI() = default;
            ~GameMenuUI() override;

            void ImGuiUpdate(float32 InDeltaTime) override;

        private:

            void DrawPlayMenuItem();
            void DrawStopMenuItem();
    };
}