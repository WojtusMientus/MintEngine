#pragma once

#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    class SplineMovementComponent;

    class SplineMovementComponentDrawer
    {
        DEFINE_LOG_CATEGORY(SplineMovementComponentDrawer)

        public:

            static void DrawComponent(SplineMovementComponent& InSplineMovementComponent);

        private:

            static void DrawSpeedUI(SplineMovementComponent& InSplineMovementComponent);

            static void AddColumnSized();
            static void DrawLabelInternal(const char* InLabel);
    };
}