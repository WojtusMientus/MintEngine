#pragma once

#include "Core/Requirements/Components/SplinePointComponent.h"
#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    class SplinePointComponentDrawer
    {
        DEFINE_LOG_CATEGORY(SplinePointComponentDrawer)

        public:

            static void DrawComponent(SplinePointComponent& InSplinePointComponent);

        private:

            static void DrawPriorityUI(SplinePointComponent& InSplinePointComponent);
            static void DrawTangentToPreviousPointUI(SplinePointComponent& InSplinePointComponent);
            static void DrawTangentToNextPointUI(SplinePointComponent& InSplinePointComponent);

            static void AddColumnSized();
            static void DrawLabelInternal(const char* InLabel);
    };
}