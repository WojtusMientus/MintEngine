#pragma once

#include "Core/Interfaces/ISubsystem.h"
#include "Core/Utilities/Core.h"


struct ImGuiIO;


namespace Mint::Core
{

    class EditorUIManager: public ISubsystem<EditorUIManager>
    {
        DEFINE_LOG_CATEGORY_OVERRIDE(EditorUIManager);

        public:

            EditorUIManager();
            ~EditorUIManager() override;

            void Init() override;
            void PostInit() override;
            void Update() override;
            void Shutdown() override;
    };
}
