#pragma once

#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    class DirectionalLightComponent;

    class DirectionalLightComponentDrawer
    {
        public:

            static void DrawComponent(DirectionalLightComponent& InDirectionalLightComponent);

        private:

            static void DrawDirectionalLightUI(DirectionalLightComponent& InDirectionalLightComponent);

            static void DrawAmbientColorUI(DirectionalLightComponent& InDirectionalLightComponent);
            static void DrawMainColorUI(DirectionalLightComponent& InDirectionalLightComponent);
            static void DrawCanCastShadowsUI(DirectionalLightComponent& InDirectionalLightComponent);
            static void DrawEnabledUI(DirectionalLightComponent& InDirectionalLightComponent);

            static void AddColumnSized();
            static void DrawLabelInternal(const char* InLabel);
    };
}