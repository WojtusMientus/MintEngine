#pragma once

#include "Core/Utilities/Core.h"


namespace Mint::Core
{
    class PointLightComponent;

    class PointLightComponentDrawer
    {
        public:

            static void DrawComponent(PointLightComponent& InPointLightComponent);

        private:

            static void DrawPointlLightUI(PointLightComponent& InPointLightComponent);

            static void DrawMainColorUI(PointLightComponent& InPointLightComponent);
            static void DrawRadiusUI(PointLightComponent& InPointLightComponent);
            static void DrawEnabledUI(PointLightComponent& InPointLightComponent);

            static void AddColumnSized();
            static void DrawLabelInternal(const char* InLabel);
    };
}