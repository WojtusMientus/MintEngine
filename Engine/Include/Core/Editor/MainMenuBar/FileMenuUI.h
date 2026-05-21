#pragma once

#include "Core/Interfaces/EditorUI.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    class FileMenuUI: public IEditorUI
    {
        DEFINE_LOG_CATEGORY(FileMenuUI)

        public:
            FileMenuUI() = default;
            ~FileMenuUI() override;

            void ImGuiUpdate(float32 InDeltaTime) override;

        private:

            void DrawSaveMenuItem();
            void DrawLoadMenuItem();
            void DrawExitMenuItem();


    };
}