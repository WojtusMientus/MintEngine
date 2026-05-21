#pragma once

#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    class PlayerBehaviorComponent;

    class PlayerBehaviorComponentDrawer
    {
        DEFINE_LOG_CATEGORY(PlayerBehaviorComponentDrawer)

        public:

            static void DrawComponent(PlayerBehaviorComponent& InPlayerBehaviorComponent);

        private:

            static void DrawProjectileSpeedUI(PlayerBehaviorComponent& InPlayerBehaviorComponent);

            static void AddColumnSized();
            static void DrawLabelInternal(const char* InLabel);
    };
}