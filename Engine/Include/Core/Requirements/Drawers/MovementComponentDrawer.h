#pragma once

#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    class MovementComponent;

    class MovementComponentDrawer
    {
        DEFINE_LOG_CATEGORY(MovementComponentDrawer)

        public:

            static void DrawComponent(MovementComponent& InMovementComponent);

        private:

            static void DrawDirectionUI(MovementComponent& InMovementComponent);
            static void DrawSpeedUI(MovementComponent& InMovementComponent);

            static void AddColumnSized();
            static void DrawLabelInternal(const char* InLabel);
    };
}