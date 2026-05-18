#pragma once

#include "Core/Game/Components/RotatingComponent.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    class RotatingComponentDrawer
    {
        DEFINE_LOG_CATEGORY(RotatingComponentDrawer)

        public:

            static void DrawComponent(RotatingComponent& InRotatingComponent);

        private:

            static void DrawRotatingUI(RotatingComponent& InRotatingComponent);

            static void DrawRotationAxisUI(RotatingComponent& InRotatingComponent);
            static void DrawRotationSpeedUI(RotatingComponent& InRotatingComponent);

            static void AddColumnSized();
            static void DrawLabelInternal(const char* InLabel);

    };
}